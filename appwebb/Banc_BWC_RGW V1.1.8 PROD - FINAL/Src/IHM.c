
// ==============================================================================
//   COPYRIGHT (C) SAGEM COMMUNICATIONS
//   ALL RIGHTS RESERVED.
//
//
// ==============================================================================
//   PROJET			: Banc HDD
//   MODULE			: Ihm
//   PROCESSEUR		: INTEL Pentium
//   ENVIRONNEMENT	: Windows XP Pro Service Pack 2 / Labwindows CVI 8.5
// ==============================================================================
//   DESCRIPTION	: Définition des fonctions de gestion de l'IHM.
//
// ==============================================================================
//   REMARQUES		:
// ==============================================================================
//   MODIFICATIONS	:
//
// Version Rev X
// Date / Author
//
// V 1.1.0
// 15-Décembre-2009			EAH
//		>>>	 Création issue du banc de personnalisation
// ==============================================================================

// ==============================================================================
// INCLUDE
// ==============================================================================
#include "Include.h"
#include <radioGroup.h>

// ==============================================================================
// DECLARATION DES VARIABLES LOCALES
// ==============================================================================

// variables pour charger les panels
int PnlProduitId;										// handle de panel choix produit
int PnlPere;											// handle de panel parent contenant les slots
int PnlChoixPalette;									// handle de panel choix lot + palette
int PnlChoixConfig;										// handle de panel choix Configuration Test
int Pnl2G;
int Pnl5G;
int Pnl6G;

static ViString  gs_sResourceName = "TCPIP0::169.254.44.189::INSTR";//"USB::0xAAD::*?";
static ViBoolean gs_hIDQuery = VI_TRUE;
static ViBoolean gs_hResetDevice = VI_TRUE;

// ==============================================================================
// DECLARATION DES FONCTIONS
// ==============================================================================

// ==============================================================================
// FONCTION : 	  IHM_GestCtrlPnl
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_GestCtrlPnl (char nItfe)
// ------------------------------------------------------------------------------
// ARGUMENTS :
// ------------------------------------------------------------------------------
// RETOUR :
// ------------------------------------------------------------------------------
// DESRIPTION :   Gestion de l'apparence de l'interface.
//				  Traitement en fonction du mode en cours.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_GestCtrlPnl (int nItfe)
{
	if(gNPAbort==FALSE)
	{
		switch (gSlot[nItfe].ihmSlot.nEtat)
		{
			// Ouverture du logiciel
		case ETAT_INIT_IHM :
		{
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "");
			ResetTextBox (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TRACE, "");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_Temps_Test, "");

			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);

			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_2G, ATTR_ON_COLOR, VAL_LT_GRAY);
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_5G, ATTR_ON_COLOR, VAL_LT_GRAY);
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_6G, ATTR_ON_COLOR, VAL_LT_GRAY);
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_VDSL, ATTR_ON_COLOR, VAL_LT_GRAY);
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_BUZZER, ATTR_ON_COLOR, VAL_LT_GRAY);

			ResetTextBox (PnlPere, PNL_PERE_TRACE_2G, "");
			ResetTextBox (PnlPere, PNL_PERE_TRACE_5G, "");
			ResetTextBox (PnlPere, PNL_PERE_TRACE_6G, "");
			ResetTextBox (PnlPere, PNL_PERE_TRACE_VDSL, "");
			
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_2G, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_6G, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_5G, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_VDSL, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_BUZZER, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, "");
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ATTR_TEXT_COLOR, VAL_BLACK);
			break;
		}
		// Presence GATEWAY
		case ETAT_DECODEUR_PRESENT:
		{
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "");
			//ResetTextBox (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TRACE, "");
			//FIL2LO_PrintEtape (nItfe, "Attente Demarrage Gateway ");
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ATTR_TEXT_COLOR, VAL_BLACK);
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, " =====> Attente Demarrage GateWay ");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "ATTENTE Demarrage GateWay");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);


			break;
		}
		//Fermeture caisoon
		case ETAT_ATTENTE_FERMETURE_CAISSON:
		{
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "");
			//ResetTextBox (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TRACE, "");
			//FIL2LO_PrintEtape (nItfe, "Attente Demarrage Gateway ");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ATTR_TEXT_COLOR, VAL_BLUE);
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, " =====> Attente Fermeture Caisson ");
			//*********here!!!i skip next LINE
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Attente Fermerture caisson");

			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, message_TXT_info);
			//	SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//	SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);


			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "ATTENTE RETRAIT GTW");


			break;
		}
		case ETAT_LECTURE_DFA_GATEWAY :
		{

			FIL2LO_PrintEtape (nItfe, "Lecture DFA");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Lecture DFA");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Lecture DFA");
			break;

		}
		case ETAT_LECTURE_VERSION_SOFT :
		{

			FIL2LO_PrintEtape (nItfe, "Lecture Version");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Lecture Version");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Lecture Version");
			break;
		}
		case ETAT_AUTORISATION_PASSAGE:
		{
			FIL2LO_PrintEtape (nItfe, "TEST AUTHORIZATION");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST AUTHORIZATION");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> TEST AUTHORIZATION");
			break;
		}
		case ETAT_LECTURE_SN :
		{

			FIL2LO_PrintEtape (nItfe, "SN reading");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "SN reading");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> SN reading");
			break;

		}
		case ETAT_VERIF_VERSION_FIRMWARE :
		{

			FIL2LO_PrintEtape (nItfe, "Check Firmware version");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Check Firmware version");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Check Firmware version");
			break;

		}
		case ETAT_Check_Driver_2Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "Check Driver wifi 2Ghz");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Check Driver wifi 2Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Check Driver wifi 2Ghz");
			break;

		}
		case ETAT_Check_Driver_5Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "Check Driver wifi 5Ghz");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Check Driver wifi 5Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Check Driver wifi 5Ghz");
			break;

		}
		case ETAT_Check_Driver_BT :
		{

			FIL2LO_PrintEtape (nItfe, "Check Driver BT");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Check Driver BT");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Check Driver BT");
			break;

		}
		case ETAT_Update_Driver_2Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "Update wifi 2Ghz");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Update wifi 2Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Update wifi 2Ghz");
			break;

		}
		case ETAT_Update_Driver_5Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "Update wifi 5Ghz");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Update wifi 5Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Update wifi 5Ghz");
			break;

		}
		case ETAT_Update_Driver_BT :
		{

			FIL2LO_PrintEtape (nItfe, "Update BT");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Update BT");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Update BT");
			break;

		}
		case ETAT_Update_IP_DUT :
		{

			FIL2LO_PrintEtape (nItfe, "Update Adress IP DUT");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Update Adress IP DUT");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Update Adress IP DUT");
			break;

		}
		case ETAT_TEST_WIFI_2Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "TEST wifi 2Ghz ");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST wifi 2Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TEST wifi 2Ghz");
			break;

		}
		case ETAT_TEST_WIFI_5Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "TEST wifi 5Ghz ");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST wifi 5Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TEST wifi 5Ghz");
			break;
		}
		case ETAT_TEST_WIFI_6Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "TEST wifi 6Ghz ");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST wifi 6Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TEST wifi 6Ghz");
			break;


		}
		
		case ETAT_TEST_BUZZER :
		{

			FIL2LO_PrintEtape (nItfe, "TEST BUZZER ");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST Buzzer");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TEST Buzzer");
			break;


		}
		case ETAT_TEST_WIFI_2Ghz5Ghz :
		{

			FIL2LO_PrintEtape (nItfe, "TEST wifi 2Ghz et 5Ghz");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST wifi 2Ghz et 5Ghz");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TEST wifi 2Ghz et 5Ghz");
			break;


		}
		case ETAT_TEST_BT :
		{

			FIL2LO_PrintEtape (nItfe, "TEST BT ");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST BT");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TEST BT");
			break;

		}
		case ETAT_Ping_DUT :
		{

			FIL2LO_PrintEtape (nItfe, "Wait Ping DUT");
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Wait Ping DUT");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Wait Ping DUT");
			break;

		}
		case ETAT_LECTURE_VERSION :
		{

			FIL2LO_PrintEtape (nItfe, "TT Version");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TT Version");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TT Version");
			break;

		}
		case ETAT_RECUP :
		{
			FIL2LO_PrintEtape (nItfe, "Recuperation");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Recuperation");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Recuperation");
			break;
		}
		case ETAT_INIT :
		{
			FIL2LO_PrintEtape (nItfe, "Initialization");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "INITIALIZATION");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Initialization");
			break;
		}
		case ETAT_FINALISATION :
		{
			FIL2LO_PrintEtape (nItfe, "Finalization");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Finalization");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Finalization");
			break;
		}
		case ETAT_INIT_WIFI_5G :
		{
			FIL2LO_PrintEtape (nItfe, "Wifi 5G initialization");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Wifi 5G initialization");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Wifi 5G initialization");
			break;
		}
		case ETAT_CONFIG_WIFI_2G :
		{

			FIL2LO_PrintEtape (nItfe, "2.4 GHz WiFi configuration");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "2.4 GHz WiFi configuration");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> 2.4 GHz WiFi configuration");
			break;
		}
		case ETAT_CONFIG_IR :
		{

			FIL2LO_PrintEtape (nItfe, "Wifi IR configuration");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Wifi IR configuration");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> Wifi IR configuration");
			break;
		}
		case ETAT_CONFIG_WIFI_5G :
		{

			FIL2LO_PrintEtape (nItfe, "5GHz WiFi configuration");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "5GHz WiFi configuration");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "=====> 5GHz WiFi configuration");
			break;
		}
		case ETAT_CONFIG_BT :
		{

			FIL2LO_PrintEtape (nItfe, " BT Configuration");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "BT Configuration");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "=====> BT Configuration");
			break;
		}
		case ETAT_TEST_Bouton :
		{

			FIL2LO_PrintEtape (nItfe, "TEST Button");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST Button");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> TEST Button");
			break;
		}
		case ETAT_TEST_IR :
		{

			FIL2LO_PrintEtape (nItfe, "TEST IR");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST IR");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> TEST IR");
			break;
		}
		case ETAT_TEST_LED :
		{

			FIL2LO_PrintEtape (nItfe, "TEST LED");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST LED");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> TEST LED");
			break;
		}
		case ETAT_MESURE_2G :
		{

			FIL2LO_PrintEtape (nItfe, "2G WiFi measurements");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "2G WiFi measurements");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> 2G WiFi measurements");
			break;
		}
		case ETAT_MESURE_5G :
		{

			FIL2LO_PrintEtape (nItfe, "5G WiFi measurements");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "5G WiFi measurements");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> 5G WiFi measurements");
			break;
		}
		case ETAT_MESURE_BT :
		{

			FIL2LO_PrintEtape (nItfe, "BT measurements");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "BT measurements");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====> BT measurements");
			break;
		}
		case ETAT_PERTE_PING:
		{

			FIL2LO_PrintEtape (nItfe, "Waiting for GateWay removal");

			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "ATTENTE RETRAIT GTW");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Waiting for GateWay removal");
			break;
		}
		case ETAT_OPEN_CAISSON:
		{

			FIL2LO_PrintEtape (nItfe, "opening caisson");

			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "ATTENTE RETRAIT GTW");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> opening caisson");
			break;
		}
		case ETAT_TRACA_BDD :
		{
			FIL2LO_PrintEtape (nItfe, "TRACA BDD");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "Traca en cours");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TRACA BDD");
			// SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_GREEN);

			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			break;
		}
		case ETAT_KO :
		{
			FIL2LO_PrintEtape (nItfe, "TEST KO");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "!!! Passage Ko !!!");
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_RED);
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ATTR_TEXT_COLOR, VAL_RED);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_TEXT_POINT_SIZE, 10);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_LABEL_TEXT, "TEST KO"); 
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, "TEST KO");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			break;
		}
		case ETAT_OK :
		{
			FIL2LO_PrintEtape (nItfe, "TEST WIFI CONDUIT OK ");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "*** Passage OK ***");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST WIFI CONDUIT OK");
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_GREEN);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_LABEL_TEXT, "TEST OK");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, "TEST OK");
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ATTR_TEXT_COLOR, VAL_GREEN);
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_DEPANNAGE, ATTR_VISIBLE, 0);
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_RETEST, ATTR_VISIBLE, 0);
			break;
		}
		case ETAT_STOP :
		{
			FIL2LO_PrintEtape (nItfe, "Operator stop");
			//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "*** Arret operateur ***");
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Arrêt opérateur");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_OFF_COLOR, VAL_LT_GRAY);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, FALSE);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_SLIDE, 0);
			break;
		}
		case ETAT_SWITCH :
		{
			FIL2LO_PrintEtape (nItfe, "Switch Initialization");
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);
			//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, TRUE);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Switch Initialization");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "=====>Switch Initialization");
			break;
		}
		case ETAT_CHECK_PING_SERVER_SFTP:
		{
			FIL2LO_PrintEtape (nItfe, "CHECK PING SERVEUR SFTP");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "CHECK PING SERVEUR SFTP");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> CHECK PING SERVEUR SFTP");
			break;
		}
		case ETAT_ACTIVATION_DHCP:
		{
			FIL2LO_PrintEtape (nItfe, "ACTIVATION DHCP");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "ACTIVATION DHCP");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> ACTIVATION DHCP");
			break;
		}
		case ETAT_DESACTIVATION_DHCP:
		{
			FIL2LO_PrintEtape (nItfe, "DESACTIVATION DHCP");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "DESACTIVATION DHCP");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> DESACTIVATION DHCP");
			break;
		}
		case ETAT_REMONTE_SFTP:
		{
			FIL2LO_PrintEtape (nItfe, "REMONTE SFTP");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "REMONTE SFTP");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> REMONTE SFTP");
			break;
		}
		case ETAT_DOWNLOAD_SFTP:
		{
			FIL2LO_PrintEtape (nItfe, "DOWNLOAD SFTP");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "DOWNLOAD SFTP");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> DOWNLOAD SFTP");
			break;
		}
		case ETAT_LECTURE_DFA_FILLE :
		{

			FIL2LO_PrintEtape (nItfe, "Lecture DFA FILLE");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Lecture DFA FILLE");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Lecture DFA FILLE");
			break;

		}
		case ETAT_ECRITURE_DFA :
		{

			FIL2LO_PrintEtape (nItfe, "ECRITURE DFA FILLE");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "ECRITURE DFA FILLE");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> ECRITURE DFA FILLE");
			break;

		}
		case ETAT_CHECK_DFA_FILLE :
		{

			FIL2LO_PrintEtape (nItfe, "Check DFA FILLE");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Check DFA FILLE");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> Check DFA FILLE");
			break;

		}
		case ETAT_TEST_PARALLEL :
		{

			FIL2LO_PrintEtape (nItfe, "TEST PARALLEL");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "TEST PARALLEL");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999,"====> TEST PARALLEL");
			break;
		}
		case ETAT_SLOT_INACTIF :
		case ETAT_FERMETURE :
		case ETAT_VERIFICATION_SFC:
		{
			FIL2LO_PrintEtape (nItfe, "Vérification SFC");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Vérification SFC");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Vérification SFC");
			break;
		}
		case ETAT_CLEANUP_SOFT:
		{
			FIL2LO_PrintEtape (nItfe, "CLEANUP SOFT DE TEST");
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Cleaning up Soft du Test");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Cleaning up Soft du Test");
			break;
		}
		case ETAT_SETUP_SOFT:
		{
			FIL2LO_PrintEtape (nItfe, "SETUP SOFT DE TEST");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "SETUP Soft du Test");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> SETUP Soft du Test");
			break;
		}
		case ETAT_TEST_ZIGBEE:
		{
			FIL2LO_PrintEtape (nItfe, "TEST ZIGBEE");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Start Test Zigbee");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Start Test Zigbee");
			break;
		}
		case ETAT_TEST_SENSOR:
		{
			FIL2LO_PrintEtape (nItfe, "TEST SENSOR");
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Start Test SENSOR");
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> Start Test SENSOR");
			break;
		}
		default:
			break;
	}
	}
	
	//Sleep (1);
	return 0;
}

