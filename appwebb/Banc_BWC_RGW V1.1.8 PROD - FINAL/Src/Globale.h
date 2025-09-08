// ==============================================================================
//   COPYRIGHT (C) SAGEM COMMUNICATIONS
//   ALL RIGHTS RESERVED.
//  
// 
// ==============================================================================
//   PROJET			: Banc HDD
//   MODULE			: Globale
//   PROCESSEUR		: INTEL Pentium
//   ENVIRONNEMENT	: Windows XP Pro Service Pack 2 / Labwindows CVI 8.5
// ==============================================================================
//   DESCRIPTION	: Définition des variables et constantes globales.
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
#ifndef __GLOBALE_H__
#define __GLOBALE_H__
//#include <rsnrpz.h>

// ==============================================================================
// DECLARATION DES STRUCTURES ET ENUMERATIONS
// ==============================================================================

// Définition d'un SLOT
// --------------------
typedef struct
{
	int					id;										// Index du SLOT
	int					idThread;								// ID thread du SLOT
	int 				nCompteurPassages;												// Compteur de passage par Slots
	HANDLE				hdleThread;								// Handle thread du SLOT
	T_VARIABLES			variablesConf;							// Définition des variables de configuration utilisées par le produit
	T_VARIABLES			variablesConfPoste;					   // Définition des variables de configuration utilisées par poste    
	T_VARIABLES			variablesConfSn;						// Définition des variables de configuration utilisées pour le SN
	T_VARIABLES			variablesEtat;							// Définition des variables d'état utilisées par le produit
	T_VARIABLES_TRACA	variablesTraca;							// Définition des variables de traca
	T_MESURES			mesures;								// Définition des mesures utilisées par le produit
	T_MESURES1			mesures1;								// Définition des mesures utilisées par le produit
	T_IHM_SLOT			ihmSlot;								// IHM du SLOT
	T_PORT_COM 			comDecodeur;				   			// Port COM decodeur
	T_PORT_COM 			comImprimante;			   				// Port COM imprimante
	T_PORT_COM 			comGenerique_A;
	T_PORT_COM 			comCaisson ;						// Port COM caisson
	// Port COM Generique A
	//T_PORT_USB			comUsb;									// Port USB du HDD
    //T_PC_CLIENT         pcclient;                               // PC Client
	//T_PC_SERVEUR        pcserveur;                              // PC Serveur
	char 				chCheminLog[TAILLE_MIN];				// Chemin complet du répertoire contenant les fichiers LOG
	char 				chCheminMasqueEtiquette[TAILLE_MIN];	// Chemin complet du fichier masque étiquette
	char 				chCheminLogoEtiquette[TAILLE_MIN];	// Chemin complet du fichier logo étiquette
	long				nTempsDebutTest;						// Valeur du compteur de tick (ms) en début de test
	long				nTempsFinTest;							// Valeur du compteur de tick (ms) en fin de test
	char 				stbTraceDemarrage[TAILLE_MOY];	// Trace de démarrage du décodeur
	char 				stbLog[1000000];				// Trace LOG du test du GATEWAY
	char				chMoisJourAnnee[TAILLE_MIN];			// MM-JJ-AAAA au démarrage du banc
	// Les liens de com en telnet
	//-------------------------------------------------------------------------------------
	int                 igHandleConnexion;                      	// Handle de connexion 
	//ressource ME
	char 				sRessource[TAILLE_MAX];				//ressource ME
	T_BNFT            	BNFTnteg;										// Définition des variables bouton
	ViSession           g_Session; 
	int                 HandleTelnetSwitch_SP8T;
	int                 HandleTelnetSwitch_SP12T;
	char                Bufflu[TAILLE_MAX];

}T_SLOT;



// ==============================================================================
// DECLARATION DES VARIABLES GLOBALES
// ==============================================================================

// Paramètre de connexion à la base TracaCom
// -----------------------------------------
extern T_TCOM_BASE gTcomBase;

// Informations sur le poste d'exécution
// -------------------------------------
extern T_POSTE_INFOS gPosteInfos;

// Liste des produits disponible pour le poste
// -------------------------------------------
extern T_POSTE_PRODUITS gPosteProduits;

// Définition des slots
// --------------------
extern T_SLOT gSlot[NBRE_INTERFACE]; 

// Fichiers ou répertoires
// -----------------------
extern char gChCurrentDir[MAX_PATHNAME_LEN];				// Répertoire courant
extern char gChIniFile[MAX_PATHNAME_LEN];					// Fichier INI complet
extern char gChUirFile[MAX_PATHNAME_LEN];					// Fichier UIR
extern char gChNomPc[MAX_PATHNAME_LEN];						// Nom du PC
extern char gChCheminEtiquette[TAILLE_MIN];				// Chemin complet du répertoire contenant les masques d'étiquettes

