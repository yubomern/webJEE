


#include "Telnet_Def.h"
#include <cvintwrk.h>
#include <formatio.h>
#include <userint.h>
#include <ansi_c.h>
#include <utility.h>





void __declspec(dllexport) __stdcall Telnet_MEAS_Printf(char *sBuffer, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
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



void __declspec(dllexport) __stdcall Telnet_MEAS_Tempo(double dSleep, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{  
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 

	//Temporisation en seconde
	Sleep(dSleep*1000);
}





///Avril 2016 Atef T Ajout Telnet







int __declspec(dllexport) __stdcall Telnet_MEAS_LectureBufPattern(int hdlSession, char *sBuffer, unsigned long ulTailleBuffer, unsigned long *ulBufInfo, char sPatternCherche[1024], double dTimeout, short *errorOccurred, long *errorCode, char *errorMsg) 
{
	long 	error = 0;
	
	long 	timeOut = (long)(dTimeout * 1000);
	 
	
	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	strcpy(sBuffer, "");
	*ulBufInfo = 0;
	
	// Désactive la génération des messages d'erreur en cas de Time Out
	
	
	error=InetTelnetReadUntil (hdlSession, sBuffer,ulTailleBuffer , sPatternCherche,timeOut);
	      

	// ====================
	// = Gestion d'erreur =
	// ====================
	if ( error < 0 )
   	{
		// Erreur rencontré sur les fonctions RS232
		strcpy (errorMsg, InetGetErrorMessage (error));
   		*errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}


	*ulBufInfo=strlen(sBuffer);
	return S_OK;
}














