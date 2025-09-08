#include <ansi_c.h>
#include <cvirte.h>		
#include <userint.h>
#include <tsutil.h> 
#include "stdtst.h"
#include "tsapicvi.h"  
#include "IHM_Multipostes.h"

#define MAX_SLOT	4		//4 positions par ligne
#define MAX_CHAR	15

#define NB_LIGNE	2		//Max 2 lignes ou 8 positions

static int PanelHandle[MAX_SLOT*NB_LIGNE];		 // pour stocker les handle de chaque position
tTestData *tab_TestData[MAX_SLOT*NB_LIGNE];		 // pour stocker les contextes teststand de chaque position

static int i_gNbreDeTests = 5;			 // Nombre de tests configurés 
static char s_gTemp[1024];
 

//*******************************************************************//
//						 MAIN										 //
//*******************************************************************//
int main (int argc, char *argv[])
{
	if (InitCVIRTE (0, argv, 0) == 0)
		return -1;	/* out of memory */

	return 0;
}

//*******************************************************************//
//						 Quel Position pour quel panelHandle ?		 //
//*******************************************************************//
int NumeroPosition (int panel)
{
	int i;
	
	for (i = 0; i < (MAX_SLOT * NB_LIGNE); i++)
	{
		if (PanelHandle[i] == panel)
			return i;
	}
	return -1;
}

//*******************************************************************//
//						 CREATION DU PANNEAU						 //
//*******************************************************************//
void DLLEXPORT CreatePanel(int a_nPositionNumber, char sTitre[50], char sLibelleResultat[15], tTestData *testData, tTestError *testError)
{
	
    int error = 0;
	ErrMsg errMsg = {'\0'};
    ERRORINFO errorInfo;

	char 	l_sPanelName[MAX_CHAR] 	= {0};
	int		l_nPanelHeight 			= 0;
	int		l_nPanelWidth	 		= 0;
	
	int		l_nPanelTopPosition[MAX_SLOT*NB_LIGNE] 	= {0};
	int		l_nPanelLeftPosition[MAX_SLOT*NB_LIGNE] 	= {0};
	
	int		l_nCadreHeight			= 0;
	int		l_nCadreWidth			= 0;
	int		l_nEcartWidth			= 0;
	
	int		l_nMonitorID 			= 0;
	int		l_nMonitorHeight 		= 0;
	int		l_nMonitorWidth 		= 0;
	
	//Sauvegarde du contexte
	tab_TestData[a_nPositionNumber] = testData;
	
	//Creation du panneau 
	PanelHandle[a_nPositionNumber] = LoadPanelEx (0, "IHM_Multipostes.uir", PANEL, __CVIUserHInst);
	
	//Modification du nom en fonction du slot
	//sprintf(l_sPanelName,"POSITION N°%d",a_nPositionNumber+1);
	//SetCtrlVal(PanelHandle[a_nPositionNumber],PANEL_TEXTMSG_POSITION,l_sPanelName);
	SetCtrlVal(PanelHandle[a_nPositionNumber],PANEL_TEXTMSG_POSITION,sTitre);
	
	//Modification du libelle resultat
	SetCtrlVal(PanelHandle[a_nPositionNumber],PANEL_TEXTMSG_RESULT,sLibelleResultat);
	
	//Informations sur la taille de l'écran
	GetMonitorFromPanel (PanelHandle[a_nPositionNumber],&l_nMonitorID);
	GetMonitorAttribute (l_nMonitorID, ATTR_HEIGHT,&l_nMonitorHeight );
	GetMonitorAttribute (l_nMonitorID, ATTR_WIDTH ,&l_nMonitorWidth  ); 
	
	//Informations sur la taille du panneau
	GetPanelAttribute (PanelHandle[a_nPositionNumber], ATTR_HEIGHT,&l_nPanelHeight);
	GetPanelAttribute (PanelHandle[a_nPositionNumber], ATTR_WIDTH ,&l_nPanelWidth );
	
	//Calcul du positionnement
	l_nCadreWidth 	= (l_nMonitorWidth  / MAX_SLOT);
	l_nCadreHeight 	= (l_nMonitorHeight / (NB_LIGNE));
	l_nEcartWidth	= (l_nCadreWidth - l_nPanelWidth)/2;
	
	//Decoupage 8 Slots
	if(a_nPositionNumber<MAX_SLOT)
	{	
		l_nPanelLeftPosition[a_nPositionNumber] = l_nCadreWidth*(a_nPositionNumber+1);
		l_nPanelTopPosition[a_nPositionNumber] 	= l_nCadreHeight - ((l_nCadreHeight - l_nPanelHeight)/2) - l_nPanelHeight;
	}
	else
	{
		l_nPanelLeftPosition[a_nPositionNumber] = l_nCadreWidth*(a_nPositionNumber+1 - MAX_SLOT);
		l_nPanelTopPosition[a_nPositionNumber] 	= l_nCadreHeight + ((l_nCadreHeight - l_nPanelHeight)/2);
	}
	
	l_nPanelLeftPosition[a_nPositionNumber] = l_nPanelLeftPosition[a_nPositionNumber] - l_nCadreWidth + l_nEcartWidth ;
	
	//Positionnement du panneau
	SetPanelPos (PanelHandle[a_nPositionNumber],l_nPanelTopPosition[a_nPositionNumber],l_nPanelLeftPosition[a_nPositionNumber]);
	//SetActiveCtrl (PanelHandle[a_nPositionNumber], PANEL_DECORATION_2);
	
	//Retour des infos dans Teststand
	tsErrChk (TS_PropertySetValBoolean (testData->seqContextCVI, NULL, "FileGlobals.bPanneauCréé", 0, VTRUE));

	//Affichage du panneau
	DisplayPanel (PanelHandle[a_nPositionNumber]);
	RunUserInterface ();
	DiscardPanel(PanelHandle[a_nPositionNumber]);
	
Error:  
    if (error < 0)
        {
        testError->errorFlag = TRUE;
        testError->errorCode = error;
        testData->replaceStringFuncPtr(&testError->errorMessage, errMsg);
        }
	return; 
	

}

