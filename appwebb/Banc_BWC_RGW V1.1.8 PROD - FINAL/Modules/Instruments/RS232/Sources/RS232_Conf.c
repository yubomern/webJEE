/************************************************************************************************************************/
/*                                                                 														*/
/*    Nom du fichier		:  RS232_Conf																				*/
/*                         								,                   											*/
/************************************************************************************************************************/
/*                         	Evolutions				                        											*/
/* _____________________________________________________________________________________________________________________*/
/*     Date    	|   Auteur	  	| Version 	|            Description        											*/
/* _____________|_______________|___________|___________________________________________________________________________*/
/*  12/09/2007 	|E.LANDEAU		| 1.00  	| Fichier de configuration de   											*/ 
/*				|				|			| la DLL RS232																*/
/*  02/09/2008 	|SVE			| 5.00  	| Rajout   																	*/ 
/*				|				|			| RS232_CONF_EcrirePortTestStand() 											*/
/*				|				|			|																			*/
/*	12/07/2010	|GCX			| 9.00		| Supression des fonctions ne faisant pas appel à rs232.h   				*/  
/*																														*/
/*	30/08/2011 	|SDT			| 9.3.0		| Ajout fonction RS232_CONF_EcrirePortByte()								*/ 
/*|				|				|																						*/
/*	30/08/2011 	|SVE			| 9.4.0		| Ajout fonction RS232_CONF_SetComTime()									*/ 
/*				|				|			|																			*/
/* ---------------------------------------------------------------------------------------------------------------------*/
/* Nom des fonctions :	RS232_CONF_EcrirePort																			*/
/*						RS232_CONF_RS232_CONF_EcrirePortTestStand														*/
/*																														*/
/************************************************************************************************************************/

#include "RS232.h"
#include "RS232_Def.h"
#include <formatio.h>
#include <ansi_c.h>
#include <utility.h>

/* -------------------------------------------------------------------------*
 *	.DEFINITIONS DE VARIABLES GLOBALES			                            *
 * -------------------------------------------------------------------------*/

extern T_RS232_PORT Port;