// Flag d'activation des fonctions SLOT
// ------------------------------------
extern int gnFonctionConfiguration;							// Flag d'activation de la fonction de configuration
extern int gnFonctionImprimante;							// Flag d'activation de la fonction de test imprimante
extern int gnFonctionVerrou;								// Flag d'activation des fonctions de pilotage verrou
extern int gnFonctionTraca;									// Flag d'activation des fonctions de traca
extern int gnFonctionModeUsb;								// Définition du mode USB à deux ou trois paramètres
// Flag indiquant que l'application doit se terminer
// -------------------------------------------------
extern volatile int gNPAbort;								// Flag appuie de quitter ( fermeture panel principal )
extern volatile int gFlagLancementTest[NBRE_INTERFACE];		// Flag de lancement manuel du test

// Flag indiquant si le fichier LOG doit être créé
// -----------------------------------------------
extern int gActiveLog;
extern int gnPresenceDio;										// Flag de desactivation de la Dio 
extern int gnCanal2G;
extern int gnCanal5G;
extern char gConfigTest[TAILLE_MIN];
extern char gNomOperation[TAILLE_MIN];
extern int gFlashagePost;
extern char gMD5Script[TAILLE_MOY];
extern int gTestBuzzer;
extern int gTamponPost;
// Date Heure
// ----------
extern T_DATE_HEURE gDateHeure;


// Variables pour Dinan
// ----------------------
extern int gConnexionDinan;
// Gestion Lock Multitache
// -----------------------
extern int IdLockBDD;                                          // Verrou pour accès au serveur BDD en multithreads
extern int IdLockNvm;                                          // Verrou pour accès au serveur BlackBox en multithreads
extern int IdSnClient;                                         // Verrou pour accès au serveur BDD en multithreads
extern int IdStartSfc;                                         // Verrou pour accès au serveur BDD en multithreads
extern int IdLockDongleTexasInstrument;                        	// Verrou pour accès au DongleTexasInstrument en multithreads
extern int IdLockIR;                        					// Verrou pour émission trame IR (éviter les perturbations interslots)
extern int IdLockNetwork;                        				// Verrou pour les requete réseau comme Ping ou transfert FTP
extern int IdLockFollows;                        				// Verrou pour les appels à la DLL de Follow
extern int IdLockFichierLog[NBRE_INTERFACE];					// Verrou pour accès au fichier de Log de chaque Slot
extern int IdLockTextBox[NBRE_INTERFACE];						// Verrou pour accès à la Text Box (IHM) de chaque Slot
// Variables Globales Log infos TRaca SAP ME
// ----------------------------------------- 
extern int  gFlagLogSAPME; 									// Flag pour savoir si on Log les infos SAP ME ou non..
extern int  gFlagTelnetDect; 
extern int Handlescript;

extern int  gnPresenceCartePicIr;                                                                                                                      // 0 Absent 1 Présent  
extern char gChNomProduit[TAILLE_MIN];
extern char message_TXT_info[TAILLE_MAX];
extern char Code_Erreur[TAILLE_MAX];
extern float Temps_Test_intermediaire;
extern char msg_erreur_persiste[TAILLE_MAX];


extern int gTest2G;
extern int gTest5G;
extern int gTest6G;
extern int gTestALL;
extern int gTest2G_S_5G;
extern int gTest2G_P;
extern int gTest5G_P;
extern int gTest6G_P;
extern int gTestVDSL_P;
extern int gTestZigbee;
extern int threadFunctionId1 ;
extern int threadFunctionId2 ;
extern int threadFunctionId3 ;
extern int threadFunctionId4 ;
extern int threadFunctionId5 ;
extern time_t Topchrono2G;
extern time_t Topchrono5G;
extern time_t Topchrono6G;
extern time_t Topchrono2G5G; 
extern time_t Stopchrono2G;
extern time_t Stopchrono5G;
extern time_t Stopchrono6G;
extern time_t Stopchrono2G5G; 
extern time_t TopchronoVDSL;
extern time_t StopchronoVDSL;
extern time_t TopchronoBuzzer;
extern time_t StopchronoBuzzer;
extern int  gVDSLthread;
extern int  gThreadVDSLComplete;
extern char ErrorMsgVDSL[2000]; 
 
extern int result2G;
extern int result5G;
extern int result6G;
extern int sResultVDSL;
extern int gTimeoutVDSL;
extern int nItfeVDSL;
extern int resultBuzzer;

extern char sLog2G[TAILLE_MAXI];
extern char sLog5G[TAILLE_MAXI];
extern char sLog6G[TAILLE_MAXI];

extern char gStrErreurMessage2G[TAILLE_MIN];
extern char gStrErreurMessage5G[TAILLE_MIN];
extern char gStrErreurMessage6G[TAILLE_MIN];
extern char gStrErreurMessage2G5G[TAILLE_MIN];
extern char gStrDescMessage2G[TAILLE_MIN];
extern char gStrDescMessage5G[TAILLE_MIN];
extern char gStrDescMessage6G[TAILLE_MIN];
extern char gStrDescMessage2G5G[TAILLE_MIN];
extern char gStrErreurMessageBuzzer[TAILLE_MIN];

extern int Tested2G_OK;
extern int Tested5G_OK;
extern int Tested6G_OK;
extern int TestedVDSL_OK;

extern char error_name			[500];
extern char	error_Descreption	[500];
extern int    gchFlagTraca;
extern int    gchFlagSettingUpSoftTest;
extern float gMesureBuzzer;

#endif	// #ifndef __GLOBALE_H__