//*******************************************************************//
//						 DESTRUCTION DU PANNEAU						 //
//*******************************************************************//
//Cette fonction ne marche pas car elle est appelee dans un thread different
//du thread qui a lance runuserinterface
//void DLLEXPORT DestroyPanel(int a_nPositionNumber)
//{
//	DiscardPanel (PanelHandle[a_nPositionNumber]);
//	QuitUserInterface (0);
	
//}

//*******************************************************************//
//						 CONFIGURATION DU PANNEAU					 //
//*******************************************************************//
void DLLEXPORT ConfigPanel(int a_nPosition, int iNbreDeTests, char *aNomsDesTests[14], tTestData *testData, tTestError *testError)
{
    int error = 0;
	ErrMsg errMsg = {'\0'};
    ERRORINFO errorInfo;
	char temp[1024];
	
	i_gNbreDeTests =iNbreDeTests; 
	
	//Par défaut, tout est caché
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_KO, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_OK, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_ENCOURS, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST1, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_KO, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_OK, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_ENCOURS, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST2, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_KO, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_OK, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_ENCOURS, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST3, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_KO, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_OK, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_ENCOURS, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST4, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_KO, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_OK, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_ENCOURS, ATTR_VISIBLE, 0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST5, ATTR_VISIBLE, 0);
	
	if (iNbreDeTests >= 1)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST1, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_TEXTMSG_TEST1, aNomsDesTests[0]);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_KO, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_OK, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_ENCOURS, ATTR_VISIBLE, 1);
	}
	
	if (iNbreDeTests >= 2)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST2, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_TEXTMSG_TEST2, aNomsDesTests[1]);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_KO, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_OK, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_ENCOURS, ATTR_VISIBLE, 1);
	}
	
	if (iNbreDeTests >= 3)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST3, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_TEXTMSG_TEST3, aNomsDesTests[2]);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_KO, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_OK, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_ENCOURS, ATTR_VISIBLE, 1);
	}
			
	if (iNbreDeTests >= 4)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST4, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_TEXTMSG_TEST4, aNomsDesTests[3]);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_KO, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_OK, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_ENCOURS, ATTR_VISIBLE, 1);
	}
	if (iNbreDeTests == 5)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTMSG_TEST5, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_TEXTMSG_TEST5, aNomsDesTests[4]);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_KO, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_OK, ATTR_VISIBLE, 0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_ENCOURS, ATTR_VISIBLE, 1);
	}
Error:  
    if (error < 0)
        {
        testError->errorFlag = TRUE;
        testError->errorCode = error;
        testData->replaceStringFuncPtr(&testError->errorMessage, errMsg);
        }
	return;	

}