// ==============================================================================
// FONCTION : 	  Cb_Liberation
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int CVICALLBACK Cb_Liberation (int panel, int control,
//												 int event, void *callbackData,
//												 int eventData1, int eventData2)
// ------------------------------------------------------------------------------
// ARGUMENTS :
// ------------------------------------------------------------------------------
// RETOUR :
// ------------------------------------------------------------------------------
// DESRIPTION :   Fonction de lilbération des décodeurs.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DESCRIPTION :
//  DATE :
//  AUTEUR :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int CVICALLBACK Cb_Liberation (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	int nItfe = -1;

	switch (event)
	{
		case EVENT_COMMIT:
		{
			nItfe = IHM_GetSlotIndexFromPanel (panel);
			if (nItfe >= 0)
				// DeverrouillageBandeau (nItfe);
				break;
		}
	}
	return 0;
}

// ==============================================================================
// FONCTION : 	  CB_ActiveLog
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int CVICALLBACK CB_ActiveLog ( int panel, int control,
//												 int event, void *callbackData,
//												 int eventData1, int eventData2)
// ------------------------------------------------------------------------------
// ARGUMENTS :
// ------------------------------------------------------------------------------
// RETOUR :
// ------------------------------------------------------------------------------
// DESRIPTION :   Gestion du Flag pour l'écriture dans le fichier de LOG.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int CVICALLBACK CB_ActiveLog (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	/*int nVal;
	int nItfe; */

	switch (event)
	{
		case EVENT_COMMIT:
			/*GetCtrlVal (panel, PNL_PERE_ACTIVE_LOG, &nVal);
			for (nItfe = 0; nItfe < NBRE_INTERFACE; nItfe++)
				gSlot[nItfe].ihmSlot.nActiveLog = nVal; */
			break;
	}
	return 0;
}