/*****************************************************************************
 *
 *      .NOM				: 	RS232_CONF_EcrirePort 
 *
 *      .DESCRIPTION  		: 	Ecriture d'une chaine sur un port série (Synchrone et Assynchrone)
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *								ecrire : chaine de caractère à envoyer
 *								lngEcrire : longueur de la chaine à envoyer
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
 *      .REMARQUES    		:   Le mode Synchrone ou Assynchrone est défini au moment de l'ouverture du port
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_CONF_EcrirePort(int hdlSession, unsigned char *ecrire, unsigned long lngEcrire, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long error = 0;


	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
	
	// ========================================
	// = Ecriture des données sur le port COM =
	// ========================================
	error = ComWrt (hdlSession, ecrire, lngEcrire);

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
 *      .NOM				: 	RS232_CONF_EcrirePortChaine 
 *
 *      .DESCRIPTION  		: 	Ecriture d'une chaine sur un port série (Synchrone et Assynchrone)
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *								ecrire : chaine de caractère à envoyer
 *								lngEcrire : longueur de la chaine à envoyer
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
 *      .REMARQUES    		:   Idem fontion RS232_CONF_EcrirePort() sauf utilisable sous TestStand
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/09/2007
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_CONF_EcrirePortTestStand(int hdlSession, char *ecrire, unsigned long lngEcrire, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long error = 0;


	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
	
	// ========================================
	// = Ecriture des données sur le port COM =
	// ========================================
	error = ComWrt (hdlSession, ecrire, lngEcrire);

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
 *      .NOM				: 	RS232_CONF_EcrirePortByte 
 *
 *      .DESCRIPTION  		: 	Ecriture d'une chaine sur un port série (Synchrone et Assynchrone)
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série
 *								ecrire : chaine de caractère à envoyer
 *								lngEcrire : longueur de la chaine à envoyer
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
 *      .REMARQUES    		:   Idem fontion RS232_CONF_EcrirePort() sauf utilisable sous TestStand
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	31/08/2011
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_CONF_EcrirePortByte(int hdlSession, int ecrire, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long error = 0;


	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
	
	// ========================================
	// = Ecriture des données sur le port COM =
	// ========================================
	error = ComWrtByte (hdlSession, ecrire);
	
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
 *      .NOM				: 	RS232_CONF_SetComTime 
 *
 *      .DESCRIPTION  		: 	Affecte la valeur du TimeOut lors de la Lecture d'un port
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série renvoyé par la fonction
 *								dValSetComTimeOut : Valeur du SetComTime (du TimeOut de lecture) 
 *								iActiveRetourValParDefaut : Si =1 Reotur à la valeur lors de L'Open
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
 *      .CREATION     		:	30/08/2011
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_CONF_SetComTime(int hdlSession, double dValSetComTimeOut, int iActiveRetourValParDefaut, short *errorOccurred, long *errorCode, char *errorMsg) 
{
int	error = 0;

	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	if(iActiveRetourValParDefaut == 1)
	{	
		error = SetComTime (hdlSession, RS232_COM_TIME_OUT);
	}
	else
	{
		error = SetComTime (hdlSession, dValSetComTimeOut);
	}
	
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
 *      .NOM				: 	RS232_CONF_HEXAenASCII 
 *
 *      .DESCRIPTION  		: 	Transforme une chaine Hexa en chaine ASCII
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série renvoyé par la fonction
 *								pcChaineHEXA (entrée): chaine en HEXA 
 *								iTailleChaineHEXA : taille de la chaine en HEXA
 *								pcChaineASCII (sortie): Chaine en ASCII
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
 *                           en entrée on a un tableau de char du type "1,255,10,10". 
 *                           on le transforme en une chaine texte, pour obtenir en sortie "01FF0A0A" ou plutôt un tableau de char "0,1,F,F,0,A,0,A"
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	30/08/2011
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_CONF_HEXAenASCII(char *pcChaineHEXA,int iTailleChaineHEXA, char *pcChaineASCII, short *errorOccurred, long *errorCode, char *errorMsg) 
{
int	error = 0;
int iCptASCII, iCptHEXA;
unsigned char ucCharDizaine, ucCharUnite, ucCharHEXA;	
char sChar[2] ="\0\0";

// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	//par exemple, pcChaineHEXA[]="0xBA" (186)
	for(iCptASCII=0,iCptHEXA=0; iCptHEXA<iTailleChaineHEXA ;iCptHEXA++,iCptASCII=iCptASCII+2)
	{

		ucCharHEXA = pcChaineHEXA[iCptHEXA]; 	 		// ucCharHEXA=186(0xBA) dans notre exemple
		ucCharDizaine = ucCharHEXA / 0x10; 		 		// ucCharDizaine=11(0xB)  dans notre exemple
		ucCharUnite =  ucCharHEXA - (ucCharDizaine * 0x10);// 186 - (11x16) = 10 (0xA)
		Fmt(pcChaineASCII,"%s<%s%x%x",pcChaineASCII,ucCharDizaine, ucCharUnite);  //"BA"

	}	
	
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
 *      .NOM				: 	RS232_CONF_HEXAenASCII 
 *
 *      .DESCRIPTION  		: 	Transforme une chaine Hexa en chaine ASCII
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	hdlSession : identifiant du port série renvoyé par la fonction
 *								pcChaineASCII (entrée): chaine en ASCII 
 *								iTailleChaineASCII : taille de la chaine en ASCII
 *								pcChaineHEXA (sortie): Chaine en HEXA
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
 *								en entrée on a une chaine texte du type "01FF0A0A" ou plutôt un tableau de char "0,1,F,F,0,A,0,A". 
 * 								on la transforme en tableau de char, pour obtenir en sortie "1,255,10,10"
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	30/08/2011
 *****************************************************************************/
int __declspec(dllexport) __stdcall RS232_CONF_ASCIIenHEXA(char *pcChaineASCII,int iTailleChaineASCII, char *pcChaineHEXA, short *errorOccurred, long *errorCode, char *errorMsg) 
{
int	error = 0;
int iCptASCII, iCptHEXA;
int iCharDizaine, iCharUnite;	
unsigned char sChar[2] ="\0\0";

// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	//par exemple, pcChaineASCII[]="1A"
	for(iCptASCII=0,iCptHEXA=0; iCptASCII<iTailleChaineASCII ;iCptHEXA++,iCptASCII=iCptASCII+2)
	{
		sChar[0] = pcChaineASCII[iCptASCII];
		Scan (sChar,"%s>%x",&iCharDizaine);  //iCharDizaine = 1, dans notre exemple
			
		sChar[0] = pcChaineASCII[iCptASCII+1];
		Scan (sChar,"%s>%x",&iCharUnite);	 //iCharUnite = 10(0xA) dans notre exemple

		pcChaineHEXA[iCptHEXA]= iCharDizaine * 0x10 + iCharUnite;  // soit 1 x 16(0xA) + 10(0xA) = 26(0x1A) dans notre exemple	
	}	
	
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
	