//*******************************************************************//
//						 INITIALISATION DU PANNEAU					 //
//*******************************************************************//
void DLLEXPORT InitPanel(int a_nPosition,tTestData *testData, tTestError *testError)
{
    int error = 0;
	ErrMsg errMsg = {'\0'};
    ERRORINFO errorInfo;

	
	if (i_gNbreDeTests >= 1)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_KO, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_KO,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_OK, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_OK,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_ENCOURS, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_ENCOURS,0);
	}	
	
	if (i_gNbreDeTests >= 2)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_KO, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_KO,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_OK, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_OK,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_ENCOURS, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_ENCOURS,0);
	}
	
	if (i_gNbreDeTests >= 3)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_KO, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_KO,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_OK, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_OK,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_ENCOURS, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_ENCOURS,0);
	}
		
	if (i_gNbreDeTests >= 4)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_KO, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_KO,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_OK, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_OK,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_ENCOURS, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_ENCOURS,0);
	}

	if (i_gNbreDeTests == 5)
	{
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_KO, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_KO,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_OK, ATTR_VISIBLE, 0);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_OK,0);
		SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_ENCOURS, ATTR_VISIBLE, 1);
		SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_ENCOURS,0);
	}
	
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_KO, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_KO,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_OK, ATTR_VISIBLE, 1);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_OK,0);
	
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_TEXTBOX_MESSAGE, ATTR_VISIBLE, 1);
	ResetTextBox (PanelHandle[a_nPosition], PANEL_TEXTBOX_MESSAGE, "");
	
	SetPanelAttribute (PanelHandle[a_nPosition], ATTR_BACKCOLOR, 0xE5E5E5);
	
	TS_PropertySetValBoolean (tab_TestData[a_nPosition]->seqContextCVI, NULL, "FileGlobals.bClickGo", 0, VFALSE); 
	
Error:  
    if (error < 0)
        {
        testError->errorFlag = TRUE;
        testError->errorCode = error;
        testData->replaceStringFuncPtr(&testError->errorMessage, errMsg);
        }
	return;	
	
}

//*******************************************************************//
//						 Affiche INFOS							     //
//*******************************************************************//
void DLLEXPORT AfficheTexte(int a_nPosition, char *sTexte)
{
	
	ResetTextBox (PanelHandle[a_nPosition], PANEL_TEXTBOX_MESSAGE, sTexte);
	ProcessSystemEvents();
}

//*******************************************************************//
//						 Get INFOS							         //
//*******************************************************************//
void DLLEXPORT RenvoiTexte(int a_nPosition, char *sTexte)
{
	GetCtrlVal (PanelHandle[a_nPosition], PANEL_TEXTBOX_MESSAGE, sTexte);
}


//*******************************************************************//
//						 Active bouton Arret						 //
//*******************************************************************//
void DLLEXPORT ActiveBoutonArret(int a_nPosition)
{

	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_COMMANDBUTTON_ARRET, ATTR_DIMMED, 0);
}

//*******************************************************************//
//						 Desactive bouton Arret						 //
//*******************************************************************//
void DLLEXPORT DesactiveBoutonArret(int a_nPosition)
{

	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_COMMANDBUTTON_ARRET, ATTR_DIMMED, 1);
}

//*******************************************************************//
//						 Active bouton Go							 //
//*******************************************************************//
void DLLEXPORT ActiveBoutonGo(int a_nPosition)
{

	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_COMMANDBUTTON_GO, ATTR_DIMMED, 0);
}

//*******************************************************************//
//						 Desactive bouton Go						 //
//*******************************************************************//
void DLLEXPORT DesactiveBoutonGo(int a_nPosition)
{

	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_COMMANDBUTTON_GO, ATTR_DIMMED, 1);
}

//*******************************************************************//
//						 RESULTAT TEST1					     //
//*******************************************************************//
void DLLEXPORT ResultTest1(int a_nPosition, int a_nResult)
{
	
	switch(a_nResult)
	{	
		case 0 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_KO, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_KO,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_OK, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_OK,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_ENCOURS,0);
			break;
		case 1 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_KO, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_KO,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_OK, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_OK,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_ENCOURS,0);
			break;
			
		default:
			break;
	}
}

//*******************************************************************//
//						 RESULTAT TEST2						     //
//*******************************************************************//
void DLLEXPORT ResultTest2(int a_nPosition, int a_nResult)
{
	
	switch(a_nResult)
	{	
		case 0 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_KO, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_KO,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_OK, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_OK,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_ENCOURS,0);
			break;
		case 1 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_KO, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_KO,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_OK, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_OK,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_ENCOURS,0);
			break;
			
		default:
			break;
	}		
}

//*******************************************************************//
//						 RESULTAT TEST3  						     //
//*******************************************************************//
void DLLEXPORT ResultTest3(int a_nPosition, int a_nResult)
{
	
	switch(a_nResult)
	{	
		case 0 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_KO, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_KO,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_OK, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_OK,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_ENCOURS,0);
			break;
		case 1 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_KO, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_KO,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_OK, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_OK,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_ENCOURS,0);
			break;
			
		default:
			break;
	}
}

//*******************************************************************//
//						 RESULTAT TEST4  						     //
//*******************************************************************//
void DLLEXPORT ResultTest4(int a_nPosition, int a_nResult)
{
	
	switch(a_nResult)
	{	
		case 0 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_KO, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_KO,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_OK, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_OK,0);			
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_ENCOURS,0);
			break;
		case 1 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_KO, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_KO,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_OK, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_OK,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_ENCOURS,0);
			break;
			
		default:
			break;
	}
}