// ==============================================================================
// FONCTION : 	  CB_Panel
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int CVICALLBACK CB_Panel ( int panel, int control,
//											 int event, void *callbackData,
//											 int eventData1, int eventData2)
// ------------------------------------------------------------------------------
// ARGUMENTS :
// ------------------------------------------------------------------------------
// RETOUR :
// ------------------------------------------------------------------------------
// DESRIPTION :   Fonction qui permet de quitter le programme si on ferme
//				  le panel principal.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int CVICALLBACK CB_PanelPere (int panel, int event, void *callbackData, int eventData1, int eventData2)
{
	int nItfe;

	switch (event)
	{
		case EVENT_GOT_FOCUS:
			break;
		case EVENT_LOST_FOCUS:
			break;
		case EVENT_CLOSE:
			gNPAbort = TRUE;
			for (nItfe = 0; nItfe < NBRE_INTERFACE; nItfe++)
				gSlot[nItfe].ihmSlot.nEtat = ETAT_FERMETURE;
			QuitUserInterface (0);
			break;
	}
	return 0;
}

// ==============================================================================
// FONCTION : 	  CB_IntitPalette
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int CVICALLBACK CB_IntitPalette ( int panel, int control,
//											 	   int event, void *callbackData,
//											 	   int eventData1, int eventData2)
// ------------------------------------------------------------------------------
// ARGUMENTS :
// ------------------------------------------------------------------------------
// RETOUR :
// ------------------------------------------------------------------------------
// DESRIPTION :   Fonction de sélection d'un produit,
//				  Initialisation des variables,
//				  Prise de palette.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int CVICALLBACK CB_IntitPalette (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{
	int 		 		idxSel, idxStruct;
	int			 		idxSlot;
	int 		 		index;
	int 		 		iNbProduit;
	int 				PosTag=0;
	char 				Produit_NomProduit[TAILLE_MOY];
	char 	 	 		msgErr[TAILLE_MAX] = {'\0'};
	char		 		chVal[TAILLE_MOY] = {'\0'};
	char 	   	 		strMessageErreur[TAILLE_MOY] = {"\0"};
	char		 		chMess[TAILLE_MAX] = {'\0'};
	char 		 		chFiltre[TAILLE_MOY] = {'\0'};
	int 		 		iCompteur=0;
	int					FileCount=0,FileCountPASSED=0,FileCountFAILED=0;
	int 				iIndex=0;
	char                CheminLogFAILED[1024]="";
	char                CheminLogPASSED[1024]="";
	double 				fpY=0.0;
	
	char 				**ConfigTest = (char**) malloc( sizeof(char*) * 2);
	char				ConfigTestTemp1[100]="", ConfigTestTemp2[100]="";						 
	char 				chTemp[500]={'\0'};
	
	double 				startAngleGood = 0.0, endAngleGood = 0.0;
	double 				startAngleBad = 0.0, endAngleBad = 0.0;
	double 				percentageGood = 0.0;
	double 				percentageBad = 0.0;
	Rect 				rect = {0, 0, 35, 35};
	
	/*
	// ===========================
	// = Affichage panel produit =
	// ===========================
	if (  (event == EVENT_LEFT_CLICK)  && (control == PNL_INTIT_INTIT) )
	{
		// Lecture du Filtre
		// -----------------
		GetCtrlVal( PnlProduitId, PNL_INTIT_FILTRE_PRODUIT, chFiltre );
		if (strlen(chFiltre))
		{
			// Chargement nom produit dans panel produit
			// -----------------------------------------
			GetNumListItems(PnlProduitId, PNL_INTIT_INTIT, &iNbProduit);
			for (int ii = 1; ii < (iNbProduit + 1); ii++)
			{
				// Supression de la liste des produits qui ne correcpondent pas au filtre
				// ----------------------------------------------------------------------
				GetLabelFromIndex(PnlProduitId, PNL_INTIT_INTIT, (iNbProduit-ii), Produit_NomProduit);
				index = FindPattern (Produit_NomProduit, 0, strlen(Produit_NomProduit), chFiltre, 0, 0);
				if ( index < 0)
					DeleteListItem(PnlProduitId, PNL_INTIT_INTIT, (iNbProduit-ii), 1);
			}
		}
	}
	// Récupération du produit selectionné
	// -----------------------------------
	if (    ( (eventData1 == VAL_ENTER_VKEY) && (control == PNL_INTIT_INTIT)    )   ||
			( (event == EVENT_LEFT_CLICK)    && (control == PNL_INTIT_VALIDER)  )       )
	{

		GetCtrlIndex (PnlProduitId, PNL_INTIT_INTIT, &idxSel);
		GetLabelFromIndex (PnlProduitId, PNL_INTIT_INTIT, idxSel, Produit_NomProduit);
		GetValueFromIndex (PnlProduitId, PNL_INTIT_INTIT, idxSel, &idxStruct);


		// Fermer le panel de sélection
		// ----------------------------
		DiscardPanel (PnlProduitId);

		// =========================================
		// = Initialisation des variables globales =
		// =========================================
		gNPAbort = FALSE;

		// ======================================================
		// = Création du panel pere pouvant recevoir les slots  =
		// ======================================================
		PnlPere = LoadPanel (0, gChUirFile, PNL_PERE);
		FCT_AfficheVersionAppli (NOM_SOFT, PnlPere);

		//forcage du log à 1
		SetCtrlVal (PnlProduitId, PNL_PERE_ACTIVE_LOG, TRUE);
		//désactivation de la check box "activation LOG file"
		SetCtrlAttribute (PnlProduitId, PNL_PERE_ACTIVE_LOG, ATTR_DIMMED, TRUE);
*/
	
		// ===========
    // = Filtre  =
    // ===========
    if (  (event == EVENT_LEFT_CLICK)  && (control == PNL_INTIT_INTIT) )
    {
        // RAZ de la liste
        // ---------------
        
        ClearListCtrl (PnlProduitId, PNL_INTIT_INTIT);
        for (int ii = 0; ii < gPosteProduits.nbProduit; ii++)
        {
            // Supression de la chaine Décodeur assemblé si en début de libellé sfin
            // ---------------------------------------------------------------------
            iIndex = FindPattern (gPosteProduits.produits[ii].sfin.chDesignation, 0, strlen(gPosteProduits.produits[ii].sfin.chDesignation), "Décodeur assemblé", 0, 0);
            if ( iIndex == 0)
                CopyString (gPosteProduits.produits[ii].sfin.chDesignation, 0, gPosteProduits.produits[ii].sfin.chDesignation, (iIndex + strlen("Décodeur assemblé") + 1), -1);
			
            if ( strlen(gPosteProduits.produits[ii].sfin.chIndice) )
                sprintf (chTemp, "%s-%s %s", gPosteProduits.produits[ii].sfin.chVersion, gPosteProduits.produits[ii].sfin.chIndice, gPosteProduits.produits[ii].sfin.chDesignation);
            else
                sprintf (chTemp, "%s-??? %s", gPosteProduits.produits[ii].sfin.chVersion, gPosteProduits.produits[ii].sfin.chDesignation);
            InsertListItem (PnlProduitId, PNL_INTIT_INTIT, -1, chTemp, ii);
        }
		// Lecture du Filtre
        // -----------------
        SetCtrlAttribute (PnlProduitId, PNL_INTIT_FILTRE, ATTR_VISIBLE, 1);
        GetCtrlVal( PnlProduitId, PNL_INTIT_FILTRE, chFiltre );
        ProcessDrawEvents();
        ProcessSystemEvents();

        if (strlen(chFiltre))
        {
            // Chargement nom produit dans panel produit
            // -----------------------------------------
            GetNumListItems(PnlProduitId, PNL_INTIT_INTIT, &iNbProduit);
            for (ii = 1; ii < (iNbProduit + 1); ii++)
            {
                // Supression de la liste des produits qui ne correcpondent pas au filtre
                // ----------------------------------------------------------------------
                GetLabelFromIndex(PnlProduitId, PNL_INTIT_INTIT, (iNbProduit-ii), Produit_NomProduit);
                iIndex = FindPattern (Produit_NomProduit, 0, strlen(Produit_NomProduit), chFiltre, 0, 0);
                if ( iIndex < 0)
                    DeleteListItem(PnlProduitId, PNL_INTIT_INTIT, (iNbProduit-ii), 1);
            }
        }
	}
	
	// ===========================
	// = Affichage panel produit =
	// ===========================
	if ( ((eventData1 == VAL_ENTER_VKEY) && (control == PNL_INTIT_INTIT)) || ((event == EVENT_LEFT_CLICK) && (control == PNL_INTIT_VALIDER)))
	{
		// Récupération du produit selectionné
		// -----------------------------------
		GetCtrlIndex (PnlProduitId, PNL_INTIT_INTIT, &idxSel);
		GetLabelFromIndex (PnlProduitId, PNL_INTIT_INTIT, idxSel, Produit_NomProduit);
		GetValueFromIndex (PnlProduitId, PNL_INTIT_INTIT, idxSel, &idxStruct);

		// Fermer le panel de sélection
		// ----------------------------
		DiscardPanel (PnlProduitId);
		
		// =========================================
		// = Initialisation des variables globales =
		// =========================================
		gNPAbort = FALSE;

		// ======================================================
		// = Création du panel pere pouvant recevoir les slots  =
		// ======================================================
		PnlPere = LoadPanel (0, gChUirFile, PNL_PERE);
		FCT_AfficheVersionAppli (NOM_SOFT, PnlPere);
	
		//forcage du log à 1
		SetCtrlVal (PnlProduitId, PNL_PERE_ACTIVE_LOG, TRUE);
		
		//désactivation de la check box "activation LOG file"
		// ---------------------------------------------------
		SetCtrlAttribute (PnlProduitId, PNL_PERE_ACTIVE_LOG, ATTR_DIMMED, TRUE);
		// ======================================================
		// = Lancement des threads pour chaque port acquisition =
		// ======================================================

		for (idxSlot = 0; idxSlot < NBRE_INTERFACE; idxSlot++)
		{
			// On vérifie si le SLOT est activé
			// --------------------------------
			if ( gSlot[idxSlot].ihmSlot.nActif )
			{
				// Initialisation des variables de traça
				// -------------------------------------
				FCT_TracaInit (&gSlot[idxSlot].variablesTraca);

				// MAJ des variables du SLOT
				// -------------------------
				gSlot[idxSlot].variablesTraca.idxProduit = idxStruct;	// Enregistrement de l'index du produit
				gSlot[idxSlot].id = idxSlot;							// MAJ index du SLOT
				gSlot[idxSlot].ihmSlot.nEtat = ETAT_SLOT_ACTIF;
				gSlot[idxSlot].ihmSlot.nActiveLog = gActiveLog;


				strcpy(gChNomProduit,"");
				// Extraction des variables de configuration de la BDD
				// ---------------------------------------------------
				if ( VAR_Get (	gVariablesConf,
								gNbVariablesConf,
								&gSlot[idxSlot].variablesConf,
								gTcomBase.instSCProduction,
								"1",
								gPosteProduits.produits[gSlot[idxSlot].variablesTraca.idxProduit].sfin.chVersion,
								gPosteProduits.produits[gSlot[idxSlot].variablesTraca.idxProduit].sfin.chIndice,
								gPosteInfos.chNom,
								msgErr) != 0 )
				{
					MessagePopup ("Erreur", "Erreur extraction variables de configuration produit.");
					gNPAbort = TRUE;
					QuitUserInterface (0);
					return -1;
				}

				/*********************************************************************/
				// Modification pour récupération des variables rattachées à un poste
				/*********************************************************************/
				// Extraction des variables de configuration de la BDD
				// ---------------------------------------------------
				strcpy(gChNomProduit,VAR_GET_STRING(&gSlot[idxSlot].variablesConf,VAR_CONF_GTW_BWC_Nom_Produit,0));
				if ( VAR_Get (	gVariablesConfPoste,
								gNbVariablesConfPoste,
								&gSlot[idxSlot].variablesConfPoste,
								gTcomBase.instSCProduction,
								NULL,
								gPosteProduits.produits[gSlot[idxSlot].variablesTraca.idxProduit].sfin.chVersion,
								gPosteProduits.produits[gSlot[idxSlot].variablesTraca.idxProduit].sfin.chIndice,
								gPosteInfos.chNom,
								msgErr) != 0 )
				{
					MessagePopup ("Erreur", "Erreur extraction variables de configuration Poste.");
					gNPAbort = TRUE;
					QuitUserInterface (0);
					return -1;
				}

				/*********************************************************************/
				// Fin modif
				/*********************************************************************/



				// ===================================================================================
				// = Maj du chemin des fichiers LOG et création du répertoire s'il n'existe pas déjà =
				// = ------------------------------------------------------------------------------- =
				// = Format du répertoire LOG :														 =
				// = 	[RACINE]\[Code Produit] - [Référence]\MM-JJ-AAAA 							 =
				// =																				 =
				// = Exemple :																		 =
				// = 	.\Log\253195340 - DS86 HD MT\10-25-2009										 =
				// = ------------------------------------------------------------------------------- =
				// ===================================================================================
				if ( !FileExists (gSlot[idxSlot].chCheminLog, NULL) )
				{
					MakeDir (gSlot[idxSlot].chCheminLog);
				}
				sprintf ( gSlot[idxSlot].chCheminLog, "%s%s\\", gSlot[idxSlot].chCheminLog, Produit_NomProduit);
				//sprintf ( gSlot[idxSlot].chCheminLog, "%s%s - %s\\", gSlot[idxSlot].chCheminLog, gPosteProduits.produits[idxStruct].sfin.chVersion, gPosteProduits.produits[idxStruct].sfin.chDesignation);
				if ( !FileExists (gSlot[idxSlot].chCheminLog, NULL) )
				{
					MakeDir (gSlot[idxSlot].chCheminLog);
				}
				// Récup de la date de la BDD
				// ---------------------------
				if(SCPROD_RecuperationDateHeure ( &gTcomBase, &gDateHeure, strMessageErreur))
					return -1;
				sprintf(gSlot[idxSlot].chMoisJourAnnee, "%02d-%02d-%04d", gDateHeure.month, gDateHeure.daymonth, gDateHeure.year);
				sprintf ( gSlot[idxSlot].chCheminLog, "%s%s\\", gSlot[idxSlot].chCheminLog, gSlot[idxSlot].chMoisJourAnnee);
				if ( !FileExists (gSlot[idxSlot].chCheminLog, NULL) )
					MakeDir (gSlot[idxSlot].chCheminLog);
				//sprintf ( gSlot[idxSlot].chCheminLog, "%s%s\\", gSlot[idxSlot].chCheminLog, DateStr());
				//if ( !FileExists (gSlot[idxSlot].chCheminLog, NULL) )
				//	MakeDir (gSlot[idxSlot].chCheminLog);

				/*
				sprintf (CheminLogFAILED, "%s\%s", gSlot[idxSlot].chCheminLog,"FAIL");
				sprintf (CheminLogPASSED, "%s\%s", gSlot[idxSlot].chCheminLog,"PASS");
				FileCountFAILED = FIL2LO_countFiles(CheminLogFAILED);
				SetCtrlVal(PnlPere,PNL_PERE_NB_FAILED,FileCountFAILED);
				FileCountPASSED = FIL2LO_countFiles(CheminLogPASSED);
				SetCtrlVal(PnlPere,PNL_PERE_NB_PASSED,FileCountPASSED);
				FileCount = FileCountPASSED+FileCountFAILED;
				SetCtrlVal(PnlPere,PNL_PERE_NB_TOTAL,FileCount);
				
				if (FileCount>0)
				{
					endAngleGood = FileCountPASSED*3600/FileCount;
					startAngleBad = endAngleGood;
					endAngleBad = 3600-endAngleGood;
				}
				else
				{
					endAngleGood = 0;
					startAngleBad = endAngleGood;
					endAngleBad = 3600-endAngleGood;
				}
				
				
				SetCtrlAttribute(PnlPere, PNL_PERE_CANVAS, ATTR_PEN_COLOR, VAL_GREEN);
				SetCtrlAttribute(PnlPere, PNL_PERE_CANVAS, ATTR_PEN_FILL_COLOR, VAL_GREEN);
				CanvasDrawOval(PnlPere,PNL_PERE_CANVAS,rect,VAL_DRAW_FRAME_AND_INTERIOR);
				SetCtrlAttribute(PnlPere, PNL_PERE_CANVAS, ATTR_PEN_COLOR, VAL_GREEN);
				SetCtrlAttribute(PnlPere, PNL_PERE_CANVAS, ATTR_PEN_FILL_COLOR, VAL_GREEN);
				CanvasDrawArc(PnlPere, PNL_PERE_CANVAS, rect, 0, (int)endAngleGood, VAL_DRAW_FRAME_AND_INTERIOR);
				SetCtrlAttribute(PnlPere, PNL_PERE_CANVAS, ATTR_PEN_COLOR, VAL_RED);
				SetCtrlAttribute(PnlPere, PNL_PERE_CANVAS, ATTR_PEN_FILL_COLOR, VAL_RED);
				CanvasDrawArc(PnlPere, PNL_PERE_CANVAS, rect, (int)startAngleBad, (int)endAngleBad, VAL_DRAW_FRAME_AND_INTERIOR);
					
				*/

				// Déverrouillage de la tête
				// -------------------------
				//FCT_DeverrouillageBandeau (idxSlot);



				// Création de l'IHM du SLOT
				// -------------------------
				if ( IHM_SlotCreate ( &gSlot[idxSlot], msgErr ) != 0 )
				{
					MessagePopup ("Erreur",GET_MESSAGE(IHM_MSG_POPUP_7));
					gNPAbort = TRUE;
					QuitUserInterface (0);
					return -1;
				}



				//Initialisation Instrument Powermetter  ==> provisoire a regrouper les init dans une fonction séparé apres qualif instrument
				//============================================================================================================================


				/*	if (strcmp(gSlot[idxSlot].BNFTnteg.gPwrmetterType,"USB") ==0)
					{
						if (rsnrpz_init(gSlot[idxSlot].BNFTnteg.gInstrumentID,gs_hIDQuery, gs_hResetDevice, &gSlot[idxSlot].g_Session) !=0)

						{

							sprintf(chMess,GET_MESSAGE(TFC_MSG_ERREUR_BRANCHEMENT_POWERMETER),chVal);
							MessagePopup (GET_MESSAGE(GENERIQUE_TTR_POPUP_ERR), chMess);
							gNPAbort = TRUE;
							QuitUserInterface (0);
							return 0;
						}

					}
					else
					{

							sprintf(chMess,GET_MESSAGE(TFC_MSG_ERREUR_TYPE_POWERMETER),chVal);
							MessagePopup (GET_MESSAGE(GENERIQUE_TTR_POPUP_ERR), chMess);
							gNPAbort = TRUE;
							QuitUserInterface (0);
							return 0;
					}	  */

				EnableBreakOnLibraryErrors ();

				// ----------------------------------------------------------------------------------------------------------------------------------------------------------------
				// Connexion Switch SP8T
				// ----------------------------------------------------------------------------------------------------------------------------------------------------------------

				/*	if ((VAR_GET_UINT8(&gSlot[idxSlot].variablesConf,VAR_CONF_DEC_BNFT_FLAG_SWITCH,0)))
					{
						if (Connect_Switch_SP8T (idxSlot, chMess)==-1)

						{
							MessagePopup ("Error Switch SP8T", chMess);
							DiscardPanel (PnlProduitId);
							gNPAbort = TRUE;
							QuitUserInterface (0);
							return 0;
						}
					}*/

				// ----------------------------------------------------------------------------------------------------------------------------------------------------------------
				// Controle version de l'appli
				// ----------------------------------------------------------------------------------------------------------------------------------------------------------------

				if (VAR_DEFINED(&gSlot[idxSlot].variablesConf,VAR_CONF_GTW_BWC_Version) == TRUE)
				{
					if (FCT_ControleVersion ()==-1)
					{
						sprintf (chMess, "App version:% s does not match.Eexpected version:% s",VERSION_SOFT,sVersionSoft);
						MessagePopup ("Erreur Version", chMess);

						gNPAbort = TRUE;
						QuitUserInterface (0);
						return 0;
					}
				}
				else
				{
					strncpy(chMess,"conf_DEC_BWC_Version does not exist in TRACACOM",TAILLE_MAX_CHAINE-1);
					MessagePopup ("Error Version", chMess);

					gNPAbort = TRUE;
					QuitUserInterface (0);
					return 0;
				}
				// -----------------------------------------------------------------------------
					// Copie du Fichier ini mesures en local
					// -----------------------------------------------------------------------------
					if (FCT_CopyInitToLocal()<0) 
				 	{	
						MessagePopup ("Erreur INI mesures", " Erreur Copie fichier en Local ! ");						
						return -1;	
					}   
					// -----------------------------------------------------------------------------
					// check MD5 Fichier ini mesures
					// -----------------------------------------------------------------------------
					if (FCT_ControleMD5Script(msgErr)<0) 
				 	{	
						MessagePopup ("Erreur INI mesures", " Erreur check MD5 fichier ! ");						
						return -1;	
					}  

					


				// ============================
				// = Ouverture des Ports COM  =
				// ============================


				if ( FCT_OuverturePortsCOM ( idxSlot ) != 0)//&&(VAR_GET_UINT8(&gSlot[idxSlot].variablesConf,VAR_CONF_DEC_BWC_FLAG_eth,0) )
				{
					MessagePopup (GET_MESSAGE(GENERIQUE_TTR_POPUP_ERR), GET_MESSAGE(IHM_MSG_POPUP_7));
					gNPAbort = TRUE;
					QuitUserInterface (0);
					gNPAbort = TRUE;
					QuitUserInterface (0);
					return 0;
				}


				// Création du thread SLOT
				// -----------------------
				gSlot[idxSlot].hdleThread = CreateThread (	NULL,
											0,
											(LPTHREAD_START_ROUTINE) ThreadSlot,
											(LPVOID)(&gSlot[idxSlot]),
											0,
											&gSlot[idxSlot].idThread	);

				// Vérification de la création du thread, on sort si le thread n'est pas créé
				// --------------------------------------------------------------------------
				if (gSlot[idxSlot].hdleThread == NULL)
				{
					MessagePopup ("Error", "Thread Slot Launch Error");
					gNPAbort = TRUE;
					QuitUserInterface (0);
					return -1;
				}

				// il est possible de vérifier si le client TCP est bien lancé *
			}
			else
			{
				// MAJ des variables du SLOT
				// -------------------------
				gSlot[idxSlot].variablesTraca.idxProduit = idxStruct;	// Enregistrement de l'index du produit
				gSlot[idxSlot].id = idxSlot;							// MAJ index du SLOT
				gSlot[idxSlot].ihmSlot.nEtat = ETAT_SLOT_INACTIF;
				gSlot[idxSlot].ihmSlot.nActiveLog = gActiveLog;


				// Création de l'IHM du SLOT
				// -------------------------
				if ( IHM_SlotCreate ( &gSlot[idxSlot], msgErr ) != 0 )
				{
					MessagePopup ("Erreur", "Erreur création IHM Slot");
					gNPAbort = TRUE;
					QuitUserInterface (0);
					return -1;
				}

				// Désactivation de l'IHM SLOT
				// ---------------------------
				SetPanelAttribute (gSlot[idxSlot].ihmSlot.panelMain, ATTR_DIMMED , 1);
			}
		}


		// Maj nom produit testé
		// ---------------------
		sprintf (chVal, "%s - %s", gPosteProduits.produits[idxStruct].cie.chVersion, gPosteProduits.produits[idxStruct].sfin.chDesignation);
		SetCtrlVal (PnlPere, PNL_PERE_ACTIVE_LOG, gActiveLog);
		SetCtrlVal (PnlPere, PNL_PERE_DEFINITION, Produit_NomProduit);

/*
		if (FCT_ControleMD5Script (msgErr)==-1)
				{
					DeleteFile ("MD5res.txt");
					MessagePopup ("Vérification MD5SUM", chMess);

					gNPAbort = TRUE;
					QuitUserInterface (0);
					return 0;
				}*/
				
	/*	if (!VAR_GET_UINT8(&gSlot[0].variablesConf,VAR_CONF_GTW_BWC_FLAG_CONFIGURATION_TEST,0)&&(idxSlot==0))
		{
			PnlChoixConfig = LoadPanel (0, gChUirFile, PANEL_CONF);
			DisplayPanel (PnlChoixConfig);
		}
		else
		{  */
	
	
	if (VAR_GET_UINT8(&gSlot[0].variablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_VDSL,0))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_VDSL, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_VDSL, ATTR_VISIBLE, 1);
	}
	if (strstr(gConfigTest,"2G")&&(strlen(gConfigTest)==2))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_2G, ATTR_VISIBLE, 1);
		gTest2G=1;
	}
	else if (strstr(gConfigTest,"5G")&&(strlen(gConfigTest)==2))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_5G, ATTR_VISIBLE, 1);
		gTest5G=1;
	}
	else if(strstr(gConfigTest,"6G")&&(strlen(gConfigTest)==2))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_6G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_6G, ATTR_VISIBLE, 1);
		gTest6G=1;
	}
	else if (strstr(gConfigTest,"2G>5G>6G")&&(strlen(gConfigTest)==8))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_6G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_6G, ATTR_VISIBLE, 1);
		gTest2G=1;
		gTest5G=1;
		gTest6G=1;
	}
	else if (strstr(gConfigTest,"2G>5G")&&(strlen(gConfigTest)==5))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_5G, ATTR_VISIBLE, 1);
		gTest2G=1;
		gTest5G=1;
	}
	else if (strstr(gConfigTest,"5G>6G")&&(strlen(gConfigTest)==5))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_6G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_6G, ATTR_VISIBLE, 1);
		gTest5G=1;
		gTest6G=1;
	}
	else if (strstr(gConfigTest,"2G>6G")&&(strlen(gConfigTest)==5))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_6G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_6G, ATTR_VISIBLE, 1);
		gTest2G=1;
		gTest6G=1;
	}
	else if (strstr(gConfigTest,"2G&5G")&&(strlen(gConfigTest)==5))
	{
		gTest2G_S_5G=1;
	}
	else if(strstr(gConfigTest,"2G||5G")&&(strlen(gConfigTest)==6))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_5G, ATTR_VISIBLE, 1);
		gTest2G_P=1;
		gTest5G_P=1;
	}
	else if (strstr(gConfigTest,"2G||6G")&&(strlen(gConfigTest)==6))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_6G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_6G, ATTR_VISIBLE, 1);
		gTest2G_P=1;
		gTest6G_P=1;
	}
	else if (strstr(gConfigTest,"5G||6G")&&(strlen(gConfigTest)==6))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_6G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_6G, ATTR_VISIBLE, 1);
		gTest5G_P=1;
		gTest6G_P=1;
	}
	else if (strstr(gConfigTest,"2G||5G||6G")&&(strlen(gConfigTest)==10))
	{
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_5G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TRACE_6G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (PnlPere, PNL_PERE_TEXTMSG_6G, ATTR_VISIBLE, 1);
		gTest2G_P=1;
		gTest5G_P=1;
		gTest6G_P=1;
	}
	else if (strstr(gConfigTest,"ZIGBEE")&&(strlen(gConfigTest)==6))
		gTestZigbee=1;
	else
	{
		MessagePopup ("ERROR", "CONFIGURATION TEST ERROR: Paramétrage Poste");
		gNPAbort = TRUE;
		QuitUserInterface (0);
		return -1;
	}
	if (VAR_GET_UINT8(&gSlot[0].variablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_VDSL,0))
		sprintf(gConfigTest,"%s||VDSL",gConfigTest);
	/*
	// -----------------------------------------------------------------------------
	// check MD5 script WIFI
	// -----------------------------------------------------------------------------
	if (FCT_ControleMD5ScriptWIFI(msgErr)<0)
	{
		MessagePopup ("Erreur INI mesures", " Erreur check MD5 Script WIFI ! ");
		return -1;
	}*/
	//NomOperation[16]="",ConfigTest[24]="";
									   
	//sprintf(NomOperation,"%s",VAR_GET_STRING(&gSlot[0].variablesConf,VAR_CONF_GTW_CONFIG_TEST,0));
	//sprintf(ConfigTest,"%s",VAR_GET_STRING(&gSlot[0].variablesConf,VAR_CONF_GTW_CONFIG_TEST,1));
	
	for (iCompteur = 0; iCompteur < VAR_NB_VAL(&gSlot[0].variablesConf,VAR_CONF_GTW_CONFIG_TEST) ; iCompteur++)
	{
		ConfigTest = (char**) realloc(ConfigTest, sizeof(char*) * 2 * iCompteur+1);
		sprintf(ConfigTestTemp1,VAR_GET_STRING(&gSlot[0].variablesConf,VAR_CONF_GTW_CONFIG_TEST,iCompteur));
		PosTag = FindPattern (ConfigTestTemp1, 0, strlen(ConfigTestTemp1), ";", 0, 0);
		strncpy(ConfigTestTemp2,&ConfigTestTemp1[PosTag+1],strlen(ConfigTestTemp1));
		ConfigTestTemp1[PosTag]='\0';
		ConfigTest[((iCompteur) * 2) + 0] = (char*) malloc( sizeof(char) * PosTag );
		ConfigTest[((iCompteur) * 2) + 1] = (char*) malloc( sizeof(char) * strlen(ConfigTestTemp2) );
		sprintf(ConfigTest[((iCompteur) * 2) + 0],"%s",ConfigTestTemp1);
		replaceSubstring(ConfigTestTemp2,"//","||");
		sprintf(ConfigTest[((iCompteur) * 2) + 1],"%s",ConfigTestTemp2);
		
	}
	
	PosTag = iCompteur*2;
	
	for (iCompteur = 0; iCompteur*2 < PosTag; iCompteur++)
	{
		//PosTag = iCompteur;
		if (!strcmp(ConfigTest[2*iCompteur+1],gConfigTest))
			break;
	}
	
	if (2*iCompteur==VAR_NB_VAL(&gSlot[0].variablesConf,VAR_CONF_GTW_CONFIG_TEST)*2)
	{
		MessagePopup (GET_MESSAGE(GENERIQUE_TTR_POPUP), " Nom d'operation ne correspondant pas au configuration du test");
		gNPAbort = TRUE;
		QuitUserInterface (0);
		return 0;
	}
		
	SetCtrlVal(PNL_MAIN, PNL_MAIN_NOM_OP, gNomOperation);
	SetCtrlVal (PnlPere, PNL_PERE_TEST_CONFIG, gConfigTest);

	
	
	
	
	
	// Mettre curseur sur le num slot
	//SetActiveCtrl(PnlPere,PNL_PERE_TXT_SLOT);
	//}
	// ======================================
	// = Affichage de la fenêtre principale =
	// ======================================
	
	DisplayPanel (PnlPere);

	return 0;
	}

	// ===================================================
	// = Quitte le programme si on clique sur annuler ou =
	// = si on ferme le panel choix produits 			 =
	// ===================================================
	if ( ((event == EVENT_LEFT_CLICK) && (control == PNL_INTIT_ANNULER)) ||
			((event == EVENT_COMMIT) && (control == PNL_INTIT_ANNULER)) )
	{
		DiscardPanel (PnlProduitId);
		gNPAbort = TRUE;
		QuitUserInterface (0);
		return 0;
	}

	return 0;
}

