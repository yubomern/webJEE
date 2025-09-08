// ==============================================================================
//   COPYRIGHT (C) SAGEM COMMUNICATIONS
//   ALL RIGHTS RESERVED.
// ==============================================================================
//   PROJET			: Banc BNFT
//   MODULE			: Thread
//   PROCESSEUR		: INTEL Pentium
//   ENVIRONNEMENT	: Windows XP Pro Service Pack 2 / Labwindows CVI 8.5
// ==============================================================================
//   DESCRIPTION	: Définition des tâches de gestion des test fonctionnel
//					  et accés aux bases de données.
// 		V 1.1.0
// 		15-Décembre-2009			EAH
//		>>>	 Création issue du banc de personnalisation
// ==============================================================================
// INCLUDE
// ==============================================================================
#include "IhmBWC.h"
#include <userint.h>
#include "Include.h"

// ==============================================================================
// DECLARATION DES VARIABLES GLOBALES
// ================================!==============================================

// Gestion Multitache
// ------------------
int IdPrinter;					   // Verrou pour accès à l'imprimante en multithreads
int IdSnClient;					   // Verrou pour accès au serveur BDD en multithreads
int IdLockCle;					   // Verrou pour accès au serveur BDD en multithreads
int iTIME_OUT_MAX = 300000 ;	   // TimeOut Max
int iTIME_OUT_IP_MAX = 10000;	   // TimeOut Max IP
static int g_exeHandle;
// ==============================================================================
// DECLARATION DES VARIABLES LOCALES
// ==============================================================================

// Multitache pour le test
// -----------------------
HANDLE HdleThreadTestFonc;
HANDLE HdleThreadLectureBdd;
DWORD IdThreadTestFonc;
DWORD IdThreadLectureBdd;

// variables pour la gestion du timer HDD : 10s mini repositionnement tête de lecture
// ----------------------------------------------------------------------------------
time_t tDepartTimer;									// départ du timer
time_t tFinTimer;										// fin du timer
double difference;										// temps calculé
// Pour la gestion de test de concoordance etiquette
int  iQuit;
int  iNumSlot;
int  iListeSnScannee[20];
char strNumserie[16][20];

clock_t startTestGlobal=0;

// ==============================================================================
// DECLARATION DES FONCTIONS
// ==============================================================================
//int __stdcall ThreadChargerLogoZebra (void * data);

