
#include "Telnet_Def.h"
#include <cvintwrk.h>
#include <formatio.h>
#include <ansi_c.h>
#include <utility.h>




int __declspec(dllexport) __stdcall Telnet_CONF_EcrirePortByte(int hdlSession, int ecrire, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long error = 0;
	 int WrittenBytes=0;

	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
	
	// ========================================
	// = Ecriture des données sur le port COM =
	// ========================================
	error = InetTelnetWrite(hdlSession, ecrire,"",1,&WrittenBytes,2500);
	
	// ====================
	// = Gestion d'erreur =
	// ====================
	if (error < 0)
   	{
		strcpy (errorMsg, InetGetErrorMessage(error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	return S_OK; 
}
 
	

int __declspec(dllexport) __stdcall Telnet_CONF_HEXAenASCII(char *pcChaineHEXA,int iTailleChaineHEXA, char *pcChaineASCII, short *errorOccurred, long *errorCode, char *errorMsg) 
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
		strcpy (errorMsg, "Conversion Error");
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	return S_OK; 
	
}	
	

int __declspec(dllexport) __stdcall Telnet_CONF_ASCIIenHEXA(char *pcChaineASCII,int iTailleChaineASCII, char *pcChaineHEXA, short *errorOccurred, long *errorCode, char *errorMsg) 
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
		strcpy (errorMsg, "Conversion Error");
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	return S_OK; 
	
}	



int __declspec(dllexport) __stdcall Telnet_CONF_EcrirePort(int hdlSession, char *ecrire, unsigned long lngEcrire, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long error = 0;
	int writtenbytes=0;

	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
	
	// ========================================
	// = Ecriture des données sur le port COM =
	// ========================================
//	error = ComWrt (hdlSession, ecrire, lngEcrire);
	
	error= InetTelnetWrite(hdlSession,ecrire,"",lngEcrire,&writtenbytes,2500);

	// ====================
	// = Gestion d'erreur =
	// ====================
	if (error < 0)
   	{
		strcpy (errorMsg, InetGetErrorMessage (error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	
	return S_OK; 
}