/********************************************************************************************************************************************/
/*											Chargement de la liste des produits																*/
/********************************************************************************************************************************************/
int ChargeListeProduits (void)
{
	int ii=0;
	int error=0;
	int errorOccured=0;

	char chTemp[512]="";
	char errorMsg[1024]= {'\0'};

	// Récupération de la liste des produits
	errorOccured = SCPROD_ProduitsPoste (&gTcomBase, &gPosteInfos, &gPosteProduits, errorMsg);
	if (errorOccured)	errChk (-1);

	// Tri des produits par PrimaryKey
	ClasseListeProduits (&gPosteProduits, 1);

	// Chargement nom produit dans panel produit
	ClearListCtrl (PnlProduitId, PNL_INTIT_INTIT);
	for (ii=0; ii<gPosteProduits.nbProduit; ii++)
	{
		if (strlen (gPosteProduits.produits[ii].sfin.chIndice))
			sprintf (chTemp, "%s-%s %s - %s(CIE)", gPosteProduits.produits[ii].sfin.chVersion,
					 gPosteProduits.produits[ii].sfin.chIndice,
					 gPosteProduits.produits[ii].sfin.chDesignation,
					 gPosteProduits.produits[ii].cie.chIndice);
		else
			sprintf (chTemp, "%s %s - %s(CIE)", gPosteProduits.produits[ii].sfin.chVersion,
					 gPosteProduits.produits[ii].sfin.chDesignation,
					 gPosteProduits.produits[ii].cie.chIndice);

		InsertListItem (PnlProduitId, PNL_INTIT_INTIT, -1, chTemp, ii);
	}

Error:
	if (errorOccured)
	{
		MessagePopup ("Erreur Chargement Liste Produit", errorMsg);
		return -1;
	}

	return 0;
}

