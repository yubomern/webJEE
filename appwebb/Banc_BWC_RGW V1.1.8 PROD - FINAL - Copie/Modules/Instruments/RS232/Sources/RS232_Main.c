/****************************************************************************************************************************/
/*                                                                 															*/
/*    Nom du fichier		:  RS232_Main																					*/
/*                         								,                   												*/
/****************************************************************************************************************************/
/*							Evolutions		                        														*/
/* _________________________________________________________________________												*/
/*     Date    	|   Auteur	  	| Version 	|            Description        												*/
/* _____________|_______________|___________|_______________________________												*/
/*  12/09/2007 	|E.LANDEAU		| 1.00  	| Fichier Main de la DLL RS232													*/
/*  29/05/2008 	|F. LUNE		| 2.00  	| Modif RS232_MAIN_OpenPort pour												*/
/*				|				|			| accepter les ports com > 10													*/
/*  08/08/2008 	|F. LUNE		| 3.00  	| Modif RS232.h : des etiquettes												*/
/*				|				|			| de structure ont été rajoutées												*/
/*				|				|			| aux définitions de type pour  												*/
/*				|				|			| compatibilité avec TestStand  												*/
/*  20/08/2008 	|E. AURITCH		| 4.00  	| Correction retour car Null													*/
/*				|				|			| Ajout ferm. sur erreur open													*/
/*  10/09/2009 	|N. COVELA R.	| 7.00  	| Merge des versions EAH et SVE													*/
/*  		 	|				| 		  	| Modification de la tâche														*/
/*  		 	|				| 		  	| de réception -> correction PB													*/
/*  		 	|				| 		  	| PurgeComm, il faut faire un 													*/
/*  		 	|				| 		  	| RAZ du flag d'erreur COM avant												*/
/*  		 	|				| 		  	| de faire appel à PurgeComm.													*/
/*  		 	|				| 		  	|                            													*/
/*  09/06/2010 	|N. COVELA R.	| 8.00	  	| Passage des fonction en CVI  													*/
/*  09/06/2010 	|S.VIEUVILLE	| 8.00	  	| Ajoût fonction SoftVersion() 													*/
/*  12/07/2010 	|G.CHOUPEAUX	| 9.00	  	| Suppression des anciennes fonctions qui n'utilise pas rs232.h 				*/  
/*  		 	|				| 		  	| MàJ de la fonction RS232_MEAS_LectureBuffer                         			*/
/* -------------------------------------------------------------------------------------------------------------------------*/
/* Nom des fonctions :	RS232_MAIN_DllMain																					*/
/*						RS232_MAIN_DllEntryPoint																			*/
/*						RS232_MAIN_OpenPort																					*/
/*						RS232_MAIN_ClosePort																				*/
/*						RS232_MAIN_PurgeTxPort																				*/
/*						RS232_MAIN_PurgeRxPort																				*/
/*						RS232_MAIN_Nettoyage																				*/
/*						RS232_MAIN_ErrorManager																				*/
/*						RS232_MAIN_SoftVersion																				*/
/****************************************************************************************************************************/

#define RS232_C

#include "windows.h"
#include <rs232.h>
#include <utility.h>
#include <ansi_c.h>
#include <userint.h> 
#include "RS232_Def.h"

#define	VERSION	"S10011AI01" 
//"S10011AI00" = V9.0.0
/* -------------------------------------------------------------------------*
 *	.DEFINITIONS DE VARIABLES GLOBALES			                            *
 * -------------------------------------------------------------------------*/

T_RS232_PORT Port;

// Tableau contenant les numéro des ports ouverts
int portOuvertTab[32] = {	-1, -1, -1, -1, -1, -1, -1, -1,
							-1, -1, -1, -1, -1, -1, -1, -1,
							-1, -1, -1, -1, -1, -1, -1, -1,
							-1, -1, -1, -1, -1, -1, -1, -1	};
// Compteur de port COM ouvert 
int nbPortOuvert = 0;

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_SoftVersion 
 *
 *      .DESCRIPTION  		: 	Renvoie la version logicielle de la DLL
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	versionLogicielle : version logicielle sous la forme  "S10011AH00" 
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	09/06/2010
 *****************************************************************************/
void __declspec(dllexport) __stdcall RS232_MAIN_SoftVersion(char *versionLogicielle, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	long erreur = 0;
	char messageErreur[1024]="";
	
	sprintf(versionLogicielle, VERSION);	
		
Erreur :
	
	if (erreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = erreur;
		sprintf (errorMsg, messageErreur);
   	}
}


