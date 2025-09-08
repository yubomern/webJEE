/********************************************************************************************************/
/*                                                                 										*/
/*    Nom du fichier		:  RS232_Meas																*/
/*                         								,                   							*/
/********************************************************************************************************/
/*                         	Evolutions				                        							*/
/* -------------+---------------+-----------+-----------------------------------------------------------*/
/*     Date    	|   Auteur	  	| Version 	|            Description        							*/
/* -------------+---------------+-----------+-----------------------------------------------------------*/
/*  12/09/2007 	|E.LANDEAU	  	| 1.00  	| Fichier de mesures de la DLL  							*/ 
/*				|				|			| RS232 													*/
/*				|				|			| 		 													*/
/*	05/09/2008	|SVE			| 5.00		| RS232_MEAS_LectureBufPattern								*/ 
/*	09/09/2008	|SVE			| 5.00		| RS232_MEAS_RechercheTagTestStand 							*/
/*	09/09/2008	|SVE			| 5.00		| RS232_MEAS_Tempo											*/
/*	02/10/2008	|SVE			| 6.00		| RS232_MEAS_Printf											*/
/*	10/09/2009	|NCR			| 7.00		| Ajout du flag 											*/
/*				|				|			| 'bufRxCyclEstVide' qui indique							*/
/*				|				|			| si le buffer est plein ou vide							*/
/*	12/07/2010	|GCX			| 9.00		| Supression des fonctions ne faisant pas appel à rs232.h   */
/*				|				|			| 															*/
/*	01/04/2011	|SDT			| 9.10		| RS232_MEAS_LectureBufTabChar								*/
/*				|				|			|															*/
/*	08/06/2011	|SDT			| 9.20		| RS232_MEAS_LectureBufferTestStand							*/
/*				|				|			| 															*/
/*	30/08/2011 	|SVE			| 9.4.0		| Ajout fonction RS232_MEAS_LectureBufAvanceTestStand()		*/ 
/*	06/09/2011 	|SVE			| 9.5.0		| Modif fonction RS232_MEAS_LectureBufAvanceTestStand()		*/ 
/*				|				|			| Ajout fonction RS232_MEAS_EcritLitChaineHEXATestStand()	*/
/*				|				|			| 															*/
/*	19/03/2013 	|TNI			| 9.6.0		| Ajout date Heure dans la fonction printf          		*/ 
/* -------------+---------------+-----------+-----------------------------------------------------------*/
/* Nom des fonctions :	RS232_MEAS_LectureBuffer														*/
/*						RS232_MEAS_LectureBufPattern													*/
/* 																										*/
/********************************************************************************************************/

#include "RS232.h"
#include "RS232_Def.h"
#include <formatio.h>
#include <userint.h>
#include <ansi_c.h>
#include <utility.h>

/* -------------------------------------------------------------------------*
 *	.DEFINITIONS DE VARIABLES GLOBALES			                            *
 * -------------------------------------------------------------------------*/

extern T_RS232_PORT Port;


/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_LectureBuffer 
 *
 *      .DESCRIPTION  		: 	Lecture du buffer cyclique de réception du port concerné à un moment donné (lecture sans effacement) et copie dans un buffer à une adresse donnée
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série																						   
 *								buffer : adresse du buffer dans lequel on effectue la recopie																   
 *								tailleCopie : taille des données copiées (toutes données confondues) renvoyé par la fonction								   
 *								dimMaxBuf : taille maximale admissible pour la copie (correspond à la taille du buffer dans lequel on effectue la copie)	   
 *								dimBuf : dimension totale du buffer cyclique copié renvoyé par la fonction													   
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
 *      .REMARQUES    		:   Il s'agit d'une copie du buffer cyclique de réception dans un autre buffer a un instant donné
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MEAS_LectureBuffer(int hdlSession, unsigned char *buffer, unsigned long *tailleCopie, unsigned long dimMaxBuf, unsigned long *dimBuf, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	long 	error = 0;    
	char 	errMsg[RS232_MSG_LEN] = {"\0"};
	int 	nbChar = 0;
	int 	oldValue;   

	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	*tailleCopie = 0;   
	
	// Désactive la génération des messages d'erreur en cas de Time Out
	oldValue = SetBreakOnLibraryErrors (0);
	
	SetComTime (hdlSession, 0.005);

	do
	{   
		// ==================================
		// = Lecture du buffer de réception =
		// ==================================
		error = ComRdByte (hdlSession);
		
		// On vérifie si on a reçu des caractères
		if (error > 0)
		{
			
			// ===============================================
			// = On comptabilise le nombre de caractère reçu =
			// ===============================================
			
			// On vérifie si le buffer est plein
			if ( (nbChar + 1) > dimMaxBuf-1)
			{
				// Le buffer est plein on le rempli avec les caractères reçus et on sort de la fonction
				break;
			}
			else
			{
				// Le buffer n'est pas plein on enregistre les caractères reçus et on continu
				buffer[nbChar++] = error;
				buffer[nbChar] = '\0';
			}
		}
	} 
	// On arrête la recherche dès que :
	//	- Une erreur est rencontrée lors de la lecture de la COM.
	// error = -99 I/O operation timed out. 
	while (error >= 0);
	
	// réactive la génération des messages d'erreur
	SetBreakOnLibraryErrors (oldValue);

	// Gestion d'erreur ReturnRS232Err
	if (error < 0 && error != -99)
   	{
		RS232_MAIN_ErrorManager (hdlSession, error, errMsg); 
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	strcpy(errorMsg, errMsg);
      	return S_FALSE;
   	}
	
	// MAJ du nombre de caractère dans le buffer de réception
	*tailleCopie = nbChar;    
	return S_OK;
}