//*******************************************************************//
//						 RESULTAT TEST5  						     //
//*******************************************************************//
void DLLEXPORT ResultTest5(int a_nPosition, int a_nResult)
{
	
	switch(a_nResult)
	{	
		case 0 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_KO, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_KO,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_OK, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_OK,0);			
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_ENCOURS,0);
			break;
		case 1 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_KO, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_KO,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_OK, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_OK,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_ENCOURS, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_ENCOURS,0);
			break;
			
		default:
			break;
	}
}

//*******************************************************************//
//						 TEST1 ENCOURS							     //
//*******************************************************************//
void DLLEXPORT Test1Encours(int a_nPosition)
{
	
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_KO, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_KO,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_OK, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_OK,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST1_ENCOURS, ATTR_VISIBLE, 1);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST1_ENCOURS,1);
}

//*******************************************************************//
//						 TEST2 ENCOURS							     //
//*******************************************************************//
void DLLEXPORT Test2Encours(int a_nPosition)
{
	
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_KO, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_KO,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_OK, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_OK,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST2_ENCOURS, ATTR_VISIBLE, 1);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST2_ENCOURS,1);
}

//*******************************************************************//
//						 TEST3 ENCOURS							     //
//*******************************************************************//
void DLLEXPORT Test3Encours(int a_nPosition)
{
	
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_KO, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_KO,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_OK, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_OK,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST3_ENCOURS, ATTR_VISIBLE, 1);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST3_ENCOURS,1);
}

//*******************************************************************//
//						 TEST4 ENCOURS							     //
//*******************************************************************//
void DLLEXPORT Test4Encours(int a_nPosition)
{
	
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_KO, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_KO,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_OK, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_OK,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST4_ENCOURS, ATTR_VISIBLE, 1);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST4_ENCOURS,1);
}

 //*******************************************************************//
//						 TEST5 ENCOURS							     //
//*******************************************************************//
void DLLEXPORT Test5Encours(int a_nPosition)
{
	
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_KO, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_KO,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_OK, ATTR_VISIBLE, 0);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_OK,0);
	SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_TEST5_ENCOURS, ATTR_VISIBLE, 1);
	SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_TEST5_ENCOURS,1);
}

//*******************************************************************//
//						 RESULTAT TEST						         //
//*******************************************************************//
void DLLEXPORT ResultatTest(int a_nPosition, int a_nResult)
{
	
	switch(a_nResult)
	{	
		case 0 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_KO, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_KO,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_OK, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_OK,0);		
			SetPanelAttribute (PanelHandle[a_nPosition], ATTR_BACKCOLOR, VAL_RED);
			
			break;
		case 1 :
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_KO, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_KO,0);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_OK, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_OK,1);
			SetPanelAttribute (PanelHandle[a_nPosition], ATTR_BACKCOLOR, VAL_GREEN);
			break;
			
		default:
			break;
	}
}

//*******************************************************************//
//			   RESULTAT TEST ATTENTE DEPANNAGE				         //
//*******************************************************************//
void DLLEXPORT ResultatTestAttenteDepannage(int a_nPosition)
{
	
	
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_KO, ATTR_VISIBLE, 1);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_KO,1);
			SetCtrlAttribute (PanelHandle[a_nPosition], PANEL_LED_RESULT_OK, ATTR_VISIBLE, 0);
			SetCtrlVal(PanelHandle[a_nPosition],PANEL_LED_RESULT_OK,0);		
			SetPanelAttribute (PanelHandle[a_nPosition], ATTR_BACKCOLOR, VAL_BLUE);
			
}

//*******************************************************************//
//						 CALLBACK ARRET DU TEST						 //
//*******************************************************************//
int CVICALLBACK Fermeture_Panneau (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event)
	{
		case EVENT_COMMIT:
			TS_PropertySetValBoolean (tab_TestData[NumeroPosition (panel)]->seqContextCVI, NULL, "FileGlobals.bClickStop", 0, VTRUE); 
			QuitUserInterface (0);
			break;
	}
	
	return 0;
}

//*******************************************************************//
//						 CALLBACK POURSUITE DU TEST					 //
//*******************************************************************//
int CVICALLBACK Continuer (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{

	switch (event)
	{
		case EVENT_COMMIT:
			
			TS_PropertySetValBoolean (tab_TestData[NumeroPosition (panel)]->seqContextCVI, NULL, "FileGlobals.bClickGo", 0, VTRUE); 
			break;
	}
	return 0;
}


int CVICALLBACK timer (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	short int quitter;
	switch (event)
	{
		case EVENT_TIMER_TICK:
		  
			TS_PropertyGetValBoolean (tab_TestData[NumeroPosition (GetActivePanel ())]->seqContextCVI, NULL, "FileGlobals.bQuitter", 0, &quitter); 
			if (quitter == 1)
				MessagePopup("debug", "quitter");
			break;
	}
	return 0;
}
