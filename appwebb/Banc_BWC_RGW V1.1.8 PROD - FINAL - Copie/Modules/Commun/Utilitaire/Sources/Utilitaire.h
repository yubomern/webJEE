#ifndef __Utilitaire_H
#define __Utilitaire_H
																			
#define	CheckDynamicMemory(tag)\
 		CVIDynamicMemoryInfo (tag, &AllocatedBlocks, &AllocatedBytes, DYNAMIC_MEMORY_SHOW_ALLOCATED_MEMORY);\
		if (AllocatedBlocks != 0)\
 		printf("Recherche des fuites memoire : %s\nBlocs alloues = %d\tOctets alloues = %d\n", tag, AllocatedBlocks, AllocatedBytes);
unsigned int AllocatedBlocks;			// variable utilisée pour la macro CheckDynamicMemory
unsigned int AllocatedBytes;			// variable utilisée pour la macro CheckDynamicMemory
/* -------------------------------------------------------------------------*
 *	.FICHIERS INCLUS				                                        *
 * -------------------------------------------------------------------------*/

//extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreProduit(char tcCheminIni[100],char *pcProduitChoisit, short *errorOccurred, long *errorCode, char errorMsg[1024]);


extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreProduit(char tcCheminIni[100],char *pcProduitChoisit, short *errorOccurred, long *errorCode, char errorMsg[1024]);
//extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreProduitNT(int nProduits, char **pcProduits,char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreProduitNT(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreChoixProduit(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, char PanneauTitre[64], char PanneauBtValider[64], char PanneauListeProduit[64], char PanneauRechercheCar[64], char PanneauBtSuivant[64], short *errorOccurred, long *errorCode, char errorMsg[1024]); 
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreChoixProduitComplet(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcCodeSFIN,char *pcIndiceCIE,char *pcIndiceSFIN, char PanneauTitre[64], char PanneauBtValider[64], char PanneauListeProduit[64], char PanneauRechercheCar[64], char PanneauBtSuivant[64], short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_SoftVersion(char *versionLogicielle, short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancOuverture(int taille_1_2_3, char *titre, short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancFermeture(short *errorOccurred, long *errorCode, char errorMsg[1024]); 
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancAjouteLigne(char *texte, short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancEtatLigne(int etat_0_1_2, short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancSelectionPremier(short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancSelectionSuivant(short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_Fichier_OuvreEcritFermeTexte (char *tcNomFichier, char *ChaineAEcrire, int Append, short *errorOccurred, long *errorCode, char errorMsg[1024]); 
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_Fichier_OuvreLitFermeTexte (char *tcNomFichier, char *Chaine, int iTailleChaine, int *piTailleLu, int iSetPosFichier, short *errorOccurred, long *errorCode, char errorMsg[1024]);
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_TextePressePapierCTRLV (char *pcTexteAColler, short *errorOccurred, long *errorCode, char errorMsg[1024]);

extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_Install(int *iHandlePanel, char tcTitrePanel[32], int iPanelHeight, int iPanelWidth, int iCouleurPanel, char tcTitreBouton[32], int *iHdleCtrlMessagePrincipal, char tcMessagePrincipal[64], int iTaillePoliceMesPrincipal, char tcMessageSecond[64], int iTaillePoliceMesSecond, short *errorOccurred, long *errorCode, char errorMsg[1024]); 
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_Remove(int iHandlePanel, short *errorOccurred, long *errorCode, char errorMsg[1024]); 
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_PasseMes(int iHandlePanel, int *iPanelClose, int iHdleCtrlMessagePrincipal, char tcMessagePrincipal[64], short *errorOccurred, long *errorCode, char errorMsg[1024]); 
extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_GetUserEvent(int *EventPanel, int *EventID, short *errorOccurred, long *errorCode, char errorMsg[1024]); 

extern void __declspec(dllexport) __stdcall Utilitaire_MAIN_Panneau_Password(char tcPassword[50], int *iAppuiAnnuler, char tcTitrePanelPassword[32], int iPanelHeight, int iPanelWidth, int iCouleurPanel, char tcLabelPwdMauvais[50], short *errorOccurred, long *errorCode, char errorMsg[1024]); 


#endif