/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_LectureBufferTestStand 
 *
 *      .DESCRIPTION  		: 	Lecture du buffer cyclique de réception du port concerné à un moment donné (lecture sans effacement) et copie dans un buffer à une adresse donnée
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série																						   
 *								buffer : adresse du buffer dans lequel on effectue la recopie																   
 *								tailleCopie : taille des données copiées (toutes données confondues) renvoyé par la fonction								   
 *								dimMaxBuf : taille maximale admissible pour la copie (correspond à la taille du buffer dans lequel on effectue la copie)	   
 *								dimBuf : dimension totale du buffer cyclique copié renvoyé par la fonction													   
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
 *      .REMARQUES    		:   Il s'agit d'une copie du buffer cyclique de réception dans un autre buffer a un instant donné
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MEAS_LectureBufferTestStand(int hdlSession, char *buffer, unsigned long *tailleCopie, unsigned long dimMaxBuf, unsigned long *dimBuf, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	long 	error = 0;    
	char 	errMsg[RS232_MSG_LEN] = {"\0"};
	int 	nbChar = 0;
	int 	oldValue;   

	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	*tailleCopie = 0;   
	
	// Désactive la génération des messages d'erreur en cas de Time Out
	oldValue = SetBreakOnLibraryErrors (0);
	
	SetComTime (hdlSession, 0.005);

	do
	{   
		// ==================================
		// = Lecture du buffer de réception =
		// ==================================
		error = ComRdByte (hdlSession);
		
		// On vérifie si on a reçu des caractères
		if (error > 0)
		{
			
			// ===============================================
			// = On comptabilise le nombre de caractère reçu =
			// ===============================================
			
			// On vérifie si le buffer est plein
			if ( (nbChar + 1) > dimMaxBuf-1)
			{
				// Le buffer est plein on le rempli avec les caractères reçus et on sort de la fonction
				break;
			}
			else
			{
				// Le buffer n'est pas plein on enregistre les caractères reçus et on continu
				buffer[nbChar++] = error;
				buffer[nbChar] = '\0';
			}
		}
	} 
	// On arrête la recherche dès que :
	//	- Une erreur est rencontrée lors de la lecture de la COM.
	// error = -99 I/O operation timed out. 
	while (error >= 0);
	
	// réactive la génération des messages d'erreur
	SetBreakOnLibraryErrors (oldValue);

	// Gestion d'erreur ReturnRS232Err
	if (error < 0 && error != -99)
   	{
		RS232_MAIN_ErrorManager (hdlSession, error, errMsg); 
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	strcpy(errorMsg, errMsg);
      	return S_FALSE;
   	}
	
	// MAJ du nombre de caractère dans le buffer de réception
	*tailleCopie = nbChar;    
	return S_OK;
}





