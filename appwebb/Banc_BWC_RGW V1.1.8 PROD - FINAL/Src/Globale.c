// ==============================================================================
//   COPYRIGHT (C) SAGEM COMMUNICATIONS
//   ALL RIGHTS RESERVED.
//  
// 
// ==============================================================================
//   PROJET			: Banc HDD
//   MODULE			: TracaCom
//   PROCESSEUR		: INTEL Pentium
//   ENVIRONNEMENT	: Windows XP Pro Service Pack 2 / Labwindows CVI 8.5
// ==============================================================================
//   DESCRIPTION	: Gestion de la base TracaCom.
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


// ==============================================================================
// DECLARATION DES VARIABLES GLOBALES
// ==============================================================================

// Paramètre de connexion à la base TracaCom
// -----------------------------------------
T_TCOM_BASE gTcomBase;

// Informations sur le poste d'exécution
// -------------------------------------
T_POSTE_INFOS gPosteInfos;

// Liste des produits disponible pour le poste
// -------------------------------------------
T_POSTE_PRODUITS gPosteProduits;

// Définition des slots
// --------------------
T_SLOT gSlot[NBRE_INTERFACE];

// Fichiers ou répertoires
// -----------------------
char gChCurrentDir[MAX_PATHNAME_LEN];							// Répertoire courant
char gChIniFile[MAX_PATHNAME_LEN];								// Fichier INI complet
char gChUirFile[MAX_PATHNAME_LEN] = "ihm\\IhmBWC.uir";			// Fichier UIR
char gChNomPc[MAX_PATHNAME_LEN];								// Nom du PC
char gChCheminEtiquette[TAILLE_MIN];							// Chemin complet du répertoire contenant les masques d'étiquettes
char gMD5Script[TAILLE_MOY];

// Flag d'activation des fonctions SLOT
// ------------------------------------
int gnFonctionConfiguration = 0;								// Flag d'activation de la fonction de configuration
int gnFonctionImprimante = 0;									// Flag d'activation de la fonction de test imprimante
int gnFonctionVerrou = 0;										// Flag d'activation des fonctions de pilotage verrou
int gnFonctionTraca = 0;										// Flag d'activation des fonctions de pilotage verrou
int gnFonctionSansDio = 0;										// Flag d'activation du banc sans DIO (Bouton GO)

// Flag d'activation des fonctions SLOT
// ------------------------------------
int gnPresenceDio = 1;
int gnCanal2G = 0;
int gnCanal5G = 0;
// Flag de desactivation de la Dio

// Flag indiquant que l'application doit se terminer
// -------------------------------------------------
volatile int gNPAbort;											// Flag appuie de quitter ( fermeture panel principal )
volatile int gFlagLancementTest[NBRE_INTERFACE];				// Flag de lancement manuel du test

// Flag indiquant si le fichier LOG doit être créé
// -----------------------------------------------
int gActiveLog;

// Date Heure
// ----------
T_DATE_HEURE gDateHeure;

// Variables pour Dinan
// ----------------------
int gConnexionDinan;

// variable arbre usb
//--------------------
int gLockUsbTree;
int gLockDiskpart;
int gLockOpenVerin;
// Gestion Multitache
// ------------------
int IdLockBDD;											// Verrou pour accès au serveur BDD en multithreads
int IdLockNvm;											// Verrou pour accès au serveur BlackBox en multithreads
int IdSnClient;											// Verrou pour accès au serveur BDD en multithreads
int IdStartSfc;											// Verrou pour accès au serveur BDD en multithreads
int IdLockDongleTexasInstrument;                        // Verrou pour accès au DongleTexasInstrument en multithreads
int IdLockIR;                        					// Verrou pour émission trame IR (éviter les perturbations interslots)
int IdLockNetwork;                        				// Verrou pour les requete réseau comme Ping ou transfert FTP
int IdLockFollows;                        				// Verrou pour les appels à la DLL de Follow
int IdLockFichierLog[NBRE_INTERFACE];					// Verrou pour accès au fichier de Log de chaque Slot
int IdLockTextBox[NBRE_INTERFACE];						// Verrou pour accès à la Text Box (IHM) de chaque Slot
int	IdLockUnigraph;
// Variables Globales Log infos TRaca SAP ME
// ----------------------------------------- 
int  gFlagLogSAPME = TRUE; 									// Flag pour savoir si on Log les infos SAP ME ou non..
int  gFlagTelnetDect; 

int gnPresenceCartePicIr = 0;                                                                                                                            // 0 Absent 1 Présent  


int iQuit ; 
char gChNomProduit[TAILLE_MIN]="";
char message_TXT_info[TAILLE_MAX]="";
char Code_Erreur[TAILLE_MAX]="";
float Temps_Test_intermediaire;
char msg_erreur_persiste[TAILLE_MAX]="";

int Handlescript;

char gConfigTest[TAILLE_MIN]="";
int gTest2G=0;
int gTest5G=0;
int gTest6G=0;
int gTestALL=0;
int gTest2G_S_5G=0;
int gTest2G_P=0;
int gTest5G_P=0;
int gTest6G_P=0;
int gTestVDSL_P=0;
int gTestZigbee=0;
int gTestBuzzer=0;
int threadFunctionId1=0;
int threadFunctionId2=0;
int threadFunctionId3=0;
int threadFunctionId4=0;
int threadFunctionId5=0;
char gNomOperation[TAILLE_MIN]="";
int gFlashagePost=-1;
int gTamponPost=0;


time_t Topchrono2G=0;
time_t Topchrono5G=0;
time_t Topchrono6G=0;
time_t Topchrono2G5G=0; 
time_t Stopchrono2G=0;
time_t Stopchrono5G=0;
time_t Stopchrono6G=0;
time_t Stopchrono2G5G=0; 
time_t TopchronoVDSL=0;
time_t StopchronoVDSL=0;
time_t TopchronoBuzzer=0;
time_t StopchronoBuzzer=0;

int result2G;
int result5G;
int result6G;
int resultBuzzer;
char sLog2G[TAILLE_MAXI]="";
char sLog5G[TAILLE_MAXI]="";
char sLog6G[TAILLE_MAXI]="";
char gStrErreurMessage2G[TAILLE_MIN]=""; 
char gStrErreurMessage5G[TAILLE_MIN]=""; 
char gStrErreurMessage6G[TAILLE_MIN]=""; 
char gStrErreurMessage2G5G[TAILLE_MIN]=""; 
char gStrDescMessage2G[TAILLE_MIN]=""; 
char gStrDescMessage5G[TAILLE_MIN]=""; 
char gStrDescMessage6G[TAILLE_MIN]=""; 
char gStrDescMessage2G5G[TAILLE_MIN]="";
char gStrErreurMessageBuzzer[TAILLE_MIN]="";

int  gVDSLthread=0;
int  gThreadVDSLComplete=-1;
char ErrorMsgVDSL[2000]="";
int sResultVDSL=0;
int gTimeoutVDSL=0;
int nItfeVDSL=0;


int Tested2G_OK=0;
int Tested5G_OK=0;
int Tested6G_OK=0;
int TestedVDSL_OK=0;

char error_name			[500]="";
char error_Descreption	[500]="";
int gchFlagTraca=0;
int    gchFlagSettingUpSoftTest=0;
float gMesureBuzzer=0.0;