/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_DllMain 
 *
 *      .DESCRIPTION  		:	Main DLL
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	:   Types spécifiques DLL
 *
 *      .SORTIES      		:	Statut 
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:   RS232_MAIN_Nettoyage
 *
 *      .REMARQUES    		:   Fonction spécifique DLL
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __stdcall RS232_MAIN_DllMain (HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	switch (fdwReason)
	{
		case DLL_PROCESS_ATTACH :
			if (InitCVIRTE (hinstDLL, 0, 0) == 0)
				return 0;
				
			// Initialisation
			memset(&Port, 0, sizeof(T_RS232_PORT));
			
			break;
		case DLL_PROCESS_DETACH:
		
			// Nettoyage complet pour une sortie propre dans tous les cas
			RS232_MAIN_Nettoyage();
		
			CloseCVIRTE ();
			break;
	}
	return 1;
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_DllEntryPoint 
 *
 *      .DESCRIPTION  		:   Main DLL (pour compatibilité BORLAND)
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	:   Types spécifiques DLL
 *
 *      .SORTIES      		:	Statut 
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:   RS232_MAIN_Nettoyage
 *
 *      .REMARQUES    		:   Fonction spécifique DLL
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __stdcall RS232_MAIN_DllEntryPoint (HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	switch (fdwReason)
	{
		case DLL_PROCESS_ATTACH :

			// Initialisation
			memset(&Port, 0, sizeof(T_RS232_PORT));
			
			break;
		case DLL_PROCESS_DETACH:
		
			// Nettoyage complet pour une sortie propre dans tous les cas
			RS232_MAIN_Nettoyage();
		
			break;
	}
	return RS232_MAIN_DllMain (hinstDLL, fdwReason, lpvReserved);
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_OpenPort 
 *
 *      .DESCRIPTION  		: 	Effectue l'ouverture et la configuration d'un port série
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série renvoyé par la fonction
 *								paramPort : contient les paramétres du port série (mode non EXPERT) 
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   Statut
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:   RS232_MAIN_ErrorManager
 *								RS232_MAIN_ParamPortModeSMP
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MAIN_OpenPort(int *hdlSession, T_RS232_CFG paramPort, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	char nomPort[RS232_MINI_CHAINE] = {"\0"};
	long error = 0;

	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	// ===================================================
	// = MAJ des paramètres pour l'ouverture du port COM =
	// ===================================================
	sprintf(nomPort,"COM%d", paramPort.numPort);
	switch (paramPort.bitStop)
	{
		case RS232_BITSTOP_DEUX:
			paramPort.bitStop = 2;
			break;
		case RS232_BITSTOP_UN:
		case RS232_BITSTOP_UNDEMI:
		default:
			paramPort.bitStop = 1;
			break;
	}
	*hdlSession = paramPort.numPort;
	
	// =========================
	// = Ouverture du port COM =
	// =========================
	error = OpenComConfig (*hdlSession, nomPort, paramPort.baud, paramPort.parite, paramPort.bitDonnee, paramPort.bitStop, RS232_BUF_HARD_RX_DEFAUT, RS232_BUF_HARD_TX_DEFAUT);
	
	// =========================
	// = Ouverture du port COM =
	// =========================
	SetComTime (*hdlSession, RS232_COM_TIME_OUT);
	
	// =============================================================
	// = !! Activer le CTS/DTR pour pouvoir utiliser le multimètre =
	// =============================================================
	//SetCTSMode (*hdlSession, LWRS_HWHANDSHAKE_CTS_RTS);

	// ====================
	// = Gestion d'erreur =
	// ====================
	if (error < 0)
   	{
		strcpy (errorMsg, GetRS232ErrorString (error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	// ===========================================
	// = Enregistrement du numéro de port ouvert =
	// ===========================================
	portOuvertTab[nbPortOuvert++] = *hdlSession;
	
	return S_OK; 
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_ClosePort 
 *
 *      .DESCRIPTION  		: 	Effectue la fermeture d'un port série
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   Statut
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:   RS232_MAIN_ErrorManager
 *								RS232_MAIN_RecupPosT_COM
 *
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MAIN_ClosePort(int hdlSession, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long error = 0;

	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");

 	// =========================
	// = Fermeture du port COM =
	// =========================
	error = CloseCom (hdlSession);
	
	// ====================
	// = Gestion d'erreur =
	// ====================
	if (error < 0)
   	{
		strcpy (errorMsg, GetRS232ErrorString (error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	return S_OK; 
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_PurgeTxPort 
 *
 *      .DESCRIPTION  		: 	RAZ buffer TX d'un port
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série 
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   Statut
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:   RS232_MAIN_ErrorManager
 *								RS232_MAIN_RecupPosT_COM
 *
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MAIN_PurgeTxPort(int hdlSession, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long error = 0;

	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	error = FlushOutQ (hdlSession);

	// ====================
	// = Gestion d'erreur =
	// ====================
	if (error < 0)
   	{
		strcpy (errorMsg, GetRS232ErrorString (error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	return S_OK; 
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_PurgeRxPort 
 *
 *      .DESCRIPTION  		: 	RAZ buffer RX d'un port
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série 
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   Statut
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:   RS232_MAIN_ErrorManager
 *								RS232_MAIN_RecupPosT_COM
 *
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MAIN_PurgeRxPort(int hdlSession, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	long error = 0;

	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	error = FlushInQ (hdlSession);

	// ====================
	// = Gestion d'erreur =
	// ====================
	if (error < 0)
   	{
		strcpy (errorMsg, GetRS232ErrorString (error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	return S_OK; 
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_RazBufferCycliqueRx 
 *
 *      .DESCRIPTION  		: 	RAZ buffer cyclique de réception
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série 
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   Statut
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:   RS232_MAIN_ErrorManager
 *								RS232_MAIN_RecupPosT_COM
 *
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MAIN_RazBufferCycliqueRx(int hdlSession, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	return S_OK; 
}


/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_Nettoyage 
 *
 *      .DESCRIPTION  		: 	Fonction de Nettoyage (mémoire, ports demeurés ouverts...)
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	Rien
 *
 *      .SORTIES      		:   Toujours S_OK
 *      
 *      .VARIABLES GLOBALES :   Port : structure contenant tous les paramètres globaux
 *
 *      .APPELS       		:  
 *
 *      .REMARQUES    		:   A utiliser en cas d'une erreur sur l'allocation mémoire
 *								Pas formatée pour utilisation avec TESTSTAND
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MAIN_Nettoyage(void)
{
	int i = 0;

	// Opérations de nettoyage sur chacun des ports
	for (i = 0; i < nbPortOuvert; i++)
	{
		CloseCom (portOuvertTab[i]);
		portOuvertTab[i] = -1;
	}
	
	// RAZ du nombre de port ouvert
	nbPortOuvert = 0;

	return S_OK;
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MAIN_ErrorManager 
 *
 *      .DESCRIPTION  		: 	Gestion Code Erreur
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	:  	device : contient numéro de port si besoin (sinon 0)
 *								errorCode : code d'erreur survenue
 *								errorMessage : message d'erreur renvoyé par la fonction 
 *
 *      .SORTIES      		:   Toujours S_OK
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:  
 *
 *      .REMARQUES    		:   Pas formatée pour utilisation avec TESTSTAND
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MAIN_ErrorManager(int device, long errorCode, char errorMessage[])
{
	int erreurCode = GetLastError();
	LPSTR erreurMsg;
	
	// Extraction du message d'erreur à partir u code erreur retourné par la fonction GetLastError
	FormatMessage( FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, 
     			   NULL, erreurCode, 0, (LPSTR)&erreurMsg, 0, NULL 						);
	// Suppression du CR et LF en fin de chaine
	if ( strlen(erreurMsg) > 2 )
		erreurMsg[strlen(erreurMsg)-2] = '\0';
	
	switch(errorCode)
	{
		case RS232_BUF_CIBLE_TROPS_PETIT :
			sprintf(errorMessage, "Le buffer cible est trops petit pour effectuer la récupération des informations du buffer cyclique de réception sur port COM%d.", device);
			break;			
		case RS232_TAG_SUITE_TROPS_GRAND :
			sprintf(errorMessage, "La taille du tag trouvé, lors de la recherche de tag sur port COM%d, dépasse la taille limite ; la chaine retournée est tronquée !", device);
			break;			
		case RS232_PB_ALLOC_BUF_TEMP :
			sprintf(errorMessage, "Une erreur est survenue lors de l'allocation mémoire du buffer temporaire pour la recherche de tag sur le port COM%d.", device);
			break;
		case RS232_TAG_NON_TROUVE :
			sprintf(errorMessage, "La recherche de tag n'a rien trouvée dans le buffer cyclique de réception du port COM%d.", device);
			break;			
		case RS232_PB_LECTURE_PORT :
			sprintf(errorMessage, "Problème de lecture sur port COM%d.", device);
			break;
		case RS232_PB_ALLOC_BUF_INTER :
			sprintf(errorMessage, "Une erreur est survenue lors de l'allocation mémoire du buffer intermédiaire pour la réception sur le port COM%d.", device);
			break;
		case RS232_PB_SUPRESSION_TACHE :
			sprintf(errorMessage, "Problème lors de la suppression de la tache de réception du port COM%d.", device);
			break;		
		case RS232_PB_SUPPRESSION_MUTEX :
			sprintf(errorMessage, "Problème lors de la suppression du mutex pour la fermeture du port COM%d.", device);
			break;		
		case RS232_PB_CREATION_MUTEX :
			sprintf(errorMessage, "Problème lors de la création du mutex pour l'utilisation des paramètres du port COM%d.", device);
			break;			
		case RS232_PB_TACHE_RECEPTION :
			sprintf(errorMessage, "Problème lors de la création de la tache de réception du port COM%d.", device);
			break;		
		case RS232_PB_EVEN_PORT_RX_CAR :
			sprintf(errorMessage, "Problème lors du paramétrage du masque d'évènements pour le port COM%d, la fonction \"SetCommMask\" (Windows SDK) a échouée.", device);
			break;
		case RS232_PB_ALLOC_BUF_CYCL :
			sprintf(errorMessage, "Une erreur est survenue lors de l'allocation mémoire du buffer logiciel cyclique pour la réception sur le port COM%d.", device);
			break;
		case RS232_GESTION_ASSYNCHRONE :
			sprintf(errorMessage, "Fonction non utilisable avec un port ouvert en mode assynchrone.");
			break;			
		case RS232_PB_CONF_BUF_HARD :
			sprintf(errorMessage, "La configuration de la taille des buffers matériels TX et RX du port COM%d a echouée, problème avec la fonction \"SetupComm\" (Windows SDK).", device);
			break;
		case RS232_PB_RAZ_BUFFER_RX :
			sprintf(errorMessage, "La raz du buffer RX du port COM%d a echouée, problème avec la fonction \"PurgeComm\" (Windows SDK) [%s(erreur%d)].", device, erreurMsg, erreurCode);			
			break;
		case RS232_PB_RAZ_BUFFER_TX :
			sprintf(errorMessage, "La raz du buffer TX du port COM%d a echouée, problème avec la fonction \"PurgeComm\" (Windows SDK) [%s(erreur%d)].", device, erreurMsg, erreurCode);
			break;
		case RS232_PB_RAZ_BUFFER_TX_RX :
			sprintf(errorMessage, "La raz des buffers TX et RX du port COM%d a echouée, problème avec la fonction \"PurgeComm\" (Windows SDK) [%s(erreur%d)].", device, erreurMsg, erreurCode);
			break;
		case RS232_PB_ENVOI_CHAINE :
			sprintf(errorMessage, "Chaine non écrit ou tronquée sur port COM%d, la fonction \"WriteFile\" (Windows SDK) a échouée.", device);
			break;
		case RS232_PB_ECRITURE_PORT :
			sprintf(errorMessage, "Problème d'écriture sur port COM%d.", device);
			break;
		case RS232_PB_LIBERATION_MEM :
			sprintf(errorMessage, "Problème de libération de la mémoire allouée pour le COM%d lors de la fermeture de ce dernier.", device);
			break;
		case RS232_PB_ID :
			strcpy(errorMessage, "Identifiant inconnu.");
			break;
		case RS232_PB_FERMETURE_PORT :
			sprintf(errorMessage, "Problème lors de la fermeture du port COM%d, la fonction \"CloseHandle\" (Windows SDK) a échouée.", device);
			break;
		case RS232_PB_PARAMETRAGE_PORT :
			sprintf(errorMessage, "Problème lors du paramètrage du port COM%d, la fonction \"SetCommState\" (Windows SDK) a échouée. Vérifier les paramètres.", device);
			break;
		case RS232_PB_RECUP_INFO_PORT :
			sprintf(errorMessage, "Problème lors de la récupération des paramètres du port COM%d, la fonction \"GetCommState\" (Windows SDK) a échouée.", device);
			break;
		case RS232_PB_OUVERTURE_PORT :   
			sprintf (errorMessage, "Problème lors de l'ouverture du port COM%d, la fonction \"CreateFile\" (Windows SDK) a échouée.", device);
			break;
		case RS232_PORT_DEJA_OUVERT :   
			sprintf(errorMessage, "Port COM%d déja ouvert.", device); 
			break;
		case RS232_PB_ALLOC_DYNAMIQUE :   
			sprintf(errorMessage, "Problème d'allocation mémoire lors de l'ouverture du port COM%d.", device); 	   
			break;
		case RS232_PB_THREAD_RX:
			sprintf(errorMessage, "Problème rencontré par le THREAD RX COM%d [%s(erreur%d)].", device, erreurMsg, erreurCode); 	   
			break;		
		default : 
			strcpy(errorMessage, "Problème inconnu.");
			break;
	}
	
	// Libération mémoire allouée par la fonction FormatMessage
	LocalFree(erreurMsg);
	
	return S_OK;
}