/********************************************************************************************************************************************/
/*									Classement de la liste des produits	(Par PrimaryKey ou nom)												*/
/********************************************************************************************************************************************/
void ClasseListeProduits (T_POSTE_PRODUITS *posteProduits, int type)
{
	int ii=0;
	int idxMax=0;

	T_POSTE_PRODUIT posteProduit;

	if (posteProduits!=NULL)
	{
		for (ii=1; ii<posteProduits->nbProduit; ii++)
		{
			idxMax=ii;
			switch (type)
			{
					// Tri sur les désignations produit
				case 0:
					while ( (strcmp (posteProduits->produits[idxMax].sfin.chDesignation, posteProduits->produits[idxMax-1].sfin.chDesignation)<0) && (idxMax>0) )
					{
						TCOM_ProduitCopier (&posteProduits->produits[idxMax-1], &posteProduit);

						TCOM_ProduitSupprimer (&posteProduits->produits[idxMax-1]);
						TCOM_ProduitCopier (&posteProduits->produits[idxMax], &posteProduits->produits[idxMax-1]);

						TCOM_ProduitSupprimer (&posteProduits->produits[idxMax]);
						TCOM_ProduitCopier (&posteProduit, &posteProduits->produits[idxMax]);

						TCOM_ProduitSupprimer (&posteProduit);

						idxMax--;
						if (idxMax<=0)
							break;
					}
					break;

					// Tri sur les CODE SFIN
				default:
				case 1:
					while ( (strcmp (posteProduits->produits[idxMax].sfin.chVersion, posteProduits->produits[idxMax-1].sfin.chVersion)<0) && (idxMax>0))
					{
						TCOM_ProduitCopier (&posteProduits->produits[idxMax-1], &posteProduit);

						TCOM_ProduitSupprimer (&posteProduits->produits[idxMax-1]);
						TCOM_ProduitCopier (&posteProduits->produits[idxMax], &posteProduits->produits[idxMax-1]);

						TCOM_ProduitSupprimer (&posteProduits->produits[idxMax]);
						TCOM_ProduitCopier (&posteProduit, &posteProduits->produits[idxMax]);

						TCOM_ProduitSupprimer (&posteProduit);

						idxMax--;
						if (idxMax<=0)
							break;
					}
					break;
			}
		}
	}
}

