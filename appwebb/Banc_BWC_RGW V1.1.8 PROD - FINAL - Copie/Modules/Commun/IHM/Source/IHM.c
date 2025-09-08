#include <utility.h>
#include <ansi_c.h>
#include <cvirte.h>		
#include <userint.h>
#include "IHM.h"



int iCtrlBouton;
int EventID;
int EventPanel;


static int panelHandle;
clock_t DebTempTest;
int TimeOutTest=2000; 

#include <cvirte.h>

int __stdcall DllMain (HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	switch (fdwReason)
	{
		case DLL_PROCESS_ATTACH:
			if (InitCVIRTE (hinstDLL, 0, 0) == 0)		
				return 0;
			break;
		case DLL_PROCESS_DETACH:
			if (!CVIRTEHasBeenDetached())		
			{
				CloseCVIRTE ();		
			}
			break;
	}

	return 1;
}

int __stdcall DllEntryPoint (HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
	 return DllMain (hinstDLL, fdwReason, lpvReserved);
}

int InitUIForDLL (void)
{
	
	int iEtatboutton=-1,
	iEtatboutton_1=-1, 
	iEtatboutton_2=-1;
                      			   	
	if ((panelHandle = LoadPanelEx (0, "IHM.uir", PANEL, __CVIUserHInst)) < 0)
		return -1;
	
	DisplayPanel (panelHandle);
	
	SetActivePanel (panelHandle) ;
	
	ProcessDrawEvents ();
	
	DebTempTest=clock();
	
	do
	{
		GetUserEvent(0, &EventPanel, &EventID);  //attente d'un evenement  
	}
	while ((EventID!=0)&& ((clock()-DebTempTest)<TimeOutTest)); 
	
	GetCtrlVal (panelHandle, PANEL_TB_MODE_PROTO, &iEtatboutton_1);
	GetCtrlVal (panelHandle, PANEL_TB_MODE_PROTO_2, &iEtatboutton_2); 
	
	if (iEtatboutton_1)
	{
	    iEtatboutton=1;
		SetCtrlAttribute (panelHandle, PANEL_TB_MODE_PROTO, ATTR_DIMMED, 1);
		SetCtrlAttribute (panelHandle,PANEL_TB_MODE_PROTO_2 , ATTR_DIMMED, 1);  
	}	
	else if (iEtatboutton_2)        
		iEtatboutton=0;  

	return iEtatboutton;
}

void Affiche_en_boucle()
{

	
	
   Delay(1);
   SetCtrlAttribute (panelHandle,PANEL_TEXTMSG , ATTR_VISIBLE, 0);
   ProcessDrawEvents (); 
   Delay(1);
   SetCtrlAttribute (panelHandle,PANEL_TEXTMSG , ATTR_VISIBLE, 1);
   ProcessDrawEvents ();   

}

void DiscardUIObjectsForDLL (void)
{
                                  
	if (panelHandle > 0)
	{
		DiscardPanel (panelHandle);
		HidePanel (panelHandle);
		panelHandle = 0;
	}
}