/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_LectureBufPattern
 *
 *      .DESCRIPTION  		: 	Lecture du buffer cyclique de réception du port concerné à un moment donné (lecture sans effacement) et copie dans un buffer à une adresse donnée
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *								buffer : adresse du buffer dans lequel on effectue la recopie
 *								ulTailleBuffer : taille de Buffer
 *								ulBufInfo : retourne la taillu buffer lu, sinon erreur retourne 0
 *								sPatternCherche : Chaine recherchée dans le buffer cyclique
 *								dTimeout : Timeout sur la recherche de la pattern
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
 *      .REMARQUES    		:   Il s'agit d'une copie du buffer cyclique de réception dans un autre buffer a un instant donné
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	05/09/2008
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MEAS_LectureBufPattern(int hdlSession, char *sBuffer, unsigned long ulTailleBuffer, unsigned long *ulBufInfo, char sPatternCherche[30], double dTimeout, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long 	error = 0;
	int 	nbChar = 0;
	long 	count = GetTickCount();
	long 	timeOut = (long)(dTimeout * 1000);
	char 	*patternAdr = NULL;
	int 	oldValue;
	
	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	strcpy(sBuffer, "");
	*ulBufInfo = 0;
	
	// Désactive la génération des messages d'erreur en cas de Time Out
	oldValue = SetBreakOnLibraryErrors (0);

	do
	{   
		// ==================================
		// = Lecture du buffer de réception =
		// ==================================
		error = ComRdByte (hdlSession);
		
		// On ne tient pas compte du Time Out renvoyé par la fonction ComRdByte
		if (error == -99)
			error = 0;
		
		// On vérifie si on a reçu des caractères
		if (error > 0)
		{
			
			// ===============================================
			// = On comptabilise le nombre de caractère reçu =
			// ===============================================
			// 
			// On vérifie si le buffer est plein
			if ( (nbChar + 1) > ulTailleBuffer-1)
			{
				// Le buffer est plein on le rempli avec les caractères reçus et on sort de la fonction
				break;
			}
			else
			{
				// Le buffer n'est pas plein on enregistre les caractères reçus et on continu
				sBuffer[nbChar++] = error;
				sBuffer[nbChar] = '\0';
			}

			// =======================================
			// = Recherche du pattern dans le buffer =
			// =======================================
			patternAdr = strstr (sBuffer, sPatternCherche);

		}
	} 
	// On arrête la recherche dès que :
	//	- Le pattern recherché est  trouvé,
	//	- On a atteint le Time Out sans avoir trouvé le pattern,
	//	- Une erreur est rencontrée lors de la lecture de la COM.
	while ( (patternAdr == NULL) && ((GetTickCount() - count) < timeOut) && (error >= 0) );

	// résactive la génération des messages d'erreur
	SetBreakOnLibraryErrors (oldValue);

	// ====================
	// = Gestion d'erreur =
	// ====================
	if ( error < 0 )
   	{
		// Erreur rencontré sur les fonctions RS232
		strcpy (errorMsg, GetRS232ErrorString (error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}

	// On vérifie si on a détecté le pattern recherché 
	if (patternAdr != NULL)
	{
		// MAJ du nombre de caractère dans le buffer de réception
		*ulBufInfo = nbChar;
	}

	return S_OK;
}


/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_LectureBufTabChar
 *
 *      .DESCRIPTION  		: 	Lecture du buffer cyclique de réception du port concerné à un moment donné (lecture sans effacement) et copie dans un buffer à une adresse donnée
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *								buffer : adresse du buffer dans lequel on effectue la recopie
 *								ulTailleBuffer : taille de Buffer
 *								ulBufInfo : retourne la taillu buffer lu, sinon erreur retourne 0
 *								cCarCherche : Chaine recherchée dans le buffer cyclique
 *								dTimeout : Timeout sur la recherche de la pattern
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
 *      .REMARQUES    		:   Il s'agit d'une copie du buffer cyclique de réception dans un autre buffer a un instant donné
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/04/2011
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MEAS_LectureBufTabChar(int hdlSession, char *sBuffer, unsigned long ulTailleBuffer, unsigned long *ulBufInfo, char cCarCherche, double dTimeout, short *errorOccurred, long *errorCode, char *errorMsg) 
{
int iCarLu = 0;
int inQLen = 0;
int nbChar = 0;
long count = GetTickCount();
long timeOut = (long)(dTimeout * 1000);
char bufferTmp[RS232_BUF_HARD_RX_DEFAUT] = {'\0'};
int iCarTrouve = 0 ;
int oldValue;
	
	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	strcpy(sBuffer, "");
	*ulBufInfo = 0;
	
	// Désactive la génération des messages d'erreur en cas de Time Out
	oldValue = SetBreakOnLibraryErrors (0);

	do
	{   
		// ==================================
		// = Lecture du buffer de réception =
		// ==================================
		iCarLu = ComRdByte (hdlSession);
		
		// On vérifie si on a reçu des caractères
		if (iCarLu >= 0)
		{
			
			// ===============================================
			// = On comptabilise le nombre de caractère reçu =
			// ===============================================
			// 
			// On vérifie si le buffer est plein
			if ( (nbChar + 1) > ulTailleBuffer-1)
			{
				// Le buffer est plein on le rempli avec les caractères reçus et on sort de la fonction
				break;
			}
			else
			{
				// Le buffer n'est pas plein on enregistre les caractères reçus et on continu
				sBuffer[nbChar] = iCarLu;
				nbChar++;
			}

			// =======================================
			// = Recherche du pattern dans le buffer =
			// =======================================
//			patternAdr = strstr (sBuffer, sPatternCherche);
		   if(sBuffer[nbChar - 1] == cCarCherche) iCarTrouve = 1;
		}
	
	} 
	// On arrête la recherche dès que :
	//	- Le pattern recherché est  trouvé,
	//	- On a atteint le Time Out sans avoir trouvé le pattern,
	//	- Une erreur est rencontrée lors de la lecture de la COM.
	while ( (iCarTrouve == 0) && ((GetTickCount() - count) < timeOut) && (iCarLu >= 0) );

	// résactive la génération des messages d'erreur
	SetBreakOnLibraryErrors (oldValue);

	// ====================
	// = Gestion d'erreur =
	// ====================
	if ( iCarLu < 0 )
   	{
		// Erreur rencontré sur les fonctions RS232
		strcpy (errorMsg, GetRS232ErrorString (iCarLu));
   		*errorOccurred = TRUE;
     	*errorCode = iCarLu;
      	return S_FALSE;
   	}

	// On vérifie si on a détecté le pattern recherché 
	if (iCarTrouve == 1)
	{
		// MAJ du nombre de caractère dans le buffer de réception
		*ulBufInfo = nbChar;
	}

	return S_OK;
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_LectureBufAvance
 *
 *      .DESCRIPTION  		: 	Lecture du buffer de réception du port concerné
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *								buffer : adresse du buffer dans lequel on effectue la recopie
 *								ulTailleBuffer : taille de Buffer
 *								ulBufInfo : retourne la taillu buffer lu, sinon erreur retourne 0
 *								cCarCherche : Chaine recherchée dans le buffer 
 *								iDisableCarCherche : Si =1 continue la lecture du port même si le cCarCherche a été trouvé 
 *								dTimeout : Timeout sur la recherche de la pattern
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
 *      .REMARQUES    		:   Il s'agit d'une copie du buffer de réception dans un autre buffer a un instant donné
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	30/08/2011
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_MEAS_LectureBufAvanceTestStand(int hdlSession, char *sBufALire, unsigned long ulTailleBufALire, unsigned long *ulTailleBufLu, char cCarCherche, int iDisableCarCherche, double dTimeout, short *errorOccurred, long *errorCode, char *errorMsg) 
{
int iCarLu = 0;
int nbChar = 0;
long count = GetTickCount();
long timeOut = (long)(dTimeout * 1000);
int iCarTrouve = 0 ;
int oldValue;
	
	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	strcpy(sBufALire, "");
	*ulTailleBufLu = 0;
	
	// Désactive la génération des messages d'erreur en cas de Time Out
	oldValue = SetBreakOnLibraryErrors (0);

	do
	{   
		// ==================================
		// = Lecture du buffer de réception =
		// ==================================
		iCarLu = ComRdByte (hdlSession);
		
		// On vérifie si on a reçu des caractères
		if (iCarLu >= 0)
		{
			
			// ===============================================
			// = On comptabilise le nombre de caractère reçu =
			// ===============================================
			// 
			// On vérifie si le buffer est plein
			if ( (nbChar + 1) > ulTailleBufALire-1)
			{
				// Le buffer est plein on le rempli avec les caractères reçus et on sort de la fonction
				sBufALire[nbChar] = iCarLu;		//06/09/2011
				nbChar++;						//06/09/2011
				break;
			}
			else
			{
				// Le buffer n'est pas plein on enregistre les caractères reçus et on continu
				sBufALire[nbChar] = iCarLu;
				nbChar++;
			}

			// =======================================
			// = Recherche du pattern dans le buffer =
			// =======================================
		    if(iDisableCarCherche!=1)
			{	
				if(sBufALire[nbChar - 1] == cCarCherche) iCarTrouve = 1;
			}	
		}
	
	} 
	// On arrête la recherche dès que :
	//	- Le pattern recherché est  trouvé,
	//	- On a atteint le Time Out sans avoir trouvé le pattern,
	//	- Une erreur est rencontrée lors de la lecture de la COM.
	while ( (iCarTrouve == 0) && ((GetTickCount() - count) < timeOut) && (iCarLu >= 0) );

	// résactive la génération des messages d'erreur
	SetBreakOnLibraryErrors (oldValue);

	// ====================
	// = Gestion d'erreur =
	// ====================
	if ( nbChar == 0 && iCarLu < 0) //si aucun caractere lu
   	{
		// Erreur rencontré sur les fonctions RS232
		strcpy (errorMsg, GetRS232ErrorString (iCarLu));
   		*errorOccurred = TRUE;
     	*errorCode = iCarLu;
      	return S_FALSE;
   	}

	// MAJ du nombre de caractère dans le buffer de réception
	*ulTailleBufLu = nbChar;

	return S_OK;
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_EcritLitChaineHEXATestStand
 *
 *      .DESCRIPTION  		: 	Ecriture puis Lecture d'une chaine en Hexadecimal
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *								sBufAEcrire : Buffer en hexadécimal à ecrire, du type "FF0AFD1E"
 *								ulTailleBufEcrire : taille de Buffer à écrire
 *								sBufALire : Buffer en hexadécimal à lire
 *								ulTailleBufALire : taille de Buffer à lire
 *								ulTailleBufLu : taille de Buffer à lu
 *								dTimeout : Timeout sur la recherche de la pattern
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
 *      .CREATION     		:	06/09/2011
 *****************************************************************************/

int __declspec(dllexport) __stdcall RS232_MEAS_EcritLitChaineHEXAparOctetTestStand(int hdlSession,char *sBufAEcrire, unsigned long ulNbOctetBufEcrire, char *sBufALire, unsigned long ulNbOctetBufALire, unsigned long *ulNbOctetBufLu, double dTimeout,short *errorOccurred, long *errorCode, char *errorMsg) 
{
char tcChaineAEcrireHEXA[RS232_BUF_HARD_TX_DEFAUT], tcChaineALireASCII[RS232_BUF_HARD_RX_DEFAUT];
unsigned long iTailleLu;

	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
 	*ulNbOctetBufLu = 0;

	//ASCII->HEXA
	RS232_CONF_ASCIIenHEXA(sBufAEcrire, ulNbOctetBufEcrire*2,tcChaineAEcrireHEXA, errorOccurred, errorCode, errorMsg);
	//ECRITURE PORT
	RS232_CONF_EcrirePortTestStand(hdlSession,tcChaineAEcrireHEXA, ulNbOctetBufEcrire, errorOccurred, errorCode, errorMsg); // ulTailleBufEcrire/2 car on a transformé de octets en 1car ("FF" en 255)

	//RS232_MAIN_PurgeRxPort(hdlSession, errorOccurred, errorCode, errorMsg);
	//LECTURE PORT
	RS232_MEAS_LectureBufAvanceTestStand(hdlSession, tcChaineALireASCII, ulNbOctetBufALire, &iTailleLu, '\0', 1, dTimeout, errorOccurred, errorCode, errorMsg); 
	//HEXA->ASCII
	sBufALire[0] = '\0';
	RS232_CONF_HEXAenASCII(tcChaineALireASCII, iTailleLu, sBufALire, errorOccurred, errorCode, errorMsg);
	StringUpperCase(sBufALire);

	*ulNbOctetBufLu = iTailleLu;
	
return S_OK;	
}	



/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_Printf 
 *
 *      .DESCRIPTION  		: 	
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/09/2008
 *****************************************************************************/ 
void __declspec(dllexport) __stdcall RS232_MEAS_Printf(char *sBuffer, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	char ch[80+1] = {0};
	char chmilli[80+1] = {0};
	SYSTEMTIME pstructtime;
	
	*errorOccurred = *errorCode = 0;
	 
	strcpy(errorMsg, "");
	
	// Récupération temps puis on affiche les résultats .
	//--------------------------------------------------
	GetLocalTime (&pstructtime);
	
	sprintf (ch, "%02d:%02d:%02d:", pstructtime.wHour,  pstructtime.wMinute, pstructtime.wSecond);
	sprintf (chmilli, "[%02d:%02d:%02d:%03d] ", pstructtime.wHour,  pstructtime.wMinute, pstructtime.wSecond, pstructtime.wMilliseconds);

	printf(chmilli); 
	//Temporisation en seconde
	printf(sBuffer); 
}

/*****************************************************************************
 *
 *      .NOM				: 	RS232_MEAS_Tempo 
 *
 *      .DESCRIPTION  		: 	Temporisation de n seconde
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/09/2008
 *****************************************************************************/ 
void __declspec(dllexport) __stdcall RS232_MEAS_Tempo(double dSleep, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{  
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 

	//Temporisation en seconde
	Sleep(dSleep*1000);
}