// ==============================================================================
// FONCTION : 	  IHM_SlotCreate
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_SlotCreate ( 	T_SLOT *tSlot,
//										char *strErreurMessage 	)
// ------------------------------------------------------------------------------
// ARGUMENTS :
//				  - T_SLOT *tSlot			: Définition du SLOT,
//				  - char *strErreurMessage	: Message d'erreur.
// ------------------------------------------------------------------------------
// RETOUR :
//				  - 0 = Sortie de fonction normale
//  			  - < 0 = Erreur rencontré durant la fonction
// ------------------------------------------------------------------------------
// DESRIPTION :   Création IHM SLOT.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_SlotCreate ( T_SLOT *tSlot, char *strErreurMessage )
{
	char			chMess[8192] = {'\0'};
	char			chVal[256] = {'\0'};

	// ======================
	// = Création des panel =
	// ======================

	// Création de la panel principale
	// -------------------------------
	tSlot->ihmSlot.panelMain = LoadPanel (PnlPere, gChUirFile, PNL_MAIN);
	if ( tSlot->ihmSlot.panelMain <= 0 )
		return -1;

	// Création de la panel popup
	// --------------------------
	//tSlot->ihmSlot.panelSn = LoadPanel (tSlot->ihmSlot.panelMain, gChUirFile, PNL_SN);
	//if ( tSlot->ihmSlot.panelSn <= 0 )
	//	return -1;
	/*tSlot->ihmSlot.panelPopup = LoadPanel (tSlot->ihmSlot.panelMain, gChUirFile, PNL_POPUP);
	if ( tSlot->ihmSlot.panelPopup <= 0 )
		return -1;  */

	// Création de la panel traca
	// --------------------------
	/*tSlot->ihmSlot.panelTraca = LoadPanel (tSlot->ihmSlot.panelMain, gChUirFile, PNL_TRACA);
	if ( tSlot->ihmSlot.panelTraca <= 0 )
		return -1; */

	// Création de la panel Info
	// -------------------------
	/*	tSlot->ihmSlot.panelInfo = LoadPanel (tSlot->ihmSlot.panelMain, gChUirFile, PNL_INFO);
	if ( tSlot->ihmSlot.panelInfo <= 0 )
		return -1;  */



	// Création de la panel gestion des variables de configuration
	// -----------------------------------------------------------
	/*tSlot->ihmSlot.panelVariables = LoadPanel (tSlot->ihmSlot.panelMain, gChUirFile, PNL_VAR);
	if ( tSlot->ihmSlot.panelVariables <= 0 )
		return -1; */

	// =====================
	// = RAZ variables IHM =
	// =====================
	tSlot->ihmSlot.nPopupActif = FALSE;
	//SetCtrlAttribute (tSlot->ihmSlot.panelMain, PNL_MAIN_BT_CONFIG, ATTR_DIMMED, !gnFonctionConfiguration);
	//SetCtrlAttribute (tSlot->ihmSlot.panelMain, PNL_MAIN_TEST_PRINT_SLOT, ATTR_DIMMED, !gnFonctionImprimante);
	//SetCtrlAttribute (tSlot->ihmSlot.panelMain, PNL_MAIN_LANCE_TEST, ATTR_DIMMED, !gnFonctionSansDio);
	//SetCtrlAttribute (tSlot->ihmSlot.panelMain, PNL_MAIN_LIB_SLOT, ATTR_DIMMED, !gnFonctionVerrou);
	//SetCtrlAttribute (tSlot->ihmSlot.panelMain, PNL_MAIN_BT_TRACA_SLOT, ATTR_DIMMED, !gnFonctionTraca);

	// Nettoyage du fichier LOG
	// ------------------------
	memset (tSlot->stbLog, 0, TAILLE_MAX);

	// Maj numéro SLOT
	// ---------------
	sprintf (chVal, "Slot %d", tSlot->id+1);
	SetCtrlVal (tSlot->ihmSlot.panelMain, PNL_MAIN_SLOT, chVal);

	// Maj nom application
	// -------------------
	FCT_AfficheVersionAppli ("", tSlot->ihmSlot.panelMain);

	// ====================================
	// = Affichage de la panel principale =
	// ====================================

	// MAJ de la position de la panel
	// ------------------------------
	SetPanelAttribute (tSlot->ihmSlot.panelMain, ATTR_LEFT, tSlot->ihmSlot.panelMainLeft);
	SetPanelAttribute (tSlot->ihmSlot.panelMain, ATTR_TOP, tSlot->ihmSlot.panelMainTop);




	// Affichage de la panel
	// ---------------------
	if ( DisplayPanel (tSlot->ihmSlot.panelMain) < 0 )
		return -1;


	return 0;
}

// ==============================================================================
// FONCTION : 	  IHM_SlotRemove
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_SlotRemove ( 	T_SLOT *tSlot,
//										char *strErreurMessage 	)
// ------------------------------------------------------------------------------
// ARGUMENTS :
//				  - T_SLOT *tSlot			: Définition du SLOT,
//				  - char *strErreurMessage	: Message d'erreur.
// ------------------------------------------------------------------------------
// RETOUR :
//				  - 0 = Sortie de fonction normale
//  			  - < 0 = Erreur rencontré durant la fonction
// ------------------------------------------------------------------------------
// DESRIPTION :   Destruction IHM SLOT.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_SlotRemove ( int nItfe, char *strErreurMessage )
{
	T_SLOT  *ptrSlot = &(gSlot[nItfe]);
	int status = 0;

	// ===================================
	// = Destruction de toutes les panel =
	// ===================================

	// Destruction de la panel popup
	// -----------------------------
	if (ptrSlot->ihmSlot.panelPopup != 0)
	{
		if ( DiscardPanel (ptrSlot->ihmSlot.panelPopup) != 0 )
			return -1;
	}
	ptrSlot->ihmSlot.panelPopup = -1;

	// Destruction de la panel popup
	// -----------------------------
	if (ptrSlot->ihmSlot.panelSuperPop != 0)
	{
		if ( DiscardPanel (ptrSlot->ihmSlot.panelSuperPop) != 0 )
			return -1;
	}
	ptrSlot->ihmSlot.panelSuperPop = -1;

	// Destruction de la panel traca
	// -----------------------------
	if (ptrSlot->ihmSlot.panelTraca != 0)
	{
		if ( DiscardPanel (ptrSlot->ihmSlot.panelTraca) != 0 )
			return -1;
	}
	ptrSlot->ihmSlot.panelTraca = -1;

	// Destruction de la panel Bouton
	// ------------------------------
	if (ptrSlot->ihmSlot.panelbouton != 0)
	{
		if ( DiscardPanel (ptrSlot->ihmSlot.panelbouton) != 0 )
			return -1;
	}
	ptrSlot->ihmSlot.panelbouton = -1;

	// Destruction de la panel Configuration
	// -------------------------------------
	if (ptrSlot->ihmSlot.panelConfiguration != 0)
	{
		if ( DiscardPanel (ptrSlot->ihmSlot.panelConfiguration) != 0 )
			return -1;
	}
	ptrSlot->ihmSlot.panelConfiguration = -1;

	// Destruction de la panel Variables
	// ---------------------------------
	if (ptrSlot->ihmSlot.panelVariables != 0)
	{
		if ( DiscardPanel (ptrSlot->ihmSlot.panelVariables) != 0 )
			return -1;
	}
	ptrSlot->ihmSlot.panelVariables = -1;

	// Destruction de la panel principale (Deja faite)
	// ----------------------------------
	//if (ptrSlot->ihmSlot.panelMain != 0)
	//{
		//if ( DiscardPanel (ptrSlot->ihmSlot.panelMain) != 0 )
			//return -1;
	//}
	ptrSlot->ihmSlot.panelMain = -1;


	// ===================================
	// = Fermeture de tous les ports COM =
	// ===================================
	FCT_FermeturePortsCOM ( nItfe, strErreurMessage );


	// Fermeture interface powermeter
	// ------------------------------
	/*if(ptrSlot->g_Session > 0)
	{
		rspwrmeter_close (ptrSlot->g_Session);//fermer la session du powermetter
		rsnrpz_close(ptrSlot->g_Session);
	}*/


	return 0;
}

// ==============================================================================
// FONCTION : 	  IHM_ShowPopup
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_SlotCreate ( 	T_IHM_SLOT *tIhmSlot,
//										int type,
//										char *titre,
//										char *message 	)
// ------------------------------------------------------------------------------
// ARGUMENTS :
//				  - T_IHM_SLOT *tIhmSlot	: IHM SLOT,
//				  - int type				: Type de la fenêtre popup.
//				  - char *titre				: Titre de la fenêtre popup.
//				  - char *message			: Message de la fenêtre popup.
// ------------------------------------------------------------------------------
// RETOUR :
//				  - 0 = Sortie de fonction normale
//  			  - < 0 = Erreur rencontré durant la fonction
// ------------------------------------------------------------------------------
// DESRIPTION :   Affichage d'une fenêtre popup.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_ShowPopup ( T_IHM_SLOT *tIhmSlot, int type, char *titre, char *message )
{
	int panelWidth, labelWidth, labelLeft;
	int grilleTop, labelTop, grilleHeight, labelHeight;


	// Si la fenêtre est déjà ouverte on ne fait rien
	// ----------------------------------------------
	if ( tIhmSlot->nPopupActif == TRUE )
		return -1;

	// On prend le controle de la fenêtre
	// ----------------------------------
	tIhmSlot->nPopupActif = TRUE;

	// La fenêtre principale est désactivée
	// ------------------------------------
	SetPanelAttribute (tIhmSlot->panelMain, ATTR_DIMMED , 1);

	// Configuration de la fenêtre en fonction du type choisi
	// ------------------------------------------------------
	switch (type)
	{
			// Affichage d'une fenêtre de type information
			// -------------------------------------------
		case IHM_POPUP_TYPE_INFO:
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_OK, ATTR_VISIBLE, 1);
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_OUI, ATTR_VISIBLE, 0);
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_NON, ATTR_VISIBLE, 0);
			SetPanelAttribute (tIhmSlot->panelPopup, ATTR_BACKCOLOR, VAL_WHITE);
			break;

			// Affichage d'une fenêtre de type question
			// ----------------------------------------
		case IHM_POPUP_TYPE_QUESTION:
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_OK, ATTR_VISIBLE, 0);
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_OUI, ATTR_VISIBLE, 1);
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_NON, ATTR_VISIBLE, 1);
			SetPanelAttribute (tIhmSlot->panelPopup, ATTR_BACKCOLOR, VAL_WHITE);
			break;

			// Affichage d'une fenêtre de type erreur
			// --------------------------------------
		case IHM_POPUP_TYPE_ERREUR:
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_OK, ATTR_VISIBLE, 1);
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_OUI, ATTR_VISIBLE, 0);
			SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_CB_NON, ATTR_VISIBLE, 0);
			SetPanelAttribute (tIhmSlot->panelPopup, ATTR_BACKCOLOR, VAL_RED);
			break;

		default:
			return -1;
	}

	// MAJ du titre et du message de la fenêtre
	// ----------------------------------------
	SetPanelAttribute (tIhmSlot->panelPopup, ATTR_TITLE, titre);
	SetCtrlVal ( tIhmSlot->panelPopup, PNL_POPUP_TXT_MSG, message);

	// Le message est centré sur la fenêtre
	// ------------------------------------
	GetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_TXT_MSG, ATTR_WIDTH, &labelWidth);
	GetPanelAttribute (tIhmSlot->panelPopup, ATTR_WIDTH, &panelWidth);
	labelLeft = (int)(panelWidth-labelWidth)/2;
	SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_TXT_MSG, ATTR_LEFT, labelLeft);
	GetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_TXT_MSG, ATTR_HEIGHT, &labelHeight);
	GetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_DECO_GRILLE, ATTR_HEIGHT, &grilleHeight);
	GetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_DECO_GRILLE, ATTR_TOP, &grilleTop);
	labelTop = ((int)(grilleHeight-labelHeight)/2) + grilleTop;
	SetCtrlAttribute (tIhmSlot->panelPopup, PNL_POPUP_TXT_MSG, ATTR_TOP, labelTop);


	// Affichage de la panel popup
	// ---------------------------
	DisplayPanel (tIhmSlot->panelPopup);

	// Attente la fermeture de la fenêtre popup
	// ----------------------------------------
	while ( tIhmSlot->nPopupActif == TRUE )
	{
		Sleep (10);
		ProcessDrawEvents();
		ProcessSystemEvents();
	}

	// Fermeture de la panel popup
	// ---------------------------
	HidePanel (tIhmSlot->panelPopup);

	// La fenêtre principale est réactivée
	// -----------------------------------
	SetPanelAttribute (tIhmSlot->panelMain, ATTR_DIMMED , 0);

	return tIhmSlot->nPopupRetour;
}