// ==============================================================================
// FONCTION : 	  ThreadSlot
// ------------------------------------------------------------------------------
// PROTOTYPE : 	  int __stdcall ThreadSlot (void * data)
// ------------------------------------------------------------------------------
// DESRIPTION :   Thread principale.
// ------------------------------------------------------------------------------
// MODIFICATION :
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//  VERSION :		1.1.0
//  DATE :			15/12/2009
//  AUTEUR :		EAH
//  DESCRIPTION :	Création issue de la personnalisation STB
// ==============================================================================
int __stdcall ThreadSlot (void * data)
{
	T_SLOT				*tSlot = (T_SLOT*)data;
	T_VARIABLES			*ptrVariablesConf 	= &tSlot->variablesConf;
	T_VARIABLES			*ptrVariablesEtat 	= &tSlot->variablesEtat;
	T_VARIABLES			*ptrVariablesConfSn = &tSlot->variablesConfSn;
	T_VARIABLES_TRACA	*ptrVariablesTraca 	= &tSlot->variablesTraca;
	T_MESURES			*ptrMesures = &tSlot->mesures;
	T_POSTE_PRODUIT		*ptrProduit = &gPosteProduits.produits[ptrVariablesTraca->idxProduit];

	int	nItfe=tSlot->id;
	int	error=0;
	int	status=0;
	int	resultatTest=0;
	int		 killProcess=-1; 

	char Message[50001]="";
	char trace[9600] = {'\0'};
	char strErreurMessage[TAILLE_MAX] = "";
	char strErreurMessage1[10000] = "";
	float    Temps_Test = 0.0;
	char   Temps_Test_char[TAILLE_MIN] = "";
	clock_t startTimer=0;
	int iNumBytWritten=0;
	char  chBufferLuTmp[TAILLE_MAX] = {"\0"};
	char Response [300]="";
	char sNameFile [1024]="";
	char sCmd [2048]="";
	int tagSetup = 0;
	int FAIL_on_Authorization=0;
	int iExistenceSFC=0;
	
	char				chCodeProduit_SAPME[SCPROD_OBJET_LONG_MAX];
	char				chIndiceProduit_SAPME[SCPROD_OBJET_LONG_MAX];


	// =========================================
	// = Gestion des propriétes et des mesures =
	// =========================================

	gSlot[nItfe].igHandleConnexion = -1;
	gSlot[nItfe].HandleTelnetSwitch_SP8T=-1;
	gSlot[nItfe].HandleTelnetSwitch_SP12T=-1;

	// Extraction des variables d'état de la BDD
	// -----------------------------------------
	if ( VAR_Get ( gVariablesEtat, gNbVariablesEtat,
				   ptrVariablesEtat,
				   gTcomBase.instSCProduction,
				   NULL,
				   gPosteProduits.produits[ptrVariablesTraca->idxProduit].cie.chVersion,
				   gPosteProduits.produits[ptrVariablesTraca->idxProduit].cie.chIndice,
				   gPosteInfos.chNom,
				   strErreurMessage) )
		errChk(-1);

	// Extraction des variables de mesure de la BDD
	// --------------------------------------------
	if ( MES_Get ( ptrMesures, gTcomBase.instSCProduction,
				   gPosteProduits.produits[ptrVariablesTraca->idxProduit].cie.chVersion,
				   gPosteProduits.produits[ptrVariablesTraca->idxProduit].cie.chIndice,
				   gPosteInfos.chNom,
				   nItfe,
				   gSlot[nItfe].comDecodeur.iHandle,
				   strErreurMessage) )
		errChk(-1);


	if((gTest2G==1)||(gTest2G_P==1))
	{
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_2G, ATTR_VISIBLE, 1);
		if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_2Ghz,0)==0)
		{
			MessagePopup ("Erreur Conf", "Impossible de tester 2GHz sans activer flag_GTW_BWC_Flag_test_2Ghz !");
			gNPAbort = TRUE;
			QuitUserInterface (0);
			return -1;
		}
	}
	if((gTest5G==1)||(gTest5G_P==1))
	{
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_5G, ATTR_VISIBLE, 1);
		if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_5Ghz,0)==0)
		{
			MessagePopup ("Erreur Conf", "Impossible de tester 5GHz sans activer flag_GTW_BWC_Flag_test_5Ghz !");
			gNPAbort = TRUE;
			QuitUserInterface (0);
			return -1;
		}
	}
	if((gTest6G==1)||(gTest6G_P==1))
	{
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_6G, ATTR_VISIBLE, 1);
		if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_6Ghz,0)==0)
		{
			MessagePopup ("Erreur Conf", "Impossible de tester 6GHz sans activer flag_GTW_BWC_Flag_test_6Ghz !");
			gNPAbort = TRUE;
			QuitUserInterface (0);
			return -1;
		}
	}
	if(gTest2G_S_5G==1)
	{
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_2G, ATTR_VISIBLE, 1);
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_5G, ATTR_VISIBLE, 1);
		if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_2Ghz5Ghz,0)==0)
		{
			MessagePopup ("Erreur Conf", "Impossible de tester 2GHz et 5GHz (meme script) sans activer flag_GTW_BWC_Flag_test_2Ghz5Ghz !");
			gNPAbort = TRUE;
			QuitUserInterface (0);
			return -1;
		}
	}
	if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_VDSL,0))
	{
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_VDSL, ATTR_VISIBLE, 1);
		SetCtrlAttribute (gSlot[0].ihmSlot.panelMain, PNL_MAIN_LED_VDSL, ATTR_ON_COLOR, VAL_YELLOW);
	}


	if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_BUZZER,0)>0)
	{
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_BUZZER, ATTR_VISIBLE, 1);
		SetCtrlAttribute (gSlot[0].ihmSlot.panelMain, PNL_MAIN_LED_BUZZER, ATTR_ON_COLOR, VAL_YELLOW);
	}
	//gTestBuzzer=VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_BUZZER,0);
	
	SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, TRUE);

	if (VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_TFTP, 0) == 1)
	{

		LaunchExecutableEx ("C:\\TFTPD32\\tftpd32.exe", LE_SHOWNORMAL,NULL);
	}

	gSlot[nItfe].ihmSlot.nEtat = ETAT_INIT_IHM;

	IHM_GestCtrlPnl (nItfe);
	SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_LT_GRAY);
	// ==============================================================================
	// = Boucle qui permet le test de N hdd tant que l'on ne ferme pas le programme =
	// ==============================================================================
	while (gNPAbort == FALSE)
	{
		FAIL_on_Authorization = 0;
		FIL2LO_VerifDateChemin (gSlot[nItfe].id);

#ifdef CONTROLEMEMOIRE  // Analyse fuite mémoire
		FCT_InfoMemoire( nItfe, "0" );
#endif

#ifdef NO_AUTORISATION
		FIL2LO_PrintEtape (nItfe, "!! PAS DE VERIFICATION D'AUTORISATION DE PASSAGE !!");
#endif

		// RAZ des variables / mesures / clés...
		// -------------------------------------
		FCT_TracaRaz (ptrVariablesTraca);
		MES_Reset (ptrMesures);
		//CLE_Raz (ptrCles);
		VAR_Raz (ptrVariablesEtat);
		VAR_Delete (ptrVariablesConfSn);
		// Affichage dans le LOG des paramètres de configuration du disque
		FIL2LO_PrintDebut (nItfe);
		gSlot[nItfe].ihmSlot.nEtat = ETAT_FLACHAGE_SFC;
		//	IHM_GestCtrlPnl (nItfe);
		if(gchFlagTraca)
		{
			SetCtrlVal (PnlPere, PNL_PERE_LED_TRACA, TRUE);
			SetCtrlAttribute ( PnlPere, PNL_PERE_LED_TRACA, ATTR_ON_COLOR, VAL_GREEN);
		}
		else
		{
			SetCtrlVal (PnlPere, PNL_PERE_LED_TRACA, TRUE);
			SetCtrlAttribute ( PnlPere, PNL_PERE_LED_TRACA, ATTR_ON_COLOR, VAL_RED);
		}
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_DEPANNAGE, ATTR_VISIBLE, 0);
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_RETEST, ATTR_VISIBLE, 0);
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_LABEL_TEXT, "");
		SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, ATTR_TEXT_POINT_SIZE, 12);
		status =LaunchExecutableEx ("deleteFiles.bat", LE_HIDE,NULL );
		/////******
		strcpy(gStrErreurMessage2G,"\0");
		strcpy(gStrErreurMessage5G,"\0");
		strcpy(gStrErreurMessage6G,"\0");
		strcpy(gStrErreurMessageBuzzer,"\0");
		strcpy(gStrDescMessage2G,"\0");
		strcpy(gStrDescMessage5G,"\0");
		strcpy(gStrDescMessage6G,"\0");
		strcpy(gStrDescMessage2G5G,"\0");
		memset (gStrErreurMessage2G, '\0', sizeof( gStrErreurMessage2G));
		memset (gStrErreurMessage5G, '\0', sizeof( gStrErreurMessage5G));
		memset (gStrErreurMessage6G, '\0', sizeof( gStrErreurMessage6G));
		memset (gStrErreurMessageBuzzer, '\0', sizeof( gStrErreurMessageBuzzer));
		memset (gStrDescMessage2G, '\0', sizeof( gStrDescMessage2G));
		memset (gStrDescMessage5G, '\0', sizeof( gStrDescMessage5G));
		memset (gStrDescMessage6G, '\0', sizeof( gStrDescMessage6G));
		memset (gStrDescMessage2G5G, '\0', sizeof( gStrDescMessage2G5G));

		do
		{
			killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");
		}
		while (killProcess =!1);
		do
		{
			killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");
		}
		while (killProcess =!1);
		do
		{
			killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");
		}
		while (killProcess =!1);
		do
		{
			killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");
		}
		while (killProcess =!1);
		//sprintf(Response,"**************************************************\nCONFIGURATION_TEST_WIFI : %s\n**************************************************\nMD5 SCRIPT WIFI: \n%s\n",gConfigTest,gMD5Script);
		sprintf(Response,"**************************************************\nCONFIGURATION_TEST_WIFI : %s\n**************************************************\n\n",gConfigTest);
		FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, Response);
		//terminateProcess_Proces("conhost.exe");
		// ======================================================================================
		// = Flachage SFC          												=
		// =====================================================================================
		if (gFlashagePost == 1)
		{
			IHM_GestCtrlPnl(nItfe);
			FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, "Flachage ");
			status = FCT_Flachage(nItfe, strErreurMessage, ptrVariablesTraca->OxNumSerie);
			gSlot[nItfe].ihmSlot.nEtat = ETAT_INIT_IHM;
			IHM_GestCtrlPnl (nItfe);
			strcpy(ptrVariablesTraca->CiuSfcSAPME,ptrVariablesTraca->OxNumSerie);
			FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, "SFC Flashé:");
			FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, ptrVariablesTraca->OxNumSerie);

			if (status == 0)
			{
				FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, "Flachage SFC OK");
				gSlot[nItfe].ihmSlot.nEtat = ETAT_VERIFICATION_SFC;
			}
			else
			{
				// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
				FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				strcpy(ptrVariablesTraca->chLibelleErreur, strErreurMessage);
				//SetCtrlVal(gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ptrVariablesTraca->chLibelleErreur);
				gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
				IHM_GestCtrlPnl (nItfe);
				resultatTest=0;
				gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;

			}
		}
		else
		{
			gSlot[nItfe].ihmSlot.nEtat = ETAT_DECODEUR_PRESENT;
		}
		if (gNPAbort == TRUE)
		{
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		}
		// ======================================================================================
		// = Vérification SFC                   												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_VERIFICATION_SFC) && (gNPAbort == FALSE) )
		{
			IHM_GestCtrlPnl (nItfe);
			Sleep(200);
			status = FCT_VerificationSFC (nItfe,ptrVariablesTraca->CiuSfcSAPME, ptrProduit->cie.chVersion,ptrProduit->cie.chIndice, ptrVariablesTraca->chOrdreFabINTEG,ptrVariablesTraca->chOrdreFabINTEG, strErreurMessage);
			if (status==0)
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Vérification SFC OK");
				gSlot[nItfe].ihmSlot.nEtat = ETAT_DECODEUR_PRESENT;
			}
			else
			{
				// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
				gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
				IHM_GestCtrlPnl (nItfe);
				resultatTest=0;
				gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;


			}
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Attente Fermeture Caisson	           												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat != ETAT_STOP) && (gNPAbort == FALSE)&&(gSlot[nItfe].ihmSlot.nEtat == ETAT_DECODEUR_PRESENT) )
		{
			FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "Attente Fermeture Caisson");
			//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, "Attente Fermerture caisson");

			FCT_Comm_Attente_Fermeture_Caisson (nItfe) ;
			ResetTextBox (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TRACE, "");
			SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_YELLOW);

			gSlot[nItfe].ihmSlot.nEtat = ETAT_INIT_IHM;
			IHM_GestCtrlPnl (nItfe);
			gSlot[nItfe].ihmSlot.nEtat = ETAT_DECODEUR_PRESENT;

		}
		// ======================================================================================
		// = Attente Demarrage GateWay                                                          =
		// ======================================================================================
		while (	(gSlot[nItfe].ihmSlot.nEtat == ETAT_DECODEUR_PRESENT) && (gNPAbort == FALSE) )
		{
			IHM_GestCtrlPnl (nItfe);

			//
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Eth,0))
			{
				//	status = FCT_AttenteDemarrageGateWay (nItfe, strErreurMessage);
				status = FCT_AttenteDemarrageGateWay_telnet (nItfe, strErreurMessage);
				//	status = FCT_AttenteDemarrageGateWay_telnet;

				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(IHM_DEPART_TEST));
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Demarrage produit OK");
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Demarrage Carte OK");
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, "");
					Sleep(200);
					//if ((VAR_GET_BOOL(ptrVariablesConf,FLAG_GTW_BWC_ZIGBEE,0)==0))
					//{
					//	gSlot[nItfe].ihmSlot.nEtat = ETAT_CONNEXION_TELNET;
					//	strcpy (strErreurMessage, "");
					//	strcpy (ptrVariablesTraca->chLibelleErreur, "");
					gSlot[nItfe].nTempsDebutTest = GetTickCount ();	// Mise à jour du Chrono de temps de test
					//}
					//else
					if ((strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_1")==0||strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT")==0))
						gSlot[nItfe].ihmSlot.nEtat = ETAT_AUTORISATION_PASSAGE;
					else
						gSlot[nItfe].ihmSlot.nEtat = ETAT_CONNEXION_TELNET;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "Demarrage Carte KO");
					strcpy (ptrVariablesTraca->chLibelleErreur, "Carte pas démarré");
					Sleep(3000);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
					resultatTest=0;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;

				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_AUTORISATION_PASSAGE;

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Autorisation de Passage	           												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_AUTORISATION_PASSAGE) && (gNPAbort == FALSE) )
		{
			if (gFlashagePost == 1)
			{
				if(gchFlagTraca)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_AutorisationPassage (nItfe, strErreurMessage);
					//status =0;
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(THR_MSG_AUTORISATION_PASSAGE));
						//gSlot[nItfe].ihmSlot.nEtat = ETAT_Update_IP_DUT;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_CONNEXION_TELNET;
					}
					else
					{
						//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_LABEL_TEXT,strErreurMessage );
						SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, strErreurMessage);
						// // 	// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, strErreurMessage);
						strncpy (strErreurMessage, "",TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
						resultatTest=0;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;



					}
				}
				else
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CONNEXION_TELNET;
					
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_CONNEXION_TELNET;

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Connexion Telnet                   												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_CONNEXION_TELNET) && (gNPAbort == FALSE) )
		{

			IHM_GestCtrlPnl (nItfe);
			Sleep(200);
			status = FCT_OpenConnexionTelnet (nItfe, strErreurMessage);
			if (status==0)
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Connexion Telnet OK");
				gSlot[nItfe].ihmSlot.nEtat = ETAT_INIT;
			}
			else
			{
				// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
				resultatTest = FALSE;
				gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
				IHM_GestCtrlPnl (nItfe);

			}
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;

		// ======================================================================================
		// = Initialisation 			                                                =
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_INIT) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Initialisation,0)&&(gFlashagePost == 1)&& (strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")!=0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_INITIALISATION) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Initialisation(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_INITIALISATION_OK) );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);

						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					strncpy (strErreurMessage, "",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Initialisation,1)&&(gFlashagePost == 1)&& (strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")==0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_INITIALISATION) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Initialisation(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_INITIALISATION_OK) );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);

						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					strncpy (strErreurMessage, "",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		
		
		// ======================================================================================
		// = Setting Up Soft du Test                 												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_SETUP_SOFT) && (gNPAbort == FALSE) )
		{
			if (gchFlagSettingUpSoftTest == 1)
			{

				gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
				IHM_GestCtrlPnl (nItfe);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Début Mise à niveau soft du test");
				status = FCT_Setup_Soft (nItfe, strErreurMessage);

				if (status==0)
				{
					tagSetup = 1;
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Mise à niveau soft du test OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_PING_SERVER_SFTP;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else
			{
				gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_PING_SERVER_SFTP;
			}

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		
		
		// ======================================================================================
		// = Check Ping SERVER                												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_CHECK_PING_SERVER_SFTP) && (gNPAbort == FALSE) )
		{
			if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_TEST_PING_SERVER, 0) == 1)&& (VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DHCP, 0) == 1))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Check ping Serveur");
				status = FCT_CheckPingServerSFTP (nItfe, strErreurMessage);
				strcpy(strErreurMessage,"\0");
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Ping Serveur SFTP OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_DFA_FILLE;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "===> Ping serveur SFTP NOK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_ACTIVATION_DHCP;
				}
			}
			else
			{
				gSlot[nItfe].ihmSlot.nEtat = ETAT_ACTIVATION_DHCP;
			}

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;


		// ======================================================================================
		// = Activation DHCP                 												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_ACTIVATION_DHCP) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DHCP, 0) == 1)
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Activation DHCP");
				status = FCT_Activation_DHCP (nItfe, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Activation DHCP OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_DFA_FILLE;
				}
				else
				{
					// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
			{
				gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_DFA_FILLE;
			}

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;


		// ======================================================================================
		// = CHECK DFA fille                       											=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_CHECK_DFA_FILLE) && (gNPAbort == FALSE) )
		{
			if(VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Check_DFA_FILLE,0))
			{
				if((VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_Check_DFA_FILLE) == TRUE) && (VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_Nombre_Char_DFA_FILLE) == TRUE) && (VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_TAG_DFA_FILLE) == TRUE))
				{
					IHM_GestCtrlPnl (nItfe);

					status = FCT_CHECK_DFA_FILLE(nItfe,strErreurMessage);

					if (status==1)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "==> Extraction DFA FILLE");
						gSlot[nItfe].ihmSlot.nEtat =ETAT_LECTURE_DFA_GATEWAY;
					}
					else if ((status==0)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_1")==0))
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "DFA carte FILLE ==> To be Writing");
						gSlot[nItfe].ihmSlot.nEtat =ETAT_ECRITURE_DFA;

					}
					else
					{
						// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
						SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ptrVariablesTraca->chLibelleErreur);
						resultatTest = FALSE;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);


					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "CONF DFA FILLE n'existe pas");
					strcpy (ptrVariablesTraca->chLibelleErreur, "CONF DFA FILLE n'existe pas");
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"CONF DFA FILLE n'existe pas");
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}

			}
			else
				gSlot[nItfe].ihmSlot.nEtat =ETAT_ECRITURE_DFA;
			//	gSlot[nItfe].ihmSlot.nEtat = ETAT_FLACHAGE_DFA;

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Ecriture DFA          												=
		// =====================================================================================
		if ((gSlot[nItfe].ihmSlot.nEtat == ETAT_ECRITURE_DFA) && (gNPAbort == FALSE))
		{
			if ((gFlashagePost == 1)&&(VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_DFA_GRAVAGE_ASSEMBLAGE,0)==1))
			{
				IHM_GestCtrlPnl(nItfe);
				FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, "Ecriture DFA ");
				status =FCT_EcritureDFA (nItfe, strErreurMessage);
				FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, ptrVariablesTraca->OxNumSerie);

				if (status == 0)
				{
					InetTelnetClose(gSlot[nItfe].igHandleConnexion);
					status = FCT_OpenConnexionTelnet (nItfe, strErreurMessage);
					FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, "Ecriture DFA OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_LECTURE_DFA_GATEWAY;
				}
				else
				{
					// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
					FCT_AfficheInfo(nItfe, IHM_MODE_TRACE_TXTBOX | IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy(ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					SetCtrlVal(gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ptrVariablesTraca->chLibelleErreur);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
			{
				gSlot[nItfe].ihmSlot.nEtat = ETAT_LECTURE_DFA_GATEWAY;
			}

			if (gNPAbort == TRUE)
			{
				gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
			}
		}
		// ======================================================================================
		// = Lecture DFA mére                       											=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_LECTURE_DFA_GATEWAY) && (gNPAbort == FALSE) )
		{
			if(VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_DFA_MERE,0)) //need to add this flag
			{
				if((VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_Lecture_DFA_MERE) == TRUE) && (VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_Nombre_Char_DFA_MERE) == TRUE) && (VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_TAG_DFA_MERE) == TRUE))
				{
					IHM_GestCtrlPnl (nItfe);

					status = FCT_LectureNumserieGateWay(nItfe,strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Lecture DFA carte MERE OK");
						gSlot[nItfe].ihmSlot.nEtat =ETAT_LECTURE_DFA_FILLE;
					}
					else
					{
						// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
						SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ptrVariablesTraca->chLibelleErreur);
						resultatTest = FALSE;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);


					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "CONF DFA MERE n'existe pas");
					strcpy (ptrVariablesTraca->chLibelleErreur, "CONF DFA MERE n'existe pas");
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"CONF DFA MERE n'existe pas");
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}

			}
			else
				gSlot[nItfe].ihmSlot.nEtat =ETAT_LECTURE_DFA_FILLE;
			//	gSlot[nItfe].ihmSlot.nEtat = ETAT_FLACHAGE_DFA;

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Lecture DFA Fille                       											=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_LECTURE_DFA_FILLE) && (gNPAbort == FALSE) )
		{
			if(VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_DFA_FILLE,0))
			{
				if((VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_Lecture_DFA_FILLE) == TRUE) && (VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_Nombre_Char_DFA_MERE) == TRUE) && (VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_TAG_DFA_MERE) == TRUE))
				{
					IHM_GestCtrlPnl (nItfe);

					status = FCT_LectureNumserieGateWay_FILLE(nItfe,strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Lecture DFA carte FILLE OK");
						gSlot[nItfe].ihmSlot.nEtat =ETAT_LECTURE_VERSION_SOFT;
					}
					else
					{
						// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
						SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, ptrVariablesTraca->chLibelleErreur);
						resultatTest = FALSE;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);


					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "CONF DFA FILLE n'existe pas");
					strcpy (ptrVariablesTraca->chLibelleErreur, "CONF DFA FILLE n'existe pas");
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"CONF DFA FILLE n'existe pas");
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}

			}
			else
				gSlot[nItfe].ihmSlot.nEtat =ETAT_LECTURE_VERSION_SOFT;
			//	gSlot[nItfe].ihmSlot.nEtat = ETAT_FLACHAGE_DFA;

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = LECTURE Version SOFT			                                                =
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_LECTURE_VERSION_SOFT) && (gNPAbort == FALSE) )
		{

			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_LECTURE_VERSION,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_LECTURE_VERSION) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = Lecture_Version_Soft(nItfe, strErreurMessage); /* ajout */
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Lecture Version OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_AUTORISATION_PASSAGE;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);

						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "conf_GTW_BWC_CMD_LECTURE_VERSION");
					strncpy (strErreurMessage, "",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"conf_GTW_BWC_CMD_LECTURE_VERSION n'existe pas");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_AUTORISATION_PASSAGE;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = RECUPERATION des info 			                                                =
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_RECUP) && (gNPAbort == FALSE) )
		{

			if((VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_RECUP_SN) == TRUE)&&(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_RECUP_TT) == TRUE))
			{
				IHM_GestCtrlPnl (nItfe);
				status = FCT_RecuperationVariableTraca(nItfe, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_INITIALISATION_OK) );
					gSlot[nItfe].ihmSlot.nEtat = ETAT_AUTORISATION_PASSAGE;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
				}
			}
			else
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
				strncpy (strErreurMessage, "",TAILLE_MAX-1);
				SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
				gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
				IHM_GestCtrlPnl (nItfe);
			}
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Autorisation de Passage en cas de non flashage          												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_AUTORISATION_PASSAGE) && (gNPAbort == FALSE) )
		{
			if (gFlashagePost == 0)
			{
				if(gchFlagTraca)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_AutorisationPassage (nItfe, strErreurMessage);
					//status=0;
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(THR_MSG_AUTORISATION_PASSAGE));
						gSlot[nItfe].ihmSlot.nEtat = ETAT_INIT;
					}
					else
					{
						//SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_LABEL_TEXT,strErreurMessage );
						SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, strErreurMessage);
						// // 	// !!! On ne crée pas un passage KO en cas de non autorisation de passage !!!
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, strErreurMessage);
						SetCtrlAttribute (gSlot[0].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_ON_COLOR, VAL_RED);
						strncpy (strErreurMessage, "",TAILLE_MAX-1);
						FAIL_on_Authorization = 1;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;

					}
				}

				else
				{
					SCPROD_RecuperationSFCDepuisComposant ( nItfe,
															&gTcomBase,
															ptrVariablesTraca->CieSnFille,
															ptrVariablesTraca->CiuSfcSAPME,
															&iExistenceSFC,
															strErreurMessage );
					SCPROD_InformationsSFC ( nItfe,
											 &gTcomBase,
											 ptrVariablesTraca->CiuSfcSAPME,
											 chCodeProduit_SAPME,
											 chIndiceProduit_SAPME,
											 ptrVariablesTraca->chOrdreFabINTEG,
											 strErreurMessage);
			
					gSlot[nItfe].ihmSlot.nEtat = ETAT_INIT;
				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat =ETAT_INIT;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		
		
		// ======================================================================================
		// = Initialisation 			                                                =
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_INIT) && (gNPAbort == FALSE) )
		{
			if ((VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Initialisation,0)==1)&&(gFlashagePost == 0)&& (strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")!=0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_INITIALISATION) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Initialisation(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_INITIALISATION_OK) );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_DOWNLOAD_SFTP;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);

						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					strncpy (strErreurMessage, "",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else if ((VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Initialisation,1)==1)&&(gFlashagePost == 0)&& (strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")==0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_INITIALISATION) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Initialisation(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_INITIALISATION_OK) );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_DOWNLOAD_SFTP;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);

						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					strncpy (strErreurMessage, "",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,"conf_GTW_BWC_CMD_INITIALISATION n'existe pas");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_DOWNLOAD_SFTP;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Download SFTP                  												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_DOWNLOAD_SFTP) && (gNPAbort == FALSE) )
		{
			if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DOWNLOAD_SFTP, 0) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_1")==0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Download_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Download fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DOWNLOAD_SFTP, 1) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")==0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Download_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Download fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DOWNLOAD_SFTP, 0) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT")==0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Download_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Download fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Setting Up Soft du Test                 												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_SETUP_SOFT) && (gNPAbort == FALSE) )
		{
			if (gchFlagSettingUpSoftTest == 2)
			{

				gSlot[nItfe].ihmSlot.nEtat = ETAT_SETUP_SOFT;
				IHM_GestCtrlPnl (nItfe);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Début Mise à niveau soft du test");
				status = FCT_Setup_Soft (nItfe, strErreurMessage);

				if (status==0)
				{
					tagSetup = 1;
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Mise à niveau soft du test OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_MFG;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else
			{
				gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_MFG;
			}

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;

		// ======================================================================================
		// = Update IP DUT         												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Update_IP_DUT) && (gNPAbort == FALSE) )
		{

			if((VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Interface_Eth_DUT) == TRUE)&&(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Interface_IP_DUT) == TRUE))
			{
				IHM_GestCtrlPnl (nItfe);
				status = FCT_UPDATE_IP_DUT(nItfe, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Update adress IP OK" );
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_MFG;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_MFG;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
				//strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Interface_Eth_DUT ou CONF_DEC_BWC_CMD_Interface_IP_DUT",TAILLE_MAX-1);
				//SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
				gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
				IHM_GestCtrlPnl (nItfe);

			}
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Check MFG   												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_CHECK_MFG) && (gNPAbort == FALSE) )
		{
			IHM_GestCtrlPnl (nItfe);
			if (VAR_GET_BOOL(ptrVariablesConf, CONF_GTW_BWC_FLAG_CHECK_NVRAM, 0) == 1)
			{
				status = FCT_Verification_MFG(nItfe,strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Check MFG OK" );
					gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_BUZZER;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_BUZZER;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;

		// ======================================================================================
		// = TEST BUZZER        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_BUZZER) && (gNPAbort == FALSE) )
		{
			if (gTestBuzzer==1)
			{

				IHM_GestCtrlPnl (nItfe);
				status=ConfigTestBuzzer(nItfe);
				//GetCtrlVal( PnlPere, PNL_PERE_TRACE_2G, sLog2G );
				//FIL2LO_EcritTrace (TRUE, nItfe, sLog2G);

				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST Buzzer OK" );
					gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_TEST;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, gStrErreurMessageBuzzer);
					if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
						strcpy(ptrVariablesTraca->chLibelleErreur,gStrErreurMessageBuzzer);
					else
						sprintf(ptrVariablesTraca->chLibelleErreur,"%s %s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessageBuzzer);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_TEST;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Check Test VDSL 2G 5G 6G     												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_CHECK_TEST) && (gNPAbort == FALSE) )
		{

			Tested2G_OK 	= 0;
			Tested5G_OK 	= 0;
			Tested6G_OK 	= 0;
			TestedVDSL_OK 	= 0;

			IHM_GestCtrlPnl (nItfe);
			if (VAR_GET_BOOL(ptrVariablesConf, CONF_GTW_BWC_FLAG_TAG, 0) == 1)
			{
				FCT_Verification_Cal(nItfe,strErreurMessage);
				/* Start  Checking Tests  */

				if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_2Ghz,0))
				{
					if (Tested2G_OK)
					{
						gTest2G_P=0;
						result2G = 1;
					}
				}
				if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_5Ghz,0))
				{
					if (Tested5G_OK)
					{
						gTest5G_P = 0;
						result5G = 1;
					}
				}
				if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_6Ghz,0))
				{
					if (Tested6G_OK)
					{
						gTest6G_P=0;
						result6G = 1;
					}
				}
				if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_VDSL,0))
				{
					if (TestedVDSL_OK)
						gTestVDSL_P=0;
					else
						gTestVDSL_P=1;
				}
			}
			gSlot[nItfe].ihmSlot.nEtat = ETAT_Start_Test_VDSL;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Start VDSL Thread      												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Start_Test_VDSL) && (gNPAbort == FALSE) )
		{
			int threadstatus=0;
			gVDSLthread=1;
			IHM_GestCtrlPnl (nItfe);
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_VDSL,0)&&(VAR_GET_BOOL(ptrVariablesConf,FLAG_GTW_BWC_ZIGBEE,0)==0))
			{
				if (gTestVDSL_P)
				{
					Sleep(200);
					/* Start  thread  */
					threadstatus = CmtScheduleThreadPoolFunction (DEFAULT_THREAD_POOL_HANDLE,
								   FCT_TEST_VDSL, NULL,
								   &threadFunctionId4);
				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_Check_Driver_2Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Check_Driver_2Ghz         												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Check_Driver_2Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_Check_Driver_2Ghz,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Check_Driver_2Ghz) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Check_Driver_wifi_2Ghz(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Check Driver WIFI 2Ghz OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_Update_Driver_2Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_2Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_Update_Driver_2Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Update Driver wifi 2Ghz        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Update_Driver_2Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_Update_Driver_2Ghz,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Update_Driver_2Ghz) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Update_Driver_wifi_2Ghz(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Update et check update Driver WIFI 2Ghz OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_Ping_DUT;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Update_Driver_2Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_Ping_DUT;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Ping DUT       												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Ping_DUT) && (gNPAbort == FALSE) )
		{
			if ((VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_PING,0)) && ((VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Eth,0)==0)))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_PING_DUT) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_PingSTB(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Ping DUT OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_2Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_PING_DUT",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_2Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST wifi 2Ghz        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_WIFI_2Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_2Ghz,0)&&(gTest2G==1)&&(VAR_GET_BOOL(ptrVariablesConf,FLAG_GTW_BWC_ZIGBEE,0)==0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_TEST_2Ghz) == TRUE)
					//if(TRUE == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					//OnOFFchrono2G(0);
					//status = FCT_TEST_wifi_2Ghz(nItfe, strErreurMessage,0);
					//OnOFFchrono2G(1);
					status=ConfigTest2G(nItfe);
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_2G, sLog2G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog2G);

					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST wifi 2Ghz OK" );
						//gSlot[nItfe].ihmSlot.nEtat = ETAT_cmd_exit_2Ghz;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_5Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, gStrErreurMessage2G);
						if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
							sprintf(ptrVariablesTraca->chLibelleErreur,"2GHz_KO_%s",gStrErreurMessage2G);
						else
							sprintf(ptrVariablesTraca->chLibelleErreur,"%s 2GHz_KO_%s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessage2G);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_2Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_5Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// =  cmd exit  2ghz      												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_cmd_exit_2Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_EXIT_2Ghz,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_EXIT_2Ghz) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_CmdComExecutionV9 (nItfe,AFFICHAGE_TRACE,VAR_GET_STRING(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_EXIT_2Ghz,0), NULL,NULL ,NULL,ptrVariablesTraca->chLibelleErreur, 8);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Exit OK " );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_Check_Driver_5Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Exit KO ");
						if(strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
							strcpy (ptrVariablesTraca->chLibelleErreur,"Exit 2GHz KO");
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_EXIT_2Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_Check_Driver_5Ghz;

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Check_Driver_5Ghz         												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Check_Driver_5Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_Check_Driver_5Ghz,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Check_Driver_5Ghz) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Check_Driver_wifi_5Ghz(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Check Driver WIFI 5Ghz OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_Update_Driver_5Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_5Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_Update_Driver_5Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Update Driver wifi 5Ghz        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Update_Driver_5Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_Update_Driver_5Ghz,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Update_Driver_5Ghz) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Update_Driver_wifi_5Ghz(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Update Driver WIFI 5Ghz OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_5Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Update_Driver_5Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_5Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST wifi 5Ghz        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_WIFI_5Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_5Ghz,0)&&(gTest5G==1)&&(VAR_GET_BOOL(ptrVariablesConf,FLAG_GTW_BWC_ZIGBEE,0)==0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_TEST_5Ghz) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);

					status=ConfigTest5G(nItfe);
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_5G, sLog5G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog5G);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST wifi 5Ghz OK" );
						//gSlot[nItfe].ihmSlot.nEtat = ETAT_cmd_exit_5Ghz;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_2Ghz5Ghz;

					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, gStrErreurMessage5G);
						if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
							sprintf(ptrVariablesTraca->chLibelleErreur,"5GHz_KO_%s",gStrErreurMessage5G);
						else
							sprintf(ptrVariablesTraca->chLibelleErreur,"%s 5GHz_KO_%s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessage5G);

						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_5Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_cmd_exit_5Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// =  cmd exit  5ghz      												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_cmd_exit_5Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_EXIT_2Ghz,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_EXIT_2Ghz) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_CmdComExecutionV9 (nItfe,AFFICHAGE_TRACE,VAR_GET_STRING(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_EXIT_2Ghz,0), NULL,NULL ,NULL,ptrVariablesTraca->chLibelleErreur, 8);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Exit OK " );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_2Ghz5Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Exit KO ");
						if(strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
							strcpy (ptrVariablesTraca->chLibelleErreur,"Exit 5GHz KO");
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_EXIT_2Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_2Ghz5Ghz;

		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST wifi 2Ghz and  5Ghz  												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_WIFI_2Ghz5Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_2Ghz5Ghz,0)&&(gTest2G_S_5G==1)&&(VAR_GET_BOOL(ptrVariablesConf,FLAG_GTW_BWC_ZIGBEE,0)==0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_TEST_2Ghz5Ghz) == TRUE)
					//if(TRUE == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					OnOFFchrono2G5G(0);
					status =FCT_TEST_wifi_2Ghz5Ghz(nItfe, strErreurMessage,gStrDescMessage2G5G);
					if (FindPattern (strErreurMessage, 0, sizeof(strErreurMessage), "RSSI", 0, 0)>=0)
					{
						strcpy(strErreurMessage,"");
						strcpy(gStrDescMessage2G5G,"");
						status =FCT_TEST_wifi_2Ghz5Ghz(nItfe, strErreurMessage,gStrDescMessage2G5G);
					}
					OnOFFchrono2G5G(1);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"====> TEST wifi 2Ghz et 5Ghz OK" );
						SetCtrlAttribute (gSlot[0].ihmSlot.panelMain, PNL_MAIN_LED_2G, ATTR_ON_COLOR, VAL_GREEN);
						SetCtrlAttribute (gSlot[0].ihmSlot.panelMain, PNL_MAIN_LED_5G, ATTR_ON_COLOR, VAL_GREEN);
						//gSlot[nItfe].ihmSlot.nEtat = ETAT_Check_Driver_BT;
						//gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_6Ghz;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						SetCtrlAttribute (gSlot[0].ihmSlot.panelMain, PNL_MAIN_LED_2G, ATTR_ON_COLOR, VAL_RED);
						SetCtrlAttribute (gSlot[0].ihmSlot.panelMain, PNL_MAIN_LED_5G, ATTR_ON_COLOR, VAL_RED);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_5Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}
			else
				//gSlot[nItfe].ihmSlot.nEtat = ETAT_Check_Driver_BT;
				//gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_WIFI_6Ghz;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST wifi 6Ghz   												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_WIFI_6Ghz) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_Flag_test_6Ghz,0)&&(gTest6G==1)&&(VAR_GET_BOOL(ptrVariablesConf,FLAG_GTW_BWC_ZIGBEE,0)==0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_TEST_6Ghz) == TRUE)
					//if(TRUE == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					//OnOFFchrono6G(0);
					//status =FCT_TEST_wifi_6Ghz(nItfe, strErreurMessage,0);
					//OnOFFchrono6G(1);
					status=ConfigTest6G(nItfe);
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_6G, sLog6G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog6G);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST wifi 6Ghz OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_PARALLEL;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, gStrErreurMessage6G);
						if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
							sprintf(ptrVariablesTraca->chLibelleErreur,"6GHz_KO_%s",gStrErreurMessage6G);
						else
							sprintf(ptrVariablesTraca->chLibelleErreur,"%s 6GHz_KO_%s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessage6G);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_5Ghz",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_PARALLEL;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST wifi Parallel   												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_PARALLEL) && (gNPAbort == FALSE) )
		{

			if ((gTest2G_P==1)||(gTest5G_P==1)||(gTest6G_P==1)||(gTestBuzzer==2))
			{
				IHM_GestCtrlPnl (nItfe);
				if (gTest2G_P==1)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST wifi 2GHz encours..." );
					CmtScheduleThreadPoolFunction (DEFAULT_THREAD_POOL_HANDLE,
												   ConfigTest2G, NULL,
												   &threadFunctionId1);
				}
				if (gTest5G_P==1)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST wifi 5GHz encours..." );
					CmtScheduleThreadPoolFunction (DEFAULT_THREAD_POOL_HANDLE,
												   ConfigTest5G, NULL,
												   &threadFunctionId2);
				}
				if (gTest6G_P==1)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST wifi 6GHz encours..." );
					CmtScheduleThreadPoolFunction (DEFAULT_THREAD_POOL_HANDLE,
												   ConfigTest6G, NULL,
												   &threadFunctionId3);
				}

				if (gTestBuzzer==2)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST BUZZER encours..." );
					CmtScheduleThreadPoolFunction (DEFAULT_THREAD_POOL_HANDLE,
												   ConfigTestBuzzer, NULL,
												   &threadFunctionId5);
				}




				if (gTest2G_P==1)
				{
					CmtWaitForThreadPoolFunctionCompletion (DEFAULT_THREAD_POOL_HANDLE,
															threadFunctionId1,
															OPT_TP_PROCESS_EVENTS_WHILE_WAITING);
				}
				if (gTest5G_P==1)
				{
					CmtWaitForThreadPoolFunctionCompletion (DEFAULT_THREAD_POOL_HANDLE,
															threadFunctionId2,
															OPT_TP_PROCESS_EVENTS_WHILE_WAITING);
				}
				if (gTest6G_P==1)
				{
					CmtWaitForThreadPoolFunctionCompletion (DEFAULT_THREAD_POOL_HANDLE,
															threadFunctionId3,
															OPT_TP_PROCESS_EVENTS_WHILE_WAITING);
				}

				if (gTestBuzzer==2)
				{
					CmtWaitForThreadPoolFunctionCompletion (DEFAULT_THREAD_POOL_HANDLE,
															threadFunctionId5,
															OPT_TP_PROCESS_EVENTS_WHILE_WAITING);
				}





				if (gTest2G_P==1)
				{
					CmtReleaseThreadPoolFunctionID (DEFAULT_THREAD_POOL_HANDLE, threadFunctionId1);
				}
				if (gTest5G_P==1)
				{
					CmtReleaseThreadPoolFunctionID (DEFAULT_THREAD_POOL_HANDLE, threadFunctionId2);
				}
				if (gTest6G_P==1)
				{
					CmtReleaseThreadPoolFunctionID (DEFAULT_THREAD_POOL_HANDLE, threadFunctionId3);
				}

				if (gTestBuzzer==2)
				{
					CmtReleaseThreadPoolFunctionID (DEFAULT_THREAD_POOL_HANDLE, threadFunctionId5);
				}


				if((result2G == 1) && (gTest2G_P==1))
				{
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_2G, sLog2G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog2G);
					gSlot[nItfe].ihmSlot.nEtat =ETAT_Check_Driver_BT;
				}
				if((result5G == 1) && (gTest5G_P==1))
				{
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_5G, sLog5G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog5G);
					gSlot[nItfe].ihmSlot.nEtat =ETAT_Check_Driver_BT;
				}
				if((result6G == 1) && (gTest6G_P==1))
				{
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_6G, sLog6G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog6G);
					gSlot[nItfe].ihmSlot.nEtat =ETAT_Check_Driver_BT;
				}
				if((resultBuzzer == 1) && (gTestBuzzer==2))
				{
					gSlot[nItfe].ihmSlot.nEtat =ETAT_Check_Driver_BT;
				}


				if((result2G == 0) && (gTest2G_P==1))
				{
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_2G, sLog2G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog2G);
					if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
						sprintf(ptrVariablesTraca->chLibelleErreur,"2GHz_KO_%s",gStrErreurMessage2G);
					else
						sprintf(ptrVariablesTraca->chLibelleErreur,"%s 2GHz_KO_%s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessage2G);
					gSlot[nItfe].ihmSlot.nEtat =ETAT_KO;
				}
				if((result5G == 0) && (gTest5G_P==1))
				{
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_5G, sLog5G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog5G);
					if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
						sprintf(ptrVariablesTraca->chLibelleErreur,"5GHz_KO_%s",gStrErreurMessage5G);
					else
						sprintf(ptrVariablesTraca->chLibelleErreur,"%s 5GHz_KO_%s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessage5G);
					gSlot[nItfe].ihmSlot.nEtat =ETAT_KO;
				}
				if((result6G == 0) && (gTest6G_P==1))
				{
					GetCtrlVal( PnlPere, PNL_PERE_TRACE_6G, sLog6G );
					FIL2LO_EcritTrace (TRUE, nItfe, sLog6G);
					if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
						sprintf(ptrVariablesTraca->chLibelleErreur,"6GHz_KO_%s",gStrErreurMessage6G);
					else
						sprintf(ptrVariablesTraca->chLibelleErreur,"%s 6GHz_KO_%s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessage6G);

					gSlot[nItfe].ihmSlot.nEtat =ETAT_KO;
				}
				
				if((resultBuzzer == 0) && (gTestBuzzer==2))
				{
					if (strcmp(ptrVariablesTraca->chLibelleErreur,"\0")==0)
						strcpy(ptrVariablesTraca->chLibelleErreur,gStrErreurMessageBuzzer);
					else
						sprintf(ptrVariablesTraca->chLibelleErreur,"%s %s",ptrVariablesTraca->chLibelleErreur,gStrErreurMessageBuzzer);

					gSlot[nItfe].ihmSlot.nEtat =ETAT_KO;
				}

				result2G = 0;
				result5G = 0;
				result6G = 0;
				resultBuzzer = 0;

			}
			else
				gSlot[nItfe].ihmSlot.nEtat =ETAT_Check_Driver_BT;

		}
		// ======================================================================================
		// = Check_Driver_BT       												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Check_Driver_BT) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_TEST_check_driver_BT,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Check_Driver_BT) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Check_Driver_BT(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Check Driver BT OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_Update_Driver_BT;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_BTCMD_Check_Driver_BT",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_Update_Driver_BT;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Update Driver BT        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_Update_Driver_BT) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_DEC_BWC_FLAG_Update_Driver_BT,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_DEC_BWC_CMD_Update_Driver_BT) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Update_Driver_BT(nItfe, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Update Driver BT OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_BT;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Update_Driver_BT",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_BT;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST BT        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_BT) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_BT,0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_TEST_BT) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_TEST_BT(nItfe, strErreurMessage);
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST BT OK" );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_REMONTE_SFTP;
					}
					else
					{

						//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  "CONF_DEC_BWC_CMD_Check_Driver_BT",TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_ZIGBEE;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST Zigbee        												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_ZIGBEE) && (gNPAbort == FALSE) )
		{
			if (gTestZigbee && VAR_GET_BOOL(ptrVariablesConf,FLAG_GTW_BWC_ZIGBEE,0) == 1)
			{
				IHM_GestCtrlPnl (nItfe);
				status = FCT_TEST_ZIGBEE(nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"TEST ZIGBEE OK" );
					gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_SENSOR;
				}
				else
				{

					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}

			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TEST_SENSOR;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = TEST SENSOR     												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TEST_SENSOR) && (gNPAbort == FALSE) )
		{
			if((VAR_GET_BOOL(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_SENSOR,0))&&(!strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")))
			{
				IHM_GestCtrlPnl (nItfe);
				status = FCT_TEST_SENSOR(nItfe, strErreurMessage );
				if (status == 0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "TEST SENSOR OK");
					gSlot[nItfe].ihmSlot.nEtat =ETAT_REMONTE_SFTP;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "TEST SENSOR OK");
					gSlot[nItfe].ihmSlot.nEtat =ETAT_KO;
				}

			}
			else
				gSlot[nItfe].ihmSlot.nEtat =ETAT_REMONTE_SFTP;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = REMONTE SFTP                  												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_REMONTE_SFTP) && (gNPAbort == FALSE) )
		{
			if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_REMONTE_SFTP, 0) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_1")==0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Remonte_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Remonte fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_REMONTE_SFTP, 1) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")==0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Remonte_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Remonte fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_REMONTE_SFTP, 0) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")!=0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Remonte_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Remonte fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Download SFTP                  												=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_DOWNLOAD_SFTP) && (gNPAbort == FALSE) )
		{
			if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DOWNLOAD_SFTP, 0) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_1")==0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Download_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Download fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DOWNLOAD_SFTP, 1) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")==0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Download_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Download fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else if ((VAR_GET_BOOL(ptrVariablesConf, VAR_CONF_GTW_BWC_FLAG_DOWNLOAD_SFTP, 0) == 1)&&(strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")!=0))
			{
				IHM_GestCtrlPnl (nItfe);
				Sleep(200);
				status = FCT_Download_SFTP (nItfe, strErreurMessage);
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Download fichier Calibration OK");
					gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
				}
				else
				{
					//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					strcpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage);
					resultatTest = FALSE;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);


				}
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_FINALISATION;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = FINALISATION 			                                                =
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_FINALISATION) && (gNPAbort == FALSE) )
		{
			if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Finalisation,0)&& (strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")!=0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_FINALISATION) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Finalisation(nItfe, strErreurMessage);
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_FINALISATION_OK) );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_VDSL;
					}
					else
					{
						//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST),TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}
			else if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Finalisation,1)&& (strcmp(gNomOperation,"ATR_TEST_WIFI_CONDUIT_2")==0))
			{
				if(VAR_DEFINED(ptrVariablesConf,VAR_CONF_GTW_BWC_CMD_FINALISATION) == TRUE)
				{
					IHM_GestCtrlPnl (nItfe);
					status = FCT_Finalisation(nItfe, strErreurMessage);
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
					if (status==0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_FINALISATION_OK) );
						gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_VDSL;
					}
					else
					{
						//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
						strncpy (ptrVariablesTraca->chLibelleErreur, strErreurMessage,TAILLE_MAX-1);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					strncpy (ptrVariablesTraca->chLibelleErreur,  GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST),TAILLE_MAX-1);
					SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, GET_MESSAGE(TFC_MSG_ERREUR_CONF_Finalisation_NON_EXIST));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);

				}
			}

			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_CHECK_VDSL;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = Check Test VDSL																=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_CHECK_VDSL) && (gNPAbort == FALSE)  )
		{
			if (gTestVDSL_P)
			{
				if (VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_TEST_VDSL,0))
				{
					/* Start Wait for thread VDSL to complete */
					CmtWaitForThreadPoolFunctionCompletion (DEFAULT_THREAD_POOL_HANDLE,
															threadFunctionId4,
															OPT_TP_PROCESS_EVENTS_WHILE_WAITING);
					/* Release thread functions */
					CmtReleaseThreadPoolFunctionID (DEFAULT_THREAD_POOL_HANDLE, threadFunctionId4);

					MES_EnregistrerTableau (ptrMesures, nItfe, ErrorMsgVDSL );
					if (sResultVDSL > 0)
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Test VDSL OK" );
						SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_VDSL, ATTR_ON_COLOR, VAL_GREEN);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_TRACA_BDD;
					}
					else
					{
						FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Test VDSL NOK" );
						SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED_VDSL, ATTR_ON_COLOR, VAL_RED);
						gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
						IHM_GestCtrlPnl (nItfe);
					}
				}
				else
					gSlot[nItfe].ihmSlot.nEtat = ETAT_TRACA_BDD;
			}
			else
				gSlot[nItfe].ihmSlot.nEtat = ETAT_TRACA_BDD;
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;

		// ======================================================================================
		// = Traçabilité en base																=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_TRACA_BDD) && (gNPAbort == FALSE)  )
		{
			if(gchFlagTraca)
			{
				IHM_GestCtrlPnl (nItfe);
				strcpy (ptrVariablesTraca->chLibelleErreur,"");
				status = FCT_TracaBdd (nItfe);
				//status=0;
				//ajout remonter temps de test
				Temps_Test =  (GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000 ;
				Temps_Test_intermediaire=Temps_Test;
				sprintf (Temps_Test_char,"%.2f s",Temps_Test);
				SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_Temps_Test, Temps_Test_char);
				Temps_Test_intermediaire=Temps_Test;
				FCT_EnregistrementMesure ( nItfe,TRUE);
				//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, Message);
				if (status==0)
				{
					strcpy (ptrVariablesTraca->chLibelleErreur,"\0");
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_LOG|IHM_MODE_TRACE_TXTBOX, 999, GET_MESSAGE(TFC_MSG_TRACABILITE_OK));
					resultatTest = 1;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_OK;
					IHM_GestCtrlPnl (nItfe);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_LOG|IHM_MODE_TRACE_TXTBOX, 999, GET_MESSAGE(TFC_MSG_TRACABILITE_KO));
					//strncpy (ptrVariablesTraca->chLibelleErreur, "Erreur tracabilité",TAILLE_MAX-1);
					resultatTest = 0;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_KO;
					IHM_GestCtrlPnl (nItfe);
				}
			}
			else
			{
				resultatTest = 1;
				Temps_Test =  (GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000 ;
				Temps_Test_intermediaire=Temps_Test;
				sprintf (Temps_Test_char,"%.2f s",Temps_Test);
				SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_Temps_Test, Temps_Test_char);
				Temps_Test_intermediaire=Temps_Test;
				FCT_EnregistrementMesure ( nItfe,TRUE);
				gSlot[nItfe].ihmSlot.nEtat = ETAT_OK;
				IHM_GestCtrlPnl (nItfe);
				gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;
			}
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		//IHM_GestCtrlPnl (nItfe);
		// ======================================================================================
		// = Traitement si le test est KO														=
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_KO) && (gNPAbort == FALSE) )
		{
			strcpy(msg_erreur_persiste,ptrVariablesTraca->chLibelleErreur);
			if(gchFlagTraca)
			{
				IHM_GestCtrlPnl (nItfe);
				//c'est ici affiche msg erreur dans txt_info en rouge
				//ajout remonter temps de test
				if (FAIL_on_Authorization != 1)
					status = FCT_TracaBddKo (nItfe);
					//status=0;
				Temps_Test =  (GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000 ;
				sprintf (Temps_Test_char,"%.2f s",Temps_Test);
				SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_Temps_Test, Temps_Test_char);
				Temps_Test_intermediaire=Temps_Test;
				FCT_EnregistrementMesure ( nItfe,FALSE);
				//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, Message);
				SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_ERROR, msg_erreur_persiste);
				SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO,msg_erreur_persiste );
				resultatTest = 0;//
				if (status==0)
				{
					SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_CTRL_VAL, 1);
					SetCtrlAttribute (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_LED, ATTR_DIMMED, 0);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_LOG|IHM_MODE_TRACE_TXTBOX, 999, "Enregistrement KO Traçabilite NON FAIT");
					strncpy (ptrVariablesTraca->chLibelleErreur, "Erreur tracabilité",TAILLE_MAX-1);
					gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;
				}
			}
			else
			{
				resultatTest = 0;
				Temps_Test =  (GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000 ;
				sprintf (Temps_Test_char,"%.2f s",Temps_Test);
				SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_Temps_Test, Temps_Test_char);
				Temps_Test_intermediaire=Temps_Test;
				FCT_EnregistrementMesure ( nItfe,FALSE);
				gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;
			}
		}
		if (gNPAbort==TRUE)
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
		// ======================================================================================
		// = OPEN caisson  =FCT_Comm_Caisson_Open(nItfe);
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_OPEN_CAISSON) && (gNPAbort == FALSE) )
		{
			do	{killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");} while (killProcess =!1);
			do	{killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");} while (killProcess =!1);
			do	{killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");} while (killProcess =!1);
			do	{killProcess = terminateProcess_Proces ("IQfactRun_Console.exe");} while (killProcess =!1);

			if ((VAR_GET_BOOL(ptrVariablesConf, FLAG_GTW_BWC_CLEANUP, 0) == 1)&& tagSetup == 1)
			{
				gSlot[nItfe].ihmSlot.nEtat = ETAT_CLEANUP_SOFT;
				IHM_GestCtrlPnl (nItfe);
				status = FCT_Cleanup_Soft (nItfe, strErreurMessage);
				gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;
				//FCT_AfficheInfo (0, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"============> Openning Caisson" );
			}
			IHM_GestCtrlPnl (nItfe);
			//FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX, 999, "====> opening caisson");
			status = FCT_Comm_Caisson_Open(nItfe);
			//status=0;
			//printf("%d" ,status);
			if (status==0)
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Open Caisson");
				gSlot[nItfe].ihmSlot.nEtat = ETAT_DECODEUR_PRESENT;
				//strncpy (strErreurMessage, "",TAILLE_MAX-1);
			}
			else
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,"Opening Caisson KO");

				//resultatTest = FALSE;
				gSlot[nItfe].ihmSlot.nEtat = ETAT_OPEN_CAISSON;
				//***
				strncpy (message_TXT_info, strErreurMessage,TAILLE_MAX-1);
				//strncpy (strErreurMessage, "",TAILLE_MAX-1);
				//IHM_GestCtrlPnl (nItfe);

			}
			if (gNPAbort==TRUE)
				gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;

			IHM_GestCtrlPnl (nItfe);
			if ((VAR_GET_UINT8(ptrVariablesConf,VAR_CONF_GTW_BWC_FLAG_Eth,0)==1))
			{
				//status = InetTelnetWrite (gSlot[nItfe].igHandleConnexion , "taskkill /F /tftpd64.exe",  "\r\n", -1, &iNumBytWritten, 1000);
				//TerminateProcess("C:\\Users\\G558412\\Desktop\\Tftpd64\\tftpd64.exe",0);
				TerminateExecutable (g_exeHandle);
			}

			if (resultatTest == 1)
			{
				// Ecriture fichier log
				FIL2LO_PrintResultat (nItfe, TRUE, NULL, Temps_Test/*(float)(GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000*/);
				// Ecriture trace
				// ---------------    ;
				FCT_EnvoieLogBdd( nItfe);
				FIL2LO_EcritTrace (FALSE, nItfe, "OK");

			}
			else
			{
				FIL2LO_PrintResultat (nItfe, FALSE, NULL, Temps_Test/*(float)(GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000*/);
				// Ecriture trace
				// ---------------
				FCT_EnvoieLogBdd( nItfe);
				FIL2LO_EcritTrace (FALSE, nItfe, "KO");
			}
			/*
			if (resultatTest == 1)
			{
				// Ecriture fichier log
				FIL2LO_PrintResultat (nItfe, TRUE, NULL, (float)(GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000);
				// Ecriture trace
				// ---------------    ;
				FCT_EnvoieLogBdd( nItfe);
				FIL2LO_EcritTrace (FALSE, nItfe, "OK");

			}
			else
			{
				FIL2LO_PrintResultat (nItfe, FALSE, NULL, (float)(GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000);
				// Ecriture trace
				// ---------------
				FCT_EnvoieLogBdd( nItfe);
				FIL2LO_EcritTrace (FALSE, nItfe, "KO");
			}
			*/


		}
		// ======================================================================================
		// =ATTENTE_FERMETURE_CAISSON                                                      =
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_ATTENTE_FERMETURE_CAISSON) && (gNPAbort == FALSE))
		{
			status = FCT_Comm_Attente_Fermeture_Caisson(nItfe);
			IHM_GestCtrlPnl (nItfe);
			SetCtrlVal (gSlot[nItfe].ihmSlot.panelMain, PNL_MAIN_TXT_INFO, msg_erreur_persiste);
			//if (status==0)

			if (FCT_Comm_Attente_Fermeture_Caisson(nItfe) == 0)  /*FCT_Comm_Attente_Retrait_Decoduer*/
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, IHM_STR_INFO, " Caisson Fermée  ");
				gSlot[nItfe].ihmSlot.nEtat = ETAT_DECODEUR_PRESENT;
			}
			else
			{

				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, IHM_STR_INFO, " Erreur fermeture caisson  ");
				//resultatTest = 0;
				gSlot[nItfe].ihmSlot.nEtat = ETAT_PERTE_PING;
				//strncpy (strErreurMessage, "",TAILLE_MAX-1);
				IHM_GestCtrlPnl (nItfe);
			}
			if (gNPAbort==TRUE)
				gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
			//IHM_GestCtrlPnl (nItfe);

		}
		// = Attente Perte Ping						                                            =
		// ======================================================================================
		if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_PERTE_PING) && (gNPAbort == FALSE) )
		{
			status = FCT_AttentePertePingGateWay (nItfe, strErreurMessage);
			IHM_GestCtrlPnl (nItfe);
			if (status==0)
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Perte Ping OK");
				gSlot[nItfe].ihmSlot.nEtat = ETAT_DECODEUR_PRESENT;
				//strcpy (strErreurMessage, "");
			}
			else
			{
				FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, "Perte Ping KO");

				//resultatTest = 0;
				gSlot[nItfe].ihmSlot.nEtat = ETAT_PERTE_PING;
				//strcpy (strErreurMessage, "");
				IHM_GestCtrlPnl (nItfe);
			}

