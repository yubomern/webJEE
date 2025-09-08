
#include "windows.h"
#include <utility.h>
#include <ansi_c.h>
#include <userint.h> 
#include "Telnet_Def.h"
#include <cvintwrk.h>

 #define	VERSION	"S020160415" 


void __declspec(dllexport) __stdcall Telnet_MAIN_SoftVersion(char *versionLogicielle, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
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


int __stdcall Telnet_MAIN_DllMain (HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	switch (fdwReason)
	{
		case DLL_PROCESS_ATTACH :
			if (InitCVIRTE (hinstDLL, 0, 0) == 0)
				return 0;
				
			
			
			break;
		case DLL_PROCESS_DETACH:
		
			
		
		
			CloseCVIRTE ();
			break;
	}
	return 1;
}


int __stdcall Telnet_MAIN_DllEntryPoint (HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	switch (fdwReason)
	{
		case DLL_PROCESS_ATTACH :

		
			
			break;
		case DLL_PROCESS_DETACH:
		
		
			break;
	}
	return Telnet_MAIN_DllMain (hinstDLL, fdwReason, lpvReserved);
}




int __declspec(dllexport) __stdcall TelnetOpen (int *hdlSession,char *ipAdress,unsigned short RemotePort,unsigned short LocalPort, short *errorOccurred, long *errorCode, char *errorMsg)

{ int error = 0;
	
	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
	
	
	  
	 error= InetTelnetOpen(ipAdress,RemotePort,LocalPort);
	 

	 	if (error < 0)
   	{
		strcpy (errorMsg,"Erreur ouverture session Telnet");
		
		 *errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	   else
	
	{
	   *hdlSession=error;
			return S_OK; 
	
	
	}   
	
	 

}

		
		
		
		
int __declspec(dllexport) __stdcall TelnetClose (int hdlSession,short *errorOccurred, long *errorCode, char *errorMsg)

{
	long error = 0;

	// ================================================
	// = RAZ des paramètres de sorties de la fonction =
	// ================================================
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, ""); 
	
	
	 error= InetTelnetClose(hdlSession);

	 	if (error < 0)
   	{
		strcpy (errorMsg,"Erreur Fermeture session Telnet");
		
		 *errorOccurred = TRUE;
     	*errorCode = error;
      	return S_FALSE;
   	}
	  
	  
	return S_OK;  
	
	
}