// ==============================================================================
// FONCTION : 	  IHM_ShowLot
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_ShowLot ( T_IHM_SLOT *tIhmSlot, int *lot, int *palette )
// ------------------------------------------------------------------------------
// ARGUMENTS :
//				  - T_IHM_SLOT *tIhmSlot	: IHM SLOT,
//				  - int *lot				: Valeur du lot.
//				  - int *palette			: Valeur de la palette.
// ------------------------------------------------------------------------------
// RETOUR :
//				  - 0 = Sortie de fonction normale
//  			  - < 0 = Erreur rencontré durant la fonction
// ------------------------------------------------------------------------------
// DESRIPTION :   Affichage d'une fenêtre sélection lot/palette.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_ShowLot ( T_IHM_SLOT *tIhmSlot, int *lot, int *palette )
{
	// Si la fenêtre est déjà ouverte on ne fait rien
	// ----------------------------------------------
	if ( tIhmSlot->nLotActif == TRUE )
		return -1;

	// On prend le controle de la fenêtre
	// ----------------------------------
	tIhmSlot->nLotActif = TRUE;

	// La fenêtre principale est désactivée
	// ------------------------------------
	SetPanelAttribute (tIhmSlot->panelMain, ATTR_DIMMED , 1);

	// RAZ des valeurs des lot et palette
	// ----------------------------------
	/*SetCtrlVal ( tIhmSlot->panelLot, PNL_LOT_STR_PALETTE, *palette);
	SetCtrlVal ( tIhmSlot->panelLot, PNL_LOT_STR_LOT, *lot);*/

	// Affichage de la panel Lot
	// -------------------------
	DisplayPanel (tIhmSlot->panelLot);

	// Attente la fermeture de la fenêtre Lot
	// --------------------------------------
	while ( tIhmSlot->nLotActif == TRUE )
	{
		Sleep (10);
		ProcessDrawEvents();
		ProcessSystemEvents();
	}

	// Enregistrement des valeurs Lot et Palette
	// -----------------------------------------
	//GetCtrlVal ( tIhmSlot->panelLot, PNL_LOT_STR_PALETTE, palette);
	//GetCtrlVal ( tIhmSlot->panelLot, PNL_LOT_STR_LOT, lot);

	// Fermeture de la panel Lot
	// -------------------------
	HidePanel (tIhmSlot->panelLot);

	// La fenêtre principale est réactivée
	// -----------------------------------
	SetPanelAttribute (tIhmSlot->panelMain, ATTR_DIMMED , 0);

	return 0;
}