/*
			if (resultatTest == 1)
			{
				// Ecriture fichier log
				FIL2LO_PrintResultat (nItfe, TRUE, NULL, (float)(GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000);
				// Ecriture trace
				// ---------------    ;
				FCT_EnvoieLogBdd( nItfe);
				FIL2LO_EcritTrace (FALSE, nItfe, "OK");

			}
			else
			{
				FIL2LO_PrintResultat (nItfe, FALSE, NULL, (float)(GetTickCount() - gSlot[nItfe].nTempsDebutTest)/1000);
				// Ecriture trace
				// ---------------
				FCT_EnvoieLogBdd( nItfe);
				FIL2LO_EcritTrace (FALSE, nItfe, "KO");
			}*/

			if (gNPAbort==TRUE)
				gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;

			//IHM_GestCtrlPnl (nItfe);
		}
		// Fermeture de la connexion Telnet si handl valide
		//----------------------------------
		if (gSlot[nItfe].igHandleConnexion!=-1)
		{
			FCT_CloseConnexionTelnet (nItfe,strErreurMessage,gSlot[nItfe].igHandleConnexion);
		}
		if (gSlot[nItfe].HandleTelnetSwitch_SP8T!=-1)
		{
			FCT_CloseConnexionTelnet (nItfe,strErreurMessage,gSlot[nItfe].HandleTelnetSwitch_SP8T);
		}
		if (gSlot[nItfe].HandleTelnetSwitch_SP12T!=-1)
		{
			FCT_CloseConnexionTelnet (nItfe,strErreurMessage,gSlot[nItfe].HandleTelnetSwitch_SP12T);
		}
		if (gNPAbort == TRUE)
		{
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
			IHM_GestCtrlPnl (nItfe);
		}
		Sleep(100);
		// ======================================================================================
		// = Attente Perte Ping						                                            =FCT_Comm_Caisson_Open(nItfe);
		// ======================================================================================
		/*	if ( (gSlot[nItfe].ihmSlot.nEtat == ETAT_PERTE_PING) && (gNPAbort == FALSE) )
			{
				status = FCT_AttentePertePingGateWay (nItfe, strErreurMessage);
				IHM_GestCtrlPnl (nItfe);
				if (status==0)
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, GET_MESSAGE(TFC_MSG_PERTE_PROMPT_OK));
					gSlot[nItfe].ihmSlot.nEtat = ETAT_DECODEUR_PRESENT;
					strncpy (strErreurMessage, "",TAILLE_MAX-1);
				}
				else
				{
					FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999,GET_MESSAGE(TFC_MSG_PERTE_PROMPT_KO));

					resultatTest = 0;
					gSlot[nItfe].ihmSlot.nEtat = ETAT_PERTE_PING;
					strncpy (strErreurMessage, "",TAILLE_MAX-1);
					IHM_GestCtrlPnl (nItfe);
				}
				if (gNPAbort==TRUE)
					gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;

				IHM_GestCtrlPnl (nItfe);
			}*/
		if (gNPAbort == TRUE)
		{
			gSlot[nItfe].ihmSlot.nEtat = ETAT_STOP;
			IHM_GestCtrlPnl (nItfe);
		}
		/*	if (gSlot[nItfe].HandleTelnetSwitch_SP8T!=-1)
			{
				FCT_CloseConnexionTelnet (nItfe,strErreurMessage,gSlot[nItfe].HandleTelnetSwitch_SP8T);
			}*/
		Sleep(100);

