/************************************************************************
*                     SAGEM Bayonne - UFR					        	*
*************************************************************************
*																		*
*	 Module	 : PROCESSFCT												*
*                                                                       *
*    Objet   : Fonctions de gestions des process						*
*                                                                       *
*	-> Ajouter dans le projet 		psapi.lib							*
************************************************************************/
#include <windows.h>
#include <formatio.h>
#include <psapi.h>
#include "PROCESSFCT.h"

/* Récupération de l'ID d'un process à partir de son nom */
HANDLE getProcessNameForID_Proces( DWORD processID, char *ProcessName ,HMODULE *hMod);

/********************************************************************/
/* Récupération de l'ID d'un process à partir de son nom			*/
/********************************************************************/
HANDLE getProcessNameForID_Proces (DWORD processID, char *ProcessName, HMODULE *ptrhMod)
{
	char szProcessName[MAX_PATH] = "unknown";
	char sFileName[256+1] ;
	HMODULE hMod;
	DWORD cbNeeded;

	// Mettre PROCESS_ALL_ACCESS pour pouvoir terminer un process
	HANDLE hProcess = OpenProcess (PROCESS_ALL_ACCESS, FALSE, processID);

	// Récupération du nom des process
	ProcessName[0] = '\0';
	if (hProcess)
	{
		if (EnumProcessModules (hProcess, &hMod, sizeof(hMod), &cbNeeded))
		{
			GetModuleBaseName (hProcess, hMod, szProcessName, sizeof(szProcessName));
			strcpy (ProcessName, szProcessName);
			GetModuleFileName (hMod, sFileName, sizeof(sFileName));
			*ptrhMod = hMod;
		}
	}
	return (hProcess);
}

/********************************************************************/
/* Recherhe d'un process donné										*/
/*																	*/
/* Entrée : processName to found from the list						*/
/*		(could be the beginning of the process Name					*/
/*		return a negative value if Fail								*/
/*			-> 	-1 error in the process list						*/
/*				-2 invalide processname								*/
/*		PROCESSFCT_EXISTANT si le process tourne					*/
/*		PROCESSFCT_INCONNU si le process ne tourne pas				*/
/********************************************************************/
int PROCESSFCT_ExistenceProcess (const char *findProcessName)
{
	int functionResult = 0; 
    unsigned int i;
	char processName[MAX_PATH];
	HANDLE hndProcess;
	//UINT  uExitCode;
	//LPDWORD lpExitCode = &uExitCode;
    DWORD aProcesses[1024], cbNeeded, cProcesses;
    HMODULE hMod;
    
	if (*findProcessName == '\0' || findProcessName == NULL)
		return -2;		// invalide process name

	if (!EnumProcesses (aProcesses, sizeof(aProcesses), &cbNeeded))
		return - 1; 	// error getting process list

	// Calculate how many process identifiers were returned.
	cProcesses = cbNeeded / sizeof(DWORD);

	for (i = 0; functionResult == 0 && i < cProcesses; i++)
	{
		hndProcess = getProcessNameForID_Proces (aProcesses[i], processName, &hMod);
		if (!CompareBytes (processName, 0, findProcessName, 0, strlen(findProcessName), 0))
		{
			// Le Process tourne bien
			CloseHandle(hndProcess);
			return PROCESSFCT_EXISTANT;
		}
		CloseHandle(hndProcess);
	}
	return PROCESSFCT_INCONNU;
}

// Terminate founded process
//	Input : processName to found from the list (could be the beginning of the process Name
//	return a negative value if Fail -> 	-1 error in the process list
//										-2 invalide processname
//	return 1 if searching process is founded & terminated
//	otherwise return 0 
int terminateProcess_Proces (const char *findProcessName)
{
	int 	functionResult=0; 
	char 	processName[MAX_PATH];
	HANDLE 	hndProcess;
	UINT  	uExitCode;
	LPDWORD lpExitCode=&uExitCode;
    // Get the list of process identifiers.
    DWORD 	aProcesses[1024], cbNeeded, cProcesses;
    HMODULE hMod;
    unsigned int i;
    
		if ((*findProcessName=='\0') || (findProcessName==NULL))
			return -2;	// invalide process name

	    if (!EnumProcesses (aProcesses, sizeof(aProcesses), &cbNeeded))
	        return -1; 	// error getting process list

	    // Calculate how many process identifiers were returned.
	    cProcesses = cbNeeded/sizeof(DWORD);

	    for (i=0; functionResult==0 && i<cProcesses; i++ )		
	    {
	        hndProcess = getProcessNameForID_Proces (aProcesses[i], processName ,&hMod);
			if (!CompareBytes (processName, 0, findProcessName, 0, strlen(findProcessName), 0))
			{								 
				GetExitCodeProcess (hndProcess, lpExitCode);
		    	if (TerminateProcess (hndProcess, uExitCode ))//;
		    		functionResult=1;
	        }
			CloseHandle(hndProcess);
		}
		
	return (functionResult) ;
}