// ==============================================================================
// FONCTION : 	  IHM_GetSlotIndexFromPanel
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_GetSlotIndexFromPanel ( int panel )
// ------------------------------------------------------------------------------
// ARGUMENTS :
//				  - int panel	: Handle de la panel recherchée.
// ------------------------------------------------------------------------------
// RETOUR :
//				  - >= 0 = Index du SLOT trouvé
//  			  - < 0 = Erreur rencontré durant la fonction
// ------------------------------------------------------------------------------
// DESRIPTION :   Récupération de l'index du SLOT à partir de l'Handle d'une panel.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_GetSlotIndexFromPanel ( int panel )
{
	int idxSlot;

	// On recherche le SLOT correspondant à la panel
	// ---------------------------------------------
	for ( idxSlot=0 ; idxSlot<NBRE_INTERFACE ; idxSlot++ )
	{
		// Vérifie si la panel est celle du SLOT courant
		// ---------------------------------------------
		if ( (gSlot[idxSlot].ihmSlot.panelMain == panel)  ||
				(gSlot[idxSlot].ihmSlot.panelPopup == panel) ||
				(gSlot[idxSlot].ihmSlot.panelTraca == panel) ||
				(gSlot[idxSlot].ihmSlot.panelInfo == panel)  ||
				(gSlot[idxSlot].ihmSlot.panelLot == panel)   ||
				(gSlot[idxSlot].ihmSlot.panelVariables == panel) )
			return idxSlot;
	}

	return -1;
}

// ==============================================================================
// FONCTION : 	  IHM_CentrerObjet
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_CentrerObjet ( int panel, int objet1, int objet2, int type)
// ------------------------------------------------------------------------------
// ARGUMENTS :
//				  - T_SLOT *tSlot	: SLOT à afficher,
//				  - char *chInfo	: Message à afficher.
// ------------------------------------------------------------------------------
// RETOUR :
//				  - 0
// ------------------------------------------------------------------------------
// DESRIPTION :   Alignement de deux objets graphique.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_CentrerObjet ( int panel, int objet1, int objet2, int type)
{
	int		objet1Top=0, objet1Left=0, objet1Height=0, objet1Width=0;
	int		objet2Top=0, objet2Left=0, objet2Height=0, objet2Width=0;


	if (objet1 > 0)
	{
		GetCtrlBoundingRect (panel, objet1, &objet1Top, &objet1Left, &objet1Height, &objet1Width);
	}
	else
	{
		SetPanelAttribute (panel, ATTR_HEIGHT, objet1Height);
		SetPanelAttribute (panel, ATTR_WIDTH, objet1Width);
	}
	GetCtrlBoundingRect (panel, objet2, &objet2Top, &objet2Left, &objet2Height, &objet2Width);

	if (type == 0)
	{
		objet2Left = objet1Left + ( (objet1Width - objet2Width) / 2 );
		SetCtrlAttribute (panel, objet2, ATTR_LEFT, objet2Left);
	}
	else if (type == 1)
	{
		objet2Top = objet1Top + ( (objet1Height - objet2Height) / 2 );
		SetCtrlAttribute (panel, objet2, ATTR_TOP, objet2Top);
	}

	return 0;
}

// ==============================================================================
// FONCTION : 	  IHM_SN
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int IHM_SlotCreate ( 	T_IHM_SLOT *tIhmSlot,
//										int type,
//										char *titre,
//										char *message 	)
// ------------------------------------------------------------------------------
// ARGUMENTS :
//				  - T_IHM_SLOT *tIhmSlot	: IHM SLOT,
//				  - int type				: Type de la fenêtre popup.
//				  - char *titre				: Titre de la fenêtre popup.
//				  - char *message			: Message de la fenêtre popup.
// ------------------------------------------------------------------------------
// RETOUR :
//				  - 0 = Sortie de fonction normale
//  			  - < 0 = Erreur rencontré durant la fonction
// ------------------------------------------------------------------------------
// DESRIPTION :   Affichage d'une fenêtre SN.
//
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			20/11/2013
//  AUTEUR :		NW
//  DESCRIPTION :	Création issue de la personnalisation STB
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :
//  DATE :
//  AUTEUR :
//  DESCRIPTION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ==============================================================================
int IHM_ShowSn ( T_IHM_SLOT *tIhmSlot, char *titre )
{
	int panelWidth, labelWidth, labelLeft;
	int grilleTop, labelTop, grilleHeight, labelHeight;


	// Si la fenêtre est déjà ouverte on ne fait rien
	// ----------------------------------------------
	if ( tIhmSlot->nPopupActif == TRUE )
		return -1;

	// On prend le controle de la fenêtre
	// ----------------------------------
	tIhmSlot->nPopupActif = TRUE;

	// La fenêtre principale est désactivée
	// ------------------------------------
	//SetPanelAttribute (tIhmSlot->panelMain, ATTR_DIMMED , 1);

	// MAJ du titre et du message de la fenêtre
	// ----------------------------------------
	SetPanelAttribute (tIhmSlot->panelSn, ATTR_TITLE, titre);

	// Affichage de la panel Sn
	// ---------------------------
	DisplayPanel (tIhmSlot->panelSn);

	// La fenêtre principale est réactivée
	// -----------------------------------
	//SetPanelAttribute (tIhmSlot->panelMain, ATTR_DIMMED , 0);

	return tIhmSlot->nPopupRetour;
}

int CVICALLBACK OkCallback (int panel, int control, int event, void *callbackData, int eventData1, int eventData2)
{

	int nVal;

	char sMsg[32] = "";

	// ===========================
	// = Affichage panel config =
	// ===========================
	if (event == EVENT_LEFT_CLICK)
	{

		Radio_GetMarkedOption (PnlChoixConfig, PANEL_CONF_RADIOGROUP, &nVal);

		switch (nVal)
		{
			case 0:
				gTest2G=1;
				strcpy(sMsg,"2G");
			case 1:
				gTest5G=1;
				strcpy(sMsg,"5G");
			case 2:
				gTest6G=1;
				strcpy(sMsg,"6G");
			case 3:
				gTestALL=1;
				strcpy(sMsg,"2G>5G>6G");
			case 4:
				gTest2G_S_5G=1;
				strcpy(sMsg,"2G&5G");
			case 5:
				gTest2G_P=1;
				strcpy(sMsg,"2G||5G");
			case 6:
				gTest5G_P=1;
				strcpy(sMsg,"2G||6G");
			default :
				break;
		}

		// ======================================
		// = Affichage de la fenêtre principale =
		// ======================================

		SetPanelAttribute (PnlPere, PNL_PERE_TEST_CONFIG, sMsg);
		DiscardPanel(PnlChoixConfig);

	}
	return 0;

}