#ifdef CONTROLEMEMOIRE // Analyse fuite mémoire
		FCT_InfoMemoire( nItfe, "1" );
#endif

#ifdef CONTROLEMEMOIRE // Analyse fuite mémoire
		FCT_InfoMemoire( nItfe, "2" );
#endif

#ifdef CONTROLEMEMOIRE // Analyse fuite mémoire
		FCT_InfoMemoire( nItfe, "3" );
#endif

#ifdef CONTROLEMEMOIRE // Analyse fuite mémoire
		FCT_InfoMemoire( nItfe, "4" );
#endif

#ifdef CONTROLEMEMOIRE // Analyse fuite mémoire
		FCT_InfoMemoire( nItfe, "5" );
#endif

	}	// FIN DU THREAD

Error:

	IHM_GestCtrlPnl (nItfe);


	// RAZ de l'identifiant du thread
	tSlot->idThread = 0;

	// Libération mémoire allouée

	// Libération mémoire des variables de configuration produit
	VAR_Delete ( ptrVariablesConf );

	// Libération mémoire des variables de configuration liées à un SN
	VAR_Delete ( ptrVariablesConfSn );

	// Libération mémoire des variables d'état
	VAR_Delete ( ptrVariablesEtat );

	// Libération mémoire des mesures
	MES_Delete ( ptrMesures );

	// RAZ des clés
	//CLE_Delete ( ptrCles );

	// RAZ des variables de traça avant exécution du test
	FCT_TracaRaz (ptrVariablesTraca);

	// Suppression des fichiers temporaires
	DeleteFile (tSlot->chCheminMasqueEtiquette);
	DeleteFile (tSlot->chCheminLogoEtiquette);
	if (error)
	{
		FCT_AfficheInfo (nItfe, IHM_MODE_TRACE_TXTBOX|IHM_MODE_TRACE_LOG, 999, strErreurMessage);
		return -1;
	}

	return 0;
}
