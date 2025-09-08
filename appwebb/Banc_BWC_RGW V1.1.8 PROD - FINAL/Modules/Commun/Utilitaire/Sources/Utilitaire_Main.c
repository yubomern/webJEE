/*************************************************************************************************************/
/*                                                                 					  						 */
/*    Nom du fichier		:  Utilitaire_Main											  						 */
/*                         								,                   		  						 */
/*************************************************************************************************************/
/*							Evolutions		                        				  						 */
/* __________________________________________________________________________________________________________*/
/*     Date    	|   Auteur	  	| Version 	|            Description        		  						 */
/* _____________|_______________|___________|________________________________________________________________*/
/*  07/10/2008 	|SVE			| 1.00  	| Fichier Main de la DLL DEKTEC			  						 */
/*  01/12/2008 	|FLE			| 1.10  	| ajout de Fonctionnalités				  						 */
/*				|				|			|	- panneau init banc			 		  						 */
/*				|				|			|	- version					           						 */
/*  19/12/2008 	|FLE			| 1.11  	| ajout des fonctions 	 				  						 */
/*				|				|			|CmtReleaseThreadPoolFunctionID	 		  						 */
/*				|				|			|et CmtDiscardTSQ				 		  						 */
/*  27/02/2009 	|FLE			| 1.12  	| ajout d'une macro de surveil-			  						 */
/*				|				|			|-ance des fuites mémoire				  						 */
/*				|				|			|+ attribut du panneau d'init			  						 */
/*				|				|			|pour qu'il reste en face avant 		  						 */
/*	01/10/2009	|CBE			| 2.0		| Ajout d'une fonction          		  						 */
/*				|				|S08010AA04 | 	  (FenetreProduitNT)				  						 */
/*				|				|			| Correspondant a la nvle TRaca 		  						 */
/*	27/11/2009	|SVE			|S08010AA05	|- Redimensionnement Panneau dans Utilitaire_MAIN_FenetreProduit()*/
/*				|				|ou V2.1.0  |Utilitaire_MAIN_FenetreProduitNT()	 	 						 */
/*				|				|			|- Mise en comment.de ligne dans Utilitaire_MAIN_CreationPanel() */									  		  
/*		    	|				|			|- Panneau mauvais face avant			 						 */			    
/*				|				|			|Ajout DisplayPanel (PanelHandle);       						 */			    
/*				|				|			|Dans Utilitaire_MAIN_FenetreInitBancEtatLigne()				 */					    
/*				|				|			|- Ajout Utilitaire_MAIN_Fichier_OuvreEcritFermeTexte()	 	     */									  		  
/*				|				|			|- Ajout Utilitaire_MAIN_Fichier_OuvreLitFermeTexte()	 		 */									  		  
/*	27/12/2009	|MBH			|V2.1.1		|- Redimensionnement Panneau dans 								 */ 					  		  
/*				|				|			|  Utilitaire_MAIN_FenetreProduitNT		    				 	 */					  		  
/*	11/10/2010	|SVE			|S08010AA06	|- Tri et recherche item dans Panneau  							 */ 					  		  
/*				|				|ou V2.2.0  |  Utilitaire_MAIN_FenetreProduitNT ()	    				 	 */					  		  
/*	28/10/2010	|SVE			|S08010AA08	|- Envoi un texte dans le presse papier et le colle avec CTRL V	 */ 					  		  
/*				|				|ou V2.4.0  |  Utile pour envoi vers panneau (type lecteur code barre RS232) */					  		  
/*				|				|  			|  Utilitaire_MAIN_TextePressePapierCTRLV ()	    		 	 */	
/*				|				|  			|  	    													 	 */
/*  30/03/2011	|SDT			|V2.5.0		|-Ajout Utilitaire_MAIN_FenetreChoixProduitComplet				 */  
/*				|				|  			| Recuperation SFIN etIndiceSFIN 	    						 */  
/*				|				|  			|  	    													 	 */  
/*  20/09/2011	|SVE			|V2.6.0		|-Ajout 														 */
/*				|				|  			| Utilitaire_MAIN_PanneauQuelconque_Install()				 	 */  
/*				|				|  			| Utilitaire_MAIN_PanneauQuelconque_Remove()   	   			 	 */  
/*				|				|  			| Utilitaire_MAIN_PanneauQuelconque_PasseMes()   			 	 */  
/*				|				|  			| Utilitaire_MAIN_PanneauQuelconque_GetUserEvent()			 	 */  
/*				|				|  			| CVICALLBACK Utilitaire_MAIN_PanneauQuelconque_InstallCallback()*/  
/*				|				|  			| volatile int PanneauQuelconqueQuitter 	    				 */  
/*  13/10/2011	|SVE			|V2.7.0		|- Utilitaire_MAIN_Panneau_Password()							 */
/* ----------------------------------------------------------------------------------------------------------*/
/* Nom des fonctions :	Utilitaire_MAIN_SoftVersion									  						 */
/*						Utilitaire_MAIN_FenetreProduit								  						 */
/*						Utilitaire_MAIN_FenetreInitBancOuverture					  						 */
/*						Utilitaire_MAIN_FenetreInitBancFermeture					  						 */
/*						Utilitaire_MAIN_CreationPanel								  						 */
/*						Utilitaire_MAIN_FenetreInitBancAjouteLigne					  						 */
/*						Utilitaire_MAIN_FenetreInitBancSelectionPremier				  						 */
/*						Utilitaire_MAIN_FenetreInitBancSelectionSuivant				  						 */
/*						Utilitaire_MAIN_FenetreInitBancEtatLigne					  						 */
/*						Utilitaire_MAIN_Fichier_OuvreEcritFermeTexte				  				 		 */
/*						Utilitaire_MAIN_Fichier_OuvreLitFermeTexte					  				 		 */
/*						Utilitaire_MAIN_FenetreChoixProduitComplet					  				 		 */
/*						Utilitaire_MAIN_PanneauQuelconque_Install					  				 		 */
/*						Utilitaire_MAIN_PanneauQuelconque_Remove					  				 		 */
/*						Utilitaire_MAIN_PanneauQuelconque_PasseMes					  				 		 */
/*						Utilitaire_MAIN_PanneauQuelconque_GetUserEvent				  				 		 */
/*************************************************************************************************************/
/*							Evolutions avenirs proposées							  						 */
/* __________________________________________________________________________________________________________*/
/*     Date    	|   Auteur	  	|               Description                 		  						 */
/* _____________|_______________|____________________________________________________________________________*/
/*  07/10/2008 	|SVE			| - Fonction "Utilitaire_MAIN_FenetreProduit		 						 */
/*  12/12/2008 	|SVE			| - Fonction "Utilitaire_MAIN_FenetreChoixProduit	 						 */
/*  			|				|	    											  						 */
/*  			|				|													  						 */
/*  			|				|													  						 */
/* ----------------------------------------------------------------------------------------------------------*/
/*																					  						 */
/*************************************************************************************************************/

#include "windows.h"
#include "pwctrl.h"
#include <formatio.h>
#include "inifile.h"
#include <ansi_c.h>
#include <utility.h>
#include "tsutil.h"
#include "Utilitaire.h"
#include "stdtst.h"
#include <cvirte.h>		
#include <userint.h>
#include <winuser.h>


/* -------------------------------------------------------------------------*
 *	.DEFINITIONS DE CONSTANTES					                            *
 * -------------------------------------------------------------------------*/
#define	VERSION	"S08010AA08"
#define	BON		0
#define	MAUVAIS	1
#define ENCOURS	2
#define	PETIT	1
#define	MOYEN	2
#define	GRAND	3

//Modif Tri S08010AA06 le 11/06/2010
#define	NBR_ITEM_MAX	1024

/* -------------------------------------------------------------------------*
 *	.DEFINITIONS DE VARIABLES GLOBALES			                            *
 * -------------------------------------------------------------------------*/
volatile int Quitter;
volatile int PanelHandle, HandleTitre, HandleCtrlListBox, HandleCtrlBouton;
int ThreadFonctionId;
volatile int Hauteur, Largeur;
//V2.6.0 
volatile int PanneauQuelconqueQuitter;  


/* -------------------------------------------------------------------------*
 *	.FONCTIONS PRIVES							                            *
 * -------------------------------------------------------------------------*/
int CVICALLBACK Utilitaire_MAIN_CreationPanel (void *functionData);
//V2.6.0 
static int CVICALLBACK Utilitaire_MAIN_PanneauQuelconque_InstallCallback (int panelHandle, int controlID, int event, void *callbackData, int eventData1, int eventData2);


//Modif Tri S08010AA06 le 11/06/2010-------------------------------------
int compare (void const *a, void const *b);

typedef struct
STTRIE{
	char tcNom[256];
	int iUsed;
}STTRIE;

// fonction utilisateur de comparaison fournie a qsort() 
int compare (void const *a, void const *b)
{
   long const *pa = a;
   long const *pb = b;
   /* evaluer et retourner l'etat de l'evaluation (tri croissant) */
   return *pa - *pb;
}
//FIN Modif Tri S08010AA06 le 11/06/2010-------------------------------------


/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_SoftVersion 
 *
 *      .DESCRIPTION  		: 	Renvoie la version logicielle de la DLL
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	versionLogicielle : version logicielle sous la forme  "S08010AA00" 
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	07/10/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_SoftVersion(char *versionLogicielle, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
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

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreProduit
 *
 *      .DESCRIPTION  		: 	Affiche un panneau pour choix produit
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	tcCheminIni : Chemin du fichier ini
 *							  	pcProduitChoisit : Retourne le nom du fichier choisit dans la liste
 *							  	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	07/10/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreProduit(char tcCheminIni[100],char *pcProduitChoisit, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
int iHandlePanel;
int EventPanel, EventID;
char tcLabel[100];
int iIndex,i;

IniText iHandleIni;
char *pcNomSection;
long lErreur;
int iCtrlBouton,iCtrlListBox;

	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	lErreur= 0;
	//Création et configuration du Panneau de saisie des produits
/*	iHandlePanel = NewPanel (0, "Choix produit",VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,550 ,500);
	iCtrlBouton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, "    VALIDER    ",450 ,370);
	SetCtrlAttribute (iHandlePanel, iCtrlBouton, ATTR_LABEL_POINT_SIZE,17 );
	iCtrlListBox = NewCtrl (iHandlePanel, CTRL_LIST, "LISTE PRODUIT   ",50 ,50 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_HEIGHT,240 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_WIDTH,300 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_POINT_SIZE,21 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
*/	
	//changement de dimension, S08010AA05 V2.1.0 le 24/11/2009
	iHandlePanel = NewPanel (0, "Choix produit",VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,550 ,600);
	iCtrlBouton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, "    VALIDER    ",450 ,460);
	SetCtrlAttribute (iHandlePanel, iCtrlBouton, ATTR_LABEL_POINT_SIZE,17 );
	iCtrlListBox = NewCtrl (iHandlePanel, CTRL_LIST, "LISTE PRODUIT   ",50 ,50 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_HEIGHT,240 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_WIDTH,400 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_POINT_SIZE,21 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
	
	//lecture fichier ini
	iHandleIni = Ini_New (0);
//	lErreur = Ini_ReadFromFile (iHandleIni, "C:\\BFE01\\PRODUIT.ini");
	lErreur = Ini_ReadFromFile (iHandleIni, tcCheminIni);
	if(lErreur !=0) goto Erreur;
	iIndex = Ini_NumberOfSections (iHandleIni);
	for(i=1;i<=iIndex;i++)
	{	
		Ini_NthSectionName (iHandleIni, i, &pcNomSection);
		InsertListItem (iHandlePanel,iCtrlListBox ,(i-1) , pcNomSection,(i-1) );
	
	}
	Ini_Dispose (iHandleIni);
	
	//install du panneau
	InstallPopup (iHandlePanel);
// met le panneau en face avant - S08010AA05 le 24/11/2009
	DisplayPanel (iHandlePanel); 
	ProcessDrawEvents ();
	
	do
	{
		GetUserEvent(1, &EventPanel, &EventID);  //attente d'un evenement
	}
	while ((EventPanel== iHandlePanel) && (EventID != iCtrlBouton) && (EventID != iCtrlListBox));
	
	//retour du produit selectionné
	GetCtrlIndex (iHandlePanel,iCtrlListBox,&iIndex );
	GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, pcProduitChoisit);
//	GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, tcLabel);
	
	
	RemovePopup(0);

Erreur :
	DiscardPanel (iHandlePanel);
	ProcessDrawEvents ();
	
	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb lecture fichier ini");
   	}
}
/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreProduitNT 
 *
 *      .DESCRIPTION  		: 	Affiche un panneau pour choix produit de la 
 *								nouvelle Tracabilité, Maintenant on ne scrute plus 
 *								les tags du fichier ini mais on prend un tableau de 
 *								strings en entrée.
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	20/09/2009
 *****************************************************************************/
//void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreProduitNT(int nProduits, char **pcProduits,char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreProduitNT(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
int iHandlePanel;
int EventPanel, EventID;
char tcLabel[100];
int iIndex,i,iBuffer,iCpt1,iCpt2,iLength;

IniText iHandleIni;
char *pcNomSection;
long lErreur;
int iCtrlBouton,iCtrlListBox,iCtrlTextBox,iCtrlButton; 

//Modif S08010AA06 le 11/06/2010-------------------------------------
//Rajout variables
int iTrouvePattern;
int iCpt, iCptTraite;
char tcRecherche[50];

long tlSnCie[NBR_ITEM_MAX];
char tcTemp[10];
STTRIE stTrie_Liste[NBR_ITEM_MAX];
//Fin Modif S08010AA06 le 11/06/2010-------------------------------------


	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	lErreur= 0;
	//Création et configuration du Panneau de saisie des produits

	//changement de dimension, V2.1.1 le 21/12/2009
	iHandlePanel = NewPanel (0, "Choix produit",VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,550 ,900);
	iCtrlBouton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, "    VALIDER    ",450 ,750);
	SetCtrlAttribute (iHandlePanel, iCtrlBouton, ATTR_LABEL_POINT_SIZE,17 );
	iCtrlListBox = NewCtrl (iHandlePanel, CTRL_LIST, "LISTE PRODUIT   ",50 ,50 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_HEIGHT,240 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_WIDTH,650 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_POINT_SIZE,21 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
	
	//------Modif Bouton Recherche S08010AA06 le 11/06/2010-------------------------------------
	//créé la TextBox de recherche
	iCtrlTextBox = NewCtrl (iHandlePanel, CTRL_TEXT_BOX, "RECHERCHE + entrée", 50, 760);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_WIDTH,80);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_HEIGHT,25);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
	SetActiveCtrl (iHandlePanel,iCtrlTextBox);					
 	//créé la bouton de recherche
	iCtrlButton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, "entrée pour suivant",70, 761);
	SetCtrlAttribute (iHandlePanel, iCtrlButton, ATTR_VISIBLE, 0);
	//------Fin Modif Bouton Recherche S08010AA06 le 11/06/2010-------------------------------------

	//------Modif Tri S08010AA06 le 11/06/2010-------------------------------------
 	//on créé un tableau de long ne contenant que les Sn CIE :tlSnCie -> car la fonction qsort n'agit que sur ce type de tableau
	//on créé un tableau de structure contenant :
	//- le nom du produit complet (Sn CIE, indice et nom)
	//- un int (iUsed) pour savoir si le produit a été mis dans la listBox (utile si plusieurs SN CIE indentique) 
	memset(&tlSnCie, 0, sizeof(tlSnCie));
	for(i=1;i<nProduits;i++)
	{
		CopyString (tcTemp, 0, *(pcProduits+(i-1)), 0, 9);
		Scan(tcTemp,"%s>%d",&tlSnCie[i-1]);
		Fmt(stTrie_Liste[i-1].tcNom,"%s<%s",*(pcProduits+(i-1)));
		stTrie_Liste[i-1].iUsed = 0;
	
	}
	//on trie dans l'ordre croissant le tableau de long ne contenant que les Sn CIE :tlSnCie
	qsort( tlSnCie, nProduits-1, sizeof (long), compare);
		
	
	//On parcours tlSnCie mis dans l'ordre croissant,et copie en fonction des SN CIE le nom du produit complet dans stTrie_Liste
	//puis on replace dans l'ordre stTrie_Liste en fonction de tlSnCie
	for(i=1;i<nProduits;i++)
	{
		Fmt(tcTemp,"%s<%d",tlSnCie[i-1]);
		//Recherche du produit à partir du SN CIE dans le tableau tlSnCie
		for(iCpt=1;iCpt<nProduits;iCpt++)
		{
			iTrouvePattern = FindPattern (stTrie_Liste[iCpt-1].tcNom, 0, sizeof(stTrie_Liste[iCpt-1].tcNom),tcTemp, 0, 0);
			if((iTrouvePattern !=-1)&&(stTrie_Liste[iCpt-1].iUsed ==0))
			{
				//stTrie_Liste[iCpt-1].iUsed = 1;
				iCptTraite = iCpt-1;
				break;
			}
		}
		//maintenant il faut remettre le produit selectionné dans stTrie_Liste à sa bonne place (dans l'ordre)
		//copie de la chaine dans un espace non utilisé (pour sauvegarde et permutation de produit)
		strcpy (stTrie_Liste[nProduits + 1].tcNom, stTrie_Liste[iCptTraite].tcNom );			
		//on parcours stTrie_Liste pour trouver sa bonne place, en nous aidant de iUsed. Si iUsed == 1 le produit est à la bonne place
		for(iCpt=1;iCpt<nProduits;iCpt++)
		{
			//si iUsed == 1 c'est que le produit est à sa bonne place
			if(stTrie_Liste[iCpt-1].iUsed == 0) 
			{	
				//copie du 1er produit non trié à la place du produit selectionné pour le tri
				strcpy (stTrie_Liste[iCptTraite].tcNom, stTrie_Liste[iCpt-1].tcNom );			
				stTrie_Liste[iCptTraite].iUsed = 0;
				//copie du produit selectionné pour le tri à sa bonne place (trié)
				strcpy (stTrie_Liste[iCpt-1].tcNom, stTrie_Liste[nProduits + 1].tcNom );			
				stTrie_Liste[i-1].iUsed = 1;
				break;
			}	
		}		
	}
	//------ Fin Modif Tri S08010AA06 le 11/06/2010-------------------------------------

	for(i=1;i<nProduits;i++)
	{
		InsertListItem (iHandlePanel,iCtrlListBox ,(i-1) , stTrie_Liste[i-1].tcNom,(i-1) );    
	}

	
//	GetNumListItems (iHandlePanel,iCtrlListBox ,&MonCount);

	
	//install du panneau
	InstallPopup (iHandlePanel);
// met le panneau en face avant - S08010AA05 le 24/11/2009
	DisplayPanel (iHandlePanel); 
	ProcessDrawEvents ();

	do
	{
		GetUserEvent(1, &EventPanel, &EventID);  //attente d'un evenement
	
		//------Modif Recherche S08010AA06 le 11/06/2010-------------------------------------
		if(EventID == iCtrlTextBox ||EventID == iCtrlButton)
		{

			SetCtrlAttribute (iHandlePanel, iCtrlButton, ATTR_VISIBLE, 1);
			SetActiveCtrl (iHandlePanel,iCtrlButton);					
		
			GetTextBoxLine (iHandlePanel, iCtrlTextBox, 0, tcRecherche);
			ProcessSystemEvents ();
			ProcessDrawEvents ();
			//*/
			for(i=iCpt;i<nProduits;i++)
			{
				iTrouvePattern = FindPattern (stTrie_Liste[i-1].tcNom, 0, -1, tcRecherche, 0, 0);
				if(iTrouvePattern != -1) break;
				//on revient on debut
				if((iCpt != 1) && (i == nProduits-1)) {iCpt = 1; i = 1;}
			}
			iCpt = i;
			//selectionne la ligne
			if(i != nProduits) 
			{	
				SetCtrlIndex (iHandlePanel,iCtrlListBox,iCpt-1);
				iCpt++;
			}
			else {iCpt = 1; i = 1;}
		}
		//------FIN Modif Recherche S08010AA06 le 11/06/2010-------------------------------------

	}
	while ((EventPanel== iHandlePanel) && (EventID != iCtrlBouton) && (EventID != iCtrlListBox));
	
	//retour du produit selectionné
	GetCtrlIndex (iHandlePanel,iCtrlListBox,&iIndex );
	GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, pcProduitChoisit);
	//GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, tcLabel);
	
	//Parsing de la chaine Selectionnée et repartition dans les parametres désirés.
	iBuffer = StringLength(pcProduitChoisit);

	for( iCpt1 = 0 ; iCpt1 <= iBuffer ; iCpt1 ++)
	{
		if(pcProduitChoisit[iCpt1] ==  ' ')
		if(pcProduitChoisit[iCpt1+1] ==  '-') 
		if(pcProduitChoisit[iCpt1+2] ==  ' ') 
		//if(CompareBytes(pcProduitChoisit,iCpt1,' ',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt1+1,'-',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt1+2,' ',0,1,0)==0)
		{
			break;		
		}
	}

	CopyBytes(pcCodeCIE,0,pcProduitChoisit,0,iCpt1);
	pcCodeCIE[iCpt1] = '\0';

	for( iCpt2 = iCpt1+3 ; iCpt2 <= iBuffer ; iCpt2 ++)
	{
		//if(CompareBytes(pcProduitChoisit,iCpt2,' ',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt2+1,'-',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt2+2,' ',0,1,0)==0)
		if(pcProduitChoisit[iCpt2] ==  ' ')
		if(pcProduitChoisit[iCpt2+1] ==  '-') 
		if(pcProduitChoisit[iCpt2+2] ==  ' ')  
		{
			break;		
		}
	}

	iLength = iCpt2-(iCpt1+3);
	CopyBytes(pcIndiceCIE,0,pcProduitChoisit,iCpt1+3,iLength); 
	pcIndiceCIE[iLength] = '\0'; 
	

	//Fin de l'interface Graphique
	RemovePopup(0);

	Erreur :
	DiscardPanel (iHandlePanel);
	ProcessDrawEvents ();
	
	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb lecture fichier ini");
   	}
}
/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreChoixProduit 
 *
 *      .DESCRIPTION  		: 	Affiche un panneau pour choix produit de la 
 *								nouvelle Tracabilité, Maintenant on ne scrute plus 
 *								les tags du fichier ini mais on prend un tableau de 
 *								strings en entrée.
 *								+ Ajout parametrage des messages dans le panneau pour le multilangue
 *								On peut mettre :	
 *								PanneauTitre = "Choix produit" 
 *								PanneauBtValider = "    VALIDER    "
 *								PanneauListeProduit = "LISTE PRODUIT   "
 *								PanneauRechercheCar = "RECHERCHE + entrée"
 *								PanneauBtSuivant = "entrée pour suivant"
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	20/09/2009
 *****************************************************************************/
//void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreChoixProduit(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, "Choix produit", "    VALIDER    ",      "LISTE PRODUIT   ", "RECHERCHE + entrée", "entrée pour suivant", short *errorOccurred, long *errorCode, char errorMsg[1024]) 
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreChoixProduit(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, char PanneauTitre[64], char PanneauBtValider[64], char PanneauListeProduit[64], char PanneauRechercheCar[64], char PanneauBtSuivant[64], short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
int iHandlePanel;
int EventPanel, EventID;
char tcLabel[100];
int iIndex,i,iBuffer,iCpt1,iCpt2,iLength;

IniText iHandleIni;
char *pcNomSection;
long lErreur;
int iCtrlBouton,iCtrlListBox,iCtrlTextBox,iCtrlButton; 

//Modif S08010AA06 le 11/06/2010-------------------------------------
//Rajout variables
int iTrouvePattern;
int iCpt, iCptTraite;
char tcRecherche[50];

long tlSnCie[NBR_ITEM_MAX];
char tcTemp[10];
STTRIE stTrie_Liste[NBR_ITEM_MAX];
//Fin Modif S08010AA06 le 11/06/2010-------------------------------------


	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	lErreur= 0;
	//Création et configuration du Panneau de saisie des produits

	//changement de dimension, V2.1.1 le 21/12/2009
	iHandlePanel = NewPanel (0, PanneauTitre,VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,550 ,900);
	iCtrlBouton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, PanneauBtValider,450 ,750);
	SetCtrlAttribute (iHandlePanel, iCtrlBouton, ATTR_LABEL_POINT_SIZE,17 );
	iCtrlListBox = NewCtrl (iHandlePanel, CTRL_LIST, PanneauListeProduit,50 ,50 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_HEIGHT,240 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_WIDTH,650 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_POINT_SIZE,21 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
	
	//------Modif Bouton Recherche S08010AA06 le 11/06/2010-------------------------------------
	//créé la TextBox de recherche
	iCtrlTextBox = NewCtrl (iHandlePanel, CTRL_TEXT_BOX, PanneauRechercheCar, 50, 760);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_WIDTH,80);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_HEIGHT,25);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
	SetActiveCtrl (iHandlePanel,iCtrlTextBox);					
 	//créé la bouton de recherche
	iCtrlButton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, PanneauBtSuivant,70, 761);
	SetCtrlAttribute (iHandlePanel, iCtrlButton, ATTR_VISIBLE, 0);
	//------Fin Modif Bouton Recherche S08010AA06 le 11/06/2010-------------------------------------

	//------Modif Tri S08010AA06 le 11/06/2010-------------------------------------
 	//on créé un tableau de long ne contenant que les Sn CIE :tlSnCie -> car la fonction qsort n'agit que sur ce type de tableau
	//on créé un tableau de structure contenant :
	//- le nom du produit complet (Sn CIE, indice et nom)
	//- un int (iUsed) pour savoir si le produit a été mis dans la listBox (utile si plusieurs SN CIE indentique) 
	memset(&tlSnCie, 0, sizeof(tlSnCie));
	for(i=1;i<nProduits;i++)
	{
		CopyString (tcTemp, 0, *(pcProduits+(i-1)), 0, 9);
		Scan(tcTemp,"%s>%d",&tlSnCie[i-1]);
		Fmt(stTrie_Liste[i-1].tcNom,"%s<%s",*(pcProduits+(i-1)));
		stTrie_Liste[i-1].iUsed = 0;
	
	}
	//on trie dans l'ordre croissant le tableau de long ne contenant que les Sn CIE :tlSnCie
	qsort( tlSnCie, nProduits-1, sizeof (long), compare);
		
	
	//On parcours tlSnCie mis dans l'ordre croissant,et copie en fonction des SN CIE le nom du produit complet dans stTrie_Liste
	//puis on replace dans l'ordre stTrie_Liste en fonction de tlSnCie
	for(i=1;i<nProduits;i++)
	{
		Fmt(tcTemp,"%s<%d",tlSnCie[i-1]);
		//Recherche du produit à partir du SN CIE dans le tableau tlSnCie
		for(iCpt=1;iCpt<nProduits;iCpt++)
		{
			iTrouvePattern = FindPattern (stTrie_Liste[iCpt-1].tcNom, 0, sizeof(stTrie_Liste[iCpt-1].tcNom),tcTemp, 0, 0);
			if((iTrouvePattern !=-1)&&(stTrie_Liste[iCpt-1].iUsed ==0))
			{
				//stTrie_Liste[iCpt-1].iUsed = 1;
				iCptTraite = iCpt-1;
				break;
			}
		}
		//maintenant il faut remettre le produit selectionné dans stTrie_Liste à sa bonne place (dans l'ordre)
		//copie de la chaine dans un espace non utilisé (pour sauvegarde et permutation de produit)
		strcpy (stTrie_Liste[nProduits + 1].tcNom, stTrie_Liste[iCptTraite].tcNom );			
		//on parcours stTrie_Liste pour trouver sa bonne place, en nous aidant de iUsed. Si iUsed == 1 le produit est à la bonne place
		for(iCpt=1;iCpt<nProduits;iCpt++)
		{
			//si iUsed == 1 c'est que le produit est à sa bonne place
			if(stTrie_Liste[iCpt-1].iUsed == 0) 
			{	
				//copie du 1er produit non trié à la place du produit selectionné pour le tri
				strcpy (stTrie_Liste[iCptTraite].tcNom, stTrie_Liste[iCpt-1].tcNom );			
				stTrie_Liste[iCptTraite].iUsed = 0;
				//copie du produit selectionné pour le tri à sa bonne place (trié)
				strcpy (stTrie_Liste[iCpt-1].tcNom, stTrie_Liste[nProduits + 1].tcNom );			
				stTrie_Liste[i-1].iUsed = 1;
				break;
			}	
		}		
	}
	//------ Fin Modif Tri S08010AA06 le 11/06/2010-------------------------------------

	for(i=1;i<nProduits;i++)
	{
		InsertListItem (iHandlePanel,iCtrlListBox ,(i-1) , stTrie_Liste[i-1].tcNom,(i-1) );    
	}

	
//	GetNumListItems (iHandlePanel,iCtrlListBox ,&MonCount);

	
	//install du panneau
	InstallPopup (iHandlePanel);
// met le panneau en face avant - S08010AA05 le 24/11/2009
	DisplayPanel (iHandlePanel); 
	ProcessDrawEvents ();

	do
	{
		GetUserEvent(1, &EventPanel, &EventID);  //attente d'un evenement
	
		//------Modif Recherche S08010AA06 le 11/06/2010-------------------------------------
		if(EventID == iCtrlTextBox ||EventID == iCtrlButton)
		{

			SetCtrlAttribute (iHandlePanel, iCtrlButton, ATTR_VISIBLE, 1);
			SetActiveCtrl (iHandlePanel,iCtrlButton);					
		
			GetTextBoxLine (iHandlePanel, iCtrlTextBox, 0, tcRecherche);
			ProcessSystemEvents ();
			ProcessDrawEvents ();
			//*/
			for(i=iCpt;i<nProduits;i++)
			{
				iTrouvePattern = FindPattern (stTrie_Liste[i-1].tcNom, 0, -1, tcRecherche, 0, 0);
				if(iTrouvePattern != -1) break;
				//on revient on debut
				if((iCpt != 1) && (i == nProduits-1)) {iCpt = 1; i = 1;}
			}
			iCpt = i;
			//selectionne la ligne
			if(i != nProduits) 
			{	
				SetCtrlIndex (iHandlePanel,iCtrlListBox,iCpt-1);
				iCpt++;
			}
			else {iCpt = 1; i = 1;}
		}
		//------FIN Modif Recherche S08010AA06 le 11/06/2010-------------------------------------

	}
	while ((EventPanel== iHandlePanel) && (EventID != iCtrlBouton) && (EventID != iCtrlListBox));
	
	//retour du produit selectionné
	GetCtrlIndex (iHandlePanel,iCtrlListBox,&iIndex );
	GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, pcProduitChoisit);
	//GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, tcLabel);
	
	//Parsing de la chaine Selectionnée et repartition dans les parametres désirés.
	iBuffer = StringLength(pcProduitChoisit);

	for( iCpt1 = 0 ; iCpt1 <= iBuffer ; iCpt1 ++)
	{
		if(pcProduitChoisit[iCpt1] ==  ' ')
		if(pcProduitChoisit[iCpt1+1] ==  '-') 
		if(pcProduitChoisit[iCpt1+2] ==  ' ') 
		//if(CompareBytes(pcProduitChoisit,iCpt1,' ',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt1+1,'-',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt1+2,' ',0,1,0)==0)
		{
			break;		
		}
	}

	CopyBytes(pcCodeCIE,0,pcProduitChoisit,0,iCpt1);
	pcCodeCIE[iCpt1] = '\0';

	for( iCpt2 = iCpt1+3 ; iCpt2 <= iBuffer ; iCpt2 ++)
	{
		//if(CompareBytes(pcProduitChoisit,iCpt2,' ',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt2+1,'-',0,1,0)==0)
		//if(CompareBytes(pcProduitChoisit,iCpt2+2,' ',0,1,0)==0)
		if(pcProduitChoisit[iCpt2] ==  ' ')
		if(pcProduitChoisit[iCpt2+1] ==  '-') 
		if(pcProduitChoisit[iCpt2+2] ==  ' ')  
		{
			break;		
		}
	}

	iLength = iCpt2-(iCpt1+3);
	CopyBytes(pcIndiceCIE,0,pcProduitChoisit,iCpt1+3,iLength); 
	pcIndiceCIE[iLength] = '\0'; 
	

	//Fin de l'interface Graphique
	RemovePopup(0);

	Erreur :
	DiscardPanel (iHandlePanel);
	ProcessDrawEvents ();
	
	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb lecture fichier ini");
   	}
}




/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreChoixProduitComplet 
 *
 *      .DESCRIPTION  		: 	Affiche un panneau pour choix produit de la 
 *								nouvelle Tracabilité, Maintenant on ne scrute plus 
 *								les tags du fichier ini mais on prend un tableau de 
 *								strings en entrée.
 *								Ajout recuperation CodeSFIN et IndiceSFIN 
 *								+ Ajout parametrage des messages dans le panneau pour le multilangue
 *								On peut mettre :	
 *								PanneauTitre = "Choix produit" 
 *								PanneauBtValider = "    VALIDER    "
 *								PanneauListeProduit = "LISTE PRODUIT   "
 *								PanneauRechercheCar = "RECHERCHE + entrée"
 *								PanneauBtSuivant = "entrée pour suivant"
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	29/03/2011
 *****************************************************************************/
//void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreChoixProduitComplet(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcIndiceCIE, "Choix produit", "    VALIDER    ",      "LISTE PRODUIT   ", "RECHERCHE + entrée", "entrée pour suivant", short *errorOccurred, long *errorCode, char errorMsg[1024]) 
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreChoixProduitComplet(int nProduits, char *pcProduits[],char *pcProduitChoisit,char *pcCodeCIE,char *pcCodeSFIN,char *pcIndiceCIE,char *pcIndiceSFIN, char PanneauTitre[64], char PanneauBtValider[64], char PanneauListeProduit[64], char PanneauRechercheCar[64], char PanneauBtSuivant[64], short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
int iHandlePanel;
int EventPanel, EventID;
char tcLabel[100];
int iIndex,i,iBuffer,iCpt1,iCpt2,iLength,iIndexCodeCIE,iIndexIndiceCIE,iIndexLabelCIE,iIndexCodeSFIN,iIndexIndiceSFIN,iIndexLabelSFIN;

IniText iHandleIni;
char *pcNomSection;
long lErreur;
int iCtrlBouton,iCtrlListBox,iCtrlTextBox,iCtrlButton; 


int iTrouvePattern;
int iCpt, iCptTraite;
char tcRecherche[50];

long tlSnCie[NBR_ITEM_MAX];
char tcTemp[10];
STTRIE stTrie_Liste[NBR_ITEM_MAX];




	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	lErreur= 0;
	//Création et configuration du Panneau de saisie des produits

	
	iHandlePanel = NewPanel (0, PanneauTitre,VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,550 ,1000);
	iCtrlBouton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, PanneauBtValider,450 ,865);
	SetCtrlAttribute (iHandlePanel, iCtrlBouton, ATTR_LABEL_POINT_SIZE,17 );
	iCtrlListBox = NewCtrl (iHandlePanel, CTRL_LIST, PanneauListeProduit,50 ,30 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_HEIGHT,380 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_WIDTH,820 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_POINT_SIZE,14 );
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_BOLD, 1);
	SetCtrlAttribute (iHandlePanel, iCtrlListBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
	
	
	//créé la TextBox de recherche
	iCtrlTextBox = NewCtrl (iHandlePanel, CTRL_TEXT_BOX, PanneauRechercheCar, 50, 880);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_WIDTH,80);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_HEIGHT,25);
	SetCtrlAttribute (iHandlePanel, iCtrlTextBox, ATTR_TEXT_BGCOLOR,0x00CCFFFF);
	SetActiveCtrl (iHandlePanel,iCtrlTextBox);					
 	//créé la bouton de recherche
	iCtrlButton = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, PanneauBtSuivant,70, 761);
	SetCtrlAttribute (iHandlePanel, iCtrlButton, ATTR_VISIBLE, 0);
	
 	//on créé un tableau de long ne contenant que les Sn CIE :tlSnCie -> car la fonction qsort n'agit que sur ce type de tableau
	//on créé un tableau de structure contenant :
	//- le nom du produit complet (Sn CIE, indice et nom)
	//- un int (iUsed) pour savoir si le produit a été mis dans la listBox (utile si plusieurs SN CIE indentique) 
	memset(&tlSnCie, 0, sizeof(tlSnCie));
	for(i=1;i<nProduits;i++)
	{
		CopyString (tcTemp, 0, *(pcProduits+(i-1)), 0, 9);
		Scan(tcTemp,"%s>%d",&tlSnCie[i-1]);
		Fmt(stTrie_Liste[i-1].tcNom,"%s<%s",*(pcProduits+(i-1)));
		stTrie_Liste[i-1].iUsed = 0;
	
	}
	//on trie dans l'ordre croissant le tableau de long ne contenant que les Sn CIE :tlSnCie
	qsort( tlSnCie, nProduits-1, sizeof (long), compare);
		
	
	//On parcours tlSnCie mis dans l'ordre croissant,et copie en fonction des SN CIE le nom du produit complet dans stTrie_Liste
	//puis on replace dans l'ordre stTrie_Liste en fonction de tlSnCie
	for(i=1;i<nProduits;i++)
	{
		Fmt(tcTemp,"%s<%d",tlSnCie[i-1]);
		//Recherche du produit à partir du SN CIE dans le tableau tlSnCie
		for(iCpt=1;iCpt<nProduits;iCpt++)
		{
			iTrouvePattern = FindPattern (stTrie_Liste[iCpt-1].tcNom, 0, sizeof(stTrie_Liste[iCpt-1].tcNom),tcTemp, 0, 0);
			if((iTrouvePattern !=-1)&&(stTrie_Liste[iCpt-1].iUsed ==0))
			{
				//stTrie_Liste[iCpt-1].iUsed = 1;
				iCptTraite = iCpt-1;
				break;
			}
		}
		//maintenant il faut remettre le produit selectionné dans stTrie_Liste à sa bonne place (dans l'ordre)
		//copie de la chaine dans un espace non utilisé (pour sauvegarde et permutation de produit)
		strcpy (stTrie_Liste[nProduits + 1].tcNom, stTrie_Liste[iCptTraite].tcNom );			
		//on parcours stTrie_Liste pour trouver sa bonne place, en nous aidant de iUsed. Si iUsed == 1 le produit est à la bonne place
		for(iCpt=1;iCpt<nProduits;iCpt++)
		{
			//si iUsed == 1 c'est que le produit est à sa bonne place
			if(stTrie_Liste[iCpt-1].iUsed == 0) 
			{	
				//copie du 1er produit non trié à la place du produit selectionné pour le tri
				strcpy (stTrie_Liste[iCptTraite].tcNom, stTrie_Liste[iCpt-1].tcNom );			
				stTrie_Liste[iCptTraite].iUsed = 0;
				//copie du produit selectionné pour le tri à sa bonne place (trié)
				strcpy (stTrie_Liste[iCpt-1].tcNom, stTrie_Liste[nProduits + 1].tcNom );			
				stTrie_Liste[i-1].iUsed = 1;
				break;
			}	
		}		
	}


	for(i=1;i<nProduits;i++)
	{
		InsertListItem (iHandlePanel,iCtrlListBox ,(i-1) , stTrie_Liste[i-1].tcNom,(i-1) );    
	}

	
//	GetNumListItems (iHandlePanel,iCtrlListBox ,&MonCount);

	
	//install du panneau
	InstallPopup (iHandlePanel);
// met le panneau en face avant
	DisplayPanel (iHandlePanel); 
	ProcessDrawEvents ();

	do
	{
		GetUserEvent(1, &EventPanel, &EventID);  //attente d'un evenement
	
		
		if(EventID == iCtrlTextBox ||EventID == iCtrlButton)
		{

			SetCtrlAttribute (iHandlePanel, iCtrlButton, ATTR_VISIBLE, 1);
			SetActiveCtrl (iHandlePanel,iCtrlButton);					
		
			GetTextBoxLine (iHandlePanel, iCtrlTextBox, 0, tcRecherche);
			ProcessSystemEvents ();
			ProcessDrawEvents ();
			//*/
			for(i=iCpt;i<nProduits;i++)
			{
				iTrouvePattern = FindPattern (stTrie_Liste[i-1].tcNom, 0, -1, tcRecherche, 0, 0);
				if(iTrouvePattern != -1) break;
				//on revient on debut
				if((iCpt != 1) && (i == nProduits-1)) {iCpt = 1; i = 1;}
			}
			iCpt = i;
			//selectionne la ligne
			if(i != nProduits) 
			{	
				SetCtrlIndex (iHandlePanel,iCtrlListBox,iCpt-1);
				iCpt++;
			}
			else {iCpt = 1; i = 1;}
		}
	

	}
	while ((EventPanel== iHandlePanel) && (EventID != iCtrlBouton) && (EventID != iCtrlListBox));
	
	//retour du produit selectionné
	GetCtrlIndex (iHandlePanel,iCtrlListBox,&iIndex );
	GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, pcProduitChoisit);
	//GetLabelFromIndex (iHandlePanel,iCtrlListBox,iIndex, tcLabel);
	
	//Parsing de la chaine Selectionnée et repartition dans les parametres désirés.
	
	iIndexCodeCIE = FindPattern (pcProduitChoisit,0 ,strlen(pcProduitChoisit) , " - ", 0, 0);	
	CopyBytes(pcCodeCIE,0,pcProduitChoisit,0,iIndexCodeCIE);
	pcCodeCIE[iIndexCodeCIE] = '\0';
	
	iIndexIndiceCIE = FindPattern (pcProduitChoisit,(iIndexCodeCIE + 3) ,strlen(pcProduitChoisit) - (iIndexCodeCIE + 3) , " - ", 0, 0);	
	CopyBytes(pcIndiceCIE,0,pcProduitChoisit,(iIndexCodeCIE + 3), iIndexIndiceCIE - (iIndexCodeCIE + 3));
	pcIndiceCIE[iIndexIndiceCIE - (iIndexCodeCIE + 3)] = '\0';
	
	iIndexLabelCIE = FindPattern (pcProduitChoisit,(iIndexIndiceCIE + 3) ,strlen(pcProduitChoisit)- (iIndexIndiceCIE + 3) , " - ", 0, 0);	
	
	iIndexCodeSFIN = FindPattern (pcProduitChoisit, (iIndexLabelCIE + 3) ,strlen(pcProduitChoisit) -  (iIndexLabelCIE + 3) , " - ", 0, 0);	
	CopyBytes(pcCodeSFIN,0,pcProduitChoisit,(iIndexLabelCIE + 3) ,iIndexCodeSFIN - (iIndexLabelCIE + 3));
	pcCodeSFIN[iIndexCodeSFIN - (iIndexLabelCIE + 3)] = '\0';
	
	iIndexIndiceSFIN = FindPattern (pcProduitChoisit,(iIndexCodeSFIN + 3) ,strlen(pcProduitChoisit) - (iIndexCodeSFIN + 3) , " - ", 0, 0);	
	CopyBytes(pcIndiceSFIN,0,pcProduitChoisit,(iIndexCodeSFIN + 3),iIndexIndiceSFIN - (iIndexCodeSFIN + 3));
	pcIndiceSFIN[iIndexIndiceSFIN - (iIndexCodeSFIN + 3)] = '\0';
	
	iIndexLabelSFIN = FindPattern (pcProduitChoisit,(iIndexIndiceSFIN + 3) ,strlen(pcProduitChoisit) - (iIndexIndiceSFIN + 3) , " - ", 0, 0);	

	
	//Fin de l'interface Graphique
	RemovePopup(0);

	Erreur :
	DiscardPanel (iHandlePanel);
	ProcessDrawEvents ();
	
	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb lecture fichier ini");
   	}
}










/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreInitBancOuverture 
 *
 *      .DESCRIPTION  		: 	Ouvre un panneau pour l'initialisation du banc
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	taille_1_2_3 : la taille du panneau (petite, moyenne, grande)
 *								titre : le titre du panneau
 *								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:   Le panel est ouvert dans un autre thread
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancOuverture(int taille_1_2_3, char *titre, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	int threadId, mainThreadId;
	int handleTSQ = 0;
	int cmtStatus;
	int uirStatus;
	int error = 0;
	int panelHandle = 0;
	ERRORINFO errorInfo;
	ErrMsg errMsg = {'\0'};

	Quitter = FALSE;
	
	switch (taille_1_2_3)
	{
		case PETIT:
			Hauteur	= 300;		
			Largeur	= 530;
			break;
		case GRAND:
			Hauteur	= 800;		
			Largeur	= 1180;
			break;
		default:
			Hauteur	= 450;		
			Largeur	= 790;
			break;
	}
				//threadId = CmtGetCurrentThreadID ();
				//mainThreadId = CmtGetMainThreadID ();
				//printf("\nmainThreadId = %d\tthreadId = %d\n", mainThreadId, threadId);
	
	// Thread d'affichage du panneau
	tsErrChk (cmtStatus = CmtNewTSQ (1, sizeof(int), 0, &handleTSQ));
	tsErrChk (cmtStatus = CmtScheduleThreadPoolFunction (DEFAULT_THREAD_POOL_HANDLE, Utilitaire_MAIN_CreationPanel, &handleTSQ, &ThreadFonctionId));

	// Lecture du handle de l'uir, timeout de 5s
	tsErrChk (cmtStatus = CmtReadTSQData (handleTSQ, &panelHandle, 1, 5000, 0));
	
	if(panelHandle == 0)
	{
		error = -1;
		strcpy(errMsg, "Impossible d'afficher le panneau d'initialisation du testeur\n");
	}
	else
		tsErrChk (uirStatus = SetCtrlVal (panelHandle, HandleTitre, titre));
		
Error:  
	if (handleTSQ != 0)
		CmtDiscardTSQ (handleTSQ);
	if (error < 0)
    {
		*errorOccurred = TRUE;
	    *errorCode = error;
	    strcpy(errorMsg, errMsg);
		if (cmtStatus < 0)
			CmtGetErrorMessage (cmtStatus, errorMsg);
		if (uirStatus != 0)
	   		strcpy(errorMsg, GetUILErrorString (uirStatus));
    }
	#ifdef _CVI_DEBUG_ 
	CheckDynamicMemory("Utilitaire_MAIN_FenetreInitBancOuverture")
	#endif
	
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_CreationPanel 
 *
 *      .DESCRIPTION  		: 	crée un panneau pour l'initialisation du banc
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	
 *								
 *								
 *
 *      .SORTIES      		:   0
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2008
 *****************************************************************************/
int Utilitaire_MAIN_CreationPanel(void *functionData) 
{
	int threadId, mainThreadId;
	int status;
	int eventPanel, eventID;
	int *handleTsq;
	long erreur = 0;
	char errMsg[1024] = {"\0"};
	int quitter = FALSE;
	HWND handleWindows = 0;
	
	// récupération du handle pour la file de message TSQ
	handleTsq = calloc (1, sizeof(int));
	memcpy (handleTsq, functionData, sizeof(int));
	
	//Création du Panneau
	PanelHandle = NewPanel (0, "Initialisation du banc de test",VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,Hauteur ,Largeur);
				//threadId = CmtGetCurrentThreadID ();
				//mainThreadId = CmtGetMainThreadID ();
				//printf("mainThreadId = %d\tthreadId = %d\tPanelHandle = %d\n", mainThreadId, threadId, PanelHandle);
	HandleTitre = NewCtrl (PanelHandle, CTRL_STRING, "", 0.04*Hauteur, 0.05*Largeur);
	HandleCtrlListBox = NewCtrl (PanelHandle, CTRL_LIST, "", 0.19*Hauteur, 0.05*Largeur);
	HandleCtrlBouton = NewCtrl (PanelHandle, CTRL_SQUARE_COMMAND_BUTTON, "    Continuer    ", 0.88*Hauteur, 0.35*Largeur);
	
	//Configuration du Panneau
	SetPanelAttribute (PanelHandle, ATTR_BACKCOLOR, 0xccffff);
	
	SetCtrlAttribute (PanelHandle, HandleTitre, ATTR_WIDTH, (int) (0.90*Largeur));
	SetCtrlAttribute (PanelHandle, HandleTitre, ATTR_TEXT_POINT_SIZE, RoundRealToNearestInteger (0.07*Hauteur));
	SetCtrlAttribute (PanelHandle, HandleTitre, ATTR_TEXT_BOLD, 1);
	SetCtrlAttribute (PanelHandle, HandleTitre, ATTR_TEXT_JUSTIFY,  VAL_CENTER_JUSTIFIED);
	SetCtrlAttribute (PanelHandle, HandleTitre, ATTR_TEXT_BGCOLOR, 0x00cccc);
	SetCtrlAttribute (PanelHandle, HandleTitre, ATTR_CTRL_MODE, VAL_INDICATOR);
	
	SetCtrlAttribute (PanelHandle, HandleCtrlListBox, ATTR_WIDTH, (int) (0.90*Largeur));
	SetCtrlAttribute (PanelHandle, HandleCtrlListBox, ATTR_TEXT_POINT_SIZE, RoundRealToNearestInteger (0.053*Hauteur-0.5));
	SetCtrlAttribute (PanelHandle, HandleCtrlListBox, ATTR_VISIBLE_LINES, 10);
	SetCtrlAttribute (PanelHandle, HandleCtrlListBox, ATTR_TEXT_BOLD, 1);
	SetCtrlAttribute (PanelHandle, HandleCtrlListBox, ATTR_TEXT_BGCOLOR, 0x006699);
	SetCtrlAttribute (PanelHandle, HandleCtrlListBox, ATTR_TEXT_COLOR, 0x00ffff);

	SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_HEIGHT, (int) (0.03*Hauteur));
	SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_WIDTH, (int) (0.29*Largeur));
	SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_LABEL_POINT_SIZE, RoundRealToNearestInteger (0.05*Hauteur));
	SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_LABEL_BOLD, 1);
	SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_CMD_BUTTON_COLOR, 0xff3300);
	SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_LABEL_COLOR, 0xffff00);
	SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_DIMMED, 1); 

	//Passage de l'identifiant du panneau à la fonction d'ouverture
	CmtWriteTSQData (*handleTsq, &PanelHandle, 1, TSQ_INFINITE_TIMEOUT, NULL);
	free(handleTsq);
	
	//install du panneau
	//commentaire 27/11
/*	GetPanelAttribute (PanelHandle, ATTR_SYSTEM_WINDOW_HANDLE, &handleWindows);
	SetFocus(handleWindows);
*///	SetPanelAttribute (PanelHandle, ATTR_FLOATING, VAL_FLOAT_APP_ACTIVE);
	InstallPopup (PanelHandle);
// met le panneau en face avant - S08010AA05 le 24/11/2009
	DisplayPanel (PanelHandle); 
	ProcessDrawEvents ();
	
	while(1)
	{
		status = GetUserEvent(0, &eventPanel, &eventID);  //attente d'un evenement
		Delay(0.2);
		if ((eventPanel == PanelHandle) && (eventID == HandleCtrlBouton) || (Quitter == TRUE))
			break;
	}
	
	RemovePopup(0);
	DiscardPanel (PanelHandle);
	#ifdef _CVI_DEBUG_ 
	printf("INIT TESTEUR : Fin du thread d'affichage\n");
	CheckDynamicMemory("Utilitaire_MAIN_CreationPanel")
	#endif
	return 0;
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreInitBancAjouteLigne 
 *
 *      .DESCRIPTION  		: 	Ajout d'une ligne dans le panneau d'initialisation
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	texte : contenu de la ligne à rajouter
 *								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancAjouteLigne(char *texte, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	int uirStatus;
	int error = 0;
	ERRORINFO errorInfo;
	ErrMsg errMsg = {'\0'};
	
	tsErrChk (uirStatus = InsertListItem (PanelHandle, HandleCtrlListBox, -1, texte, 0));
	ProcessDrawEvents ();
	
Error :
	if (error != 0)
   	{
   		*errorOccurred = TRUE;
		*errorCode = error;
		sprintf (errorMsg, errMsg);
		if (uirStatus != 0)
	   		strcpy(errorMsg, GetUILErrorString (uirStatus));
   	}
	#ifdef _CVI_DEBUG_ 
	CheckDynamicMemory("Utilitaire_MAIN_FenetreInitBancAjouteLigne")
	#endif
	
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreInitBancSelectionPremier 
 *
 *      .DESCRIPTION  		: 	Selectionne la 1ere ligne dans le panneau d'initialisation
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancSelectionPremier(short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	int uirStatus;
	int error = 0;
	ERRORINFO errorInfo;
	ErrMsg errMsg = {'\0'};
	
	tsErrChk (uirStatus = SetCtrlIndex (PanelHandle, HandleCtrlListBox, 0));
	ProcessDrawEvents ();
	
Error :
	if (error != 0)
   	{
   		*errorOccurred = TRUE;
		*errorCode = error;
		sprintf (errorMsg, errMsg);
		if (uirStatus != 0)
	 		strcpy(errorMsg, GetUILErrorString (uirStatus));
   	}
	#ifdef _CVI_DEBUG_ 
	CheckDynamicMemory("Utilitaire_MAIN_FenetreInitBancSelectionPremier")
	#endif
	
}
/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreInitBancSelectionSuivant 
 *
 *      .DESCRIPTION  		: 	Selectionne la ligne suivante dans le panneau d'initialisation
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancSelectionSuivant(short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	int uirStatus;
	int position;
	int max;
	int error = 0;
	ERRORINFO errorInfo;
	ErrMsg errMsg = {'\0'};
	
	tsErrChk (uirStatus = GetCtrlIndex (PanelHandle, HandleCtrlListBox, &position));
	tsErrChk (uirStatus = GetNumListItems (PanelHandle, HandleCtrlListBox, &max));
	if (position < (max-1))
	{
		tsErrChk (uirStatus = SetCtrlIndex (PanelHandle, HandleCtrlListBox, position + 1));
		ProcessDrawEvents ();
	}
	
Error :
	if (error != 0)
   	{
   		*errorOccurred = TRUE;
		*errorCode = error;
		sprintf (errorMsg, errMsg);
		if (uirStatus != 0)
	 		strcpy(errorMsg, GetUILErrorString (uirStatus));
   	}
	#ifdef _CVI_DEBUG_ 
	CheckDynamicMemory("Utilitaire_MAIN_FenetreInitBancSelectionSuivant")
	#endif
	
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreInitBancEtatLigne 
 *
 *      .DESCRIPTION  		: 	Ajout d'une ligne dans le panneau d'initialisation
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	etat : 0=bon, 1=mauvais, 2=en cours
 *								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancEtatLigne(int etat_0_1_2, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	int nbActiveThread;
	int uirStatus;
	int position;
	int error = 0;
	int cmtStatus;
	char ligne[200];
	char sPosition[50];
	ERRORINFO errorInfo;
	ErrMsg errMsg = {'\0'};
	
	tsErrChk (uirStatus = GetCtrlIndex (PanelHandle, HandleCtrlListBox, &position));
	tsErrChk (uirStatus = GetLabelFromIndex (PanelHandle, HandleCtrlListBox, position, ligne));		
	sprintf(sPosition, "\033p%d ", RoundRealToNearestInteger (0.72*Largeur) );
	strcat(ligne, sPosition);
	switch(etat_0_1_2)
	{
		case BON :	
			strcat(ligne,"\033fg00FF00 OK");
			break;
		case MAUVAIS :   
			strcat(ligne,"\033fgFF0000 Défaut");
			break;
		case ENCOURS :	 
			strcat(ligne,"\033fg0000CF En cours");
			break;
	}
	tsErrChk (uirStatus = ReplaceListItem (PanelHandle, HandleCtrlListBox, position, ligne, 0));
	tsErrChk (uirStatus = ProcessDrawEvents ()); 
	
	if (etat_0_1_2 == MAUVAIS)
	{
		DisplayPanel (PanelHandle); // met le panneau en face avant - S08010AA05 le 24/11/2009
		tsErrChk (uirStatus = SetCtrlAttribute (PanelHandle, HandleCtrlBouton, ATTR_DIMMED, 0)); 
		do		//on attend que l'utilisateur clique sur le bouton continuer => fermeture du panneau => fermeture du thread
		{
			tsErrChk (cmtStatus = CmtGetThreadPoolAttribute (DEFAULT_THREAD_POOL_HANDLE, ATTR_TP_NUM_ACTIVE_THREADS, &nbActiveThread));
			Delay(0.2);
		}while(nbActiveThread != 0);
	}
	
Error :
	if (error != 0)
   	{
   		*errorOccurred = TRUE;
		*errorCode = error;
		sprintf (errorMsg, errMsg);
		if (cmtStatus < 0)
			CmtGetErrorMessage (cmtStatus, errorMsg);
		if (uirStatus != 0)
	 		strcpy(errorMsg, GetUILErrorString (uirStatus));
   	}
	#ifdef _CVI_DEBUG_ 
	CheckDynamicMemory("Utilitaire_MAIN_FenetreInitBancEtatLigne")
	#endif
	
	
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_FenetreInitBancFermeture 
 *
 *      .DESCRIPTION  		: 	Fermeture du panneau d'initialisation
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2008
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_FenetreInitBancFermeture(short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
	int error = 0;
	int cmtStatus;
	ERRORINFO errorInfo;
	ErrMsg errMsg = {'\0'};
	
	// La commande Quitter est positionnée 
	// Il faut attendre qu'elle soit prise en compte par le thread "Utilitaire_MAIN_CreationPanel"
	// avant de rendre la main
	Quitter = TRUE;
	#ifdef _CVI_DEBUG_ 
	printf("INIT TESTEUR : Fermeture du panneau demandée\n");
	#endif
	tsErrChk (cmtStatus = CmtWaitForThreadPoolFunctionCompletion (DEFAULT_THREAD_POOL_HANDLE, ThreadFonctionId, OPT_TP_PROCESS_EVENTS_WHILE_WAITING));
	tsErrChk (cmtStatus = CmtReleaseThreadPoolFunctionID  (DEFAULT_THREAD_POOL_HANDLE, ThreadFonctionId));
	#ifdef _CVI_DEBUG_ 
	printf("INIT TESTEUR : Fermeture du panneau effectuée (fin du thread)\n");
	#endif
Error :
	if (error != 0)
   	{
   		*errorOccurred = TRUE;
		*errorCode = error;
		sprintf (errorMsg, errMsg);
		if (cmtStatus < 0)
			CmtGetErrorMessage (cmtStatus, errorMsg);
   	}
	#ifdef _CVI_DEBUG_ 
	CheckDynamicMemory("Utilitaire_MAIN_FenetreInitBancFermeture")
	#endif
	
}


/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_Fichier_OuvreEcritFermeTexte 
 *
 *      .DESCRIPTION  		: 	Ouverture, ecriture d'une chaine et fermeture d'un fichier Texte
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  Si Append_1 =1, on ecrit à la suite, sinon on ecrase les données
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2009
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_Fichier_OuvreEcritFermeTexte (char *tcNomFichier, char *ChaineAEcrire, int Append_1, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
long erreur = 0;
char messageErreur[1024]="";
FILE *hFichier;
size_t ElementEcrit;

	SetBreakOnLibraryErrors (0);
	//si Append_1 ==1 on ajoute au fichier, sinon on écrase tout
	if(Append_1 == 1) hFichier = fopen(tcNomFichier, "a");
	else hFichier = fopen(tcNomFichier, "w");
	if (hFichier !=NULL)
	{	
		size_t ElementEcrit;
		ElementEcrit = fwrite (ChaineAEcrire, sizeof(char),strlen(ChaineAEcrire), hFichier);
		fclose (hFichier);
	}	
	else
	{
		erreur = -1;
		strcpy(messageErreur, "Problème à l'ouverture du fichier\n");
	}	
	SetBreakOnLibraryErrors (1);

	
Erreur :
	
	if (erreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = erreur;
		sprintf (errorMsg, messageErreur);
   	}
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_Fichier_OuvreLitFermeTexte 
 *
 *      .DESCRIPTION  		: 	Ouverture, Lecture d'une chaine et fermeture d'un fichier Texte
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:   iSetPosFichier : position de lecture dans le fichier
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	01/12/2009
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_Fichier_OuvreLitFermeTexte (char *tcNomFichier, char *Chaine, int iTailleChaine, int *piTailleLu, int iSetPosFichier, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
long erreur = 0;
char messageErreur[1024]="";
FILE *hFichier;
fpos_t fpPositionFile;

	SetBreakOnLibraryErrors (0);

	hFichier = fopen(tcNomFichier, "r");
	if (hFichier !=NULL)
	{	
		fpPositionFile._offset = iSetPosFichier;
		fsetpos (hFichier, &fpPositionFile);
 		memset(Chaine, 0, iTailleChaine);

		*piTailleLu = fread(Chaine, sizeof(char), iTailleChaine, hFichier);
	
		fclose (hFichier);
	}
	else
	{
		erreur = -1;
		strcpy(messageErreur, "Problème à l'ouverture du fichier\n");
	}	
	SetBreakOnLibraryErrors (1);

Erreur :
	
	if (erreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = erreur;
		sprintf (errorMsg, messageErreur);
   	}
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_TextePressePapierCTRLV 
 *
 *      .DESCRIPTION  		: 	Simule un CTRL-V de pcTexteAColler 
 *								pcTexteAColler est envoyé dans le presse papier,
 *								puis on simule un CTRL-V, pour coller le texte
 *
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	pcTexteAColler : Texte à coller
 * 								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:   
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	28/01/2011
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_TextePressePapierCTRLV (char *pcTexteAColler, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
long erreur = 0;
char messageErreur[1024]="";

HANDLE hGlobal;
char *pcPointeurTexte;


	//Copie le texte dans le pressepapier
	hGlobal = GlobalAlloc(GHND | GMEM_SHARE, strlen(pcTexteAColler)+1);	   // (GHND =(0x0002|0x0040)| GMEM_SHARE=0x2000) = 8258
	pcPointeurTexte = (char *)GlobalLock(hGlobal); 
	strcpy(pcPointeurTexte, pcTexteAColler);
	GlobalUnlock(hGlobal); 
	OpenClipboard(NULL);
	EmptyClipboard();
	SetClipboardData(CF_TEXT, hGlobal);
	CloseClipboard();
	//on colle le contenu du pressepapier
	keybd_event(17, 0, 0, 0);				 //Appui CTRL
	keybd_event(86, 0, 0, 0);				 //Appui V

	keybd_event(17, 0, KEYEVENTF_KEYUP, 0); //Relache CTRL
	keybd_event(86, 0, KEYEVENTF_KEYUP, 0); //Relache V


Erreur :
	
	if (erreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = erreur;
		sprintf (errorMsg, messageErreur);
   	}
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_PanneauQuelconque_Install 
 *
 *      .DESCRIPTION  		: 	Affiche un panneau qui comporte 2 messages et un bouton
 *								- Pour utiliser ceci, il faut lancer Utilitaire_MAIN_PanneauQuelconque_Install()
 *								- On peut passer changer le message principal (le texte) sur le panneau en cours d'execution, avec Utilitaire_MAIN_PanneauQuelconque_PasseMes()
 *								- Pour fermer le panneau, lancer Utilitaire_MAIN_PanneauQuelconque_Remove()
 *								- Pour acquerir les evenements (appui sur le bouton du panneau) on peut utiliser Utilitaire_MAIN_PanneauQuelconque_GetUserEvent(),
 *									si on n'utilise pas Utilitaire_MAIN_PanneauQuelconque_PasseMes() 
 *								voir exemple dans *.seq
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	int *iHandlePanel: Pointeur du Panneau
 * 								char tcTitrePanel[32] : Titre du panneau
 *								int iPanelHeight :		Hauteur du panneau
 *								int iPanelWidth  :		Largeur du panneau
 *								int iCouleurPanel:		Couleur du panneau
 *								char tcTitreBouton[32] :Titre du bouton  (Bouton en bas de la fenêtre)
 *								int *iHdleCtrlMessagePrincipal : Handle du controle du Message principal (au milieu de la fenetre)
 *								char tcMessagePrincipal[64] :	 Message principal (Au milieu de la fenêtre) 
 * 								int iTaillePoliceMesPrincipal : Taille de la police du message principal 
 *								char tcMessageSecond[64]	:	 Message secondaire (En haut de la fenêtre)
 * 								int iTaillePoliceMesSecond	  : Taille de la police du message secondaire
 * 								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	20/09/2011
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_Install(int *iHandlePanel, char tcTitrePanel[32], int iPanelHeight, int iPanelWidth, int iCouleurPanel, char tcTitreBouton[32], int *iHdleCtrlMessagePrincipal, char tcMessagePrincipal[64], int iTaillePoliceMesPrincipal, char tcMessageSecond[64], int iTaillePoliceMesSecond, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
long lErreur;
int iCtrlBouton, iBoutonWidth, iTextMesWidth, iBoutonTaillePolice, iCtrlTextMesSecond;


	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	lErreur= 0;
	
	//volatile variable pour quitter le panneau
	PanneauQuelconqueQuitter = 0;

	//Création Panneau ======================================================================================================
	//iPanelHeight = 350; iPanelWidth = 500;
	*iHandlePanel = NewPanel (0, tcTitrePanel ,VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,iPanelHeight ,iPanelWidth);
	SetPanelAttribute (*iHandlePanel, ATTR_BACKCOLOR, iCouleurPanel);
	//SetPanelAttribute (*iHandlePanel, ATTR_BACKCOLOR, 0xECFC8F);
	
	//Création Bouton à 80% du bas du panel et à la moitié droite =========================================== 
	if (strlen(tcTitreBouton) != 0)
	{
		iBoutonWidth = 150;
		iCtrlBouton = NewCtrl (*iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, tcTitreBouton, (iPanelHeight*80)/100 ,((iPanelWidth/2)-(iBoutonWidth/2)));
		SetCtrlAttribute (*iHandlePanel, iCtrlBouton, ATTR_LABEL_POINT_SIZE,17 );
		SetCtrlAttribute (*iHandlePanel, iCtrlBouton, ATTR_WIDTH, iBoutonWidth);
	}
	//Création TexteMessagePrincipal à 40% du bas du panel==============================================================================
//	iTaillePoliceMesPrincipal = 40;
	*iHdleCtrlMessagePrincipal = NewCtrl (*iHandlePanel, CTRL_TEXT_MSG, tcMessagePrincipal, (iPanelHeight*40)/100, ((iPanelWidth/2)-(strlen(tcMessagePrincipal)*(iTaillePoliceMesPrincipal/2)/2)));
	SetCtrlAttribute (*iHandlePanel, *iHdleCtrlMessagePrincipal, ATTR_TEXT_POINT_SIZE,iTaillePoliceMesPrincipal);
	GetCtrlAttribute (*iHandlePanel, *iHdleCtrlMessagePrincipal, ATTR_WIDTH,&iTextMesWidth);
	SetCtrlAttribute (*iHandlePanel, *iHdleCtrlMessagePrincipal, ATTR_LEFT,((iPanelWidth/2)-(iTextMesWidth/2)));
	
	//Création TexteMessageSecondaire à 15% du bas du panel==============================================================================
//	iTaillePoliceMesSecond = 20;
	iCtrlTextMesSecond = NewCtrl (*iHandlePanel, CTRL_TEXT_MSG, tcMessageSecond, (iPanelHeight*15)/100, ((iPanelWidth/2)-(strlen(tcMessagePrincipal)*(iTaillePoliceMesSecond/2)/2)));
	SetCtrlAttribute (*iHandlePanel, iCtrlTextMesSecond, ATTR_TEXT_POINT_SIZE,iTaillePoliceMesSecond);
	GetCtrlAttribute (*iHandlePanel, iCtrlTextMesSecond, ATTR_WIDTH,&iTextMesWidth);
	SetCtrlAttribute (*iHandlePanel, iCtrlTextMesSecond, ATTR_LEFT,((iPanelWidth/2)-(iTextMesWidth/2)));
	
	if (strlen(tcTitreBouton) != 0)
		InstallCtrlCallback (*iHandlePanel,iCtrlBouton ,Utilitaire_MAIN_PanneauQuelconque_InstallCallback , 0);
	
	//install du panneau
	InstallPopup (*iHandlePanel);

	DisplayPanel (*iHandlePanel); 
	ProcessDrawEvents ();

	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb Panneau");
   	}
}
/*************************** Callback *************************************/
static int CVICALLBACK Utilitaire_MAIN_PanneauQuelconque_InstallCallback (int panelHandle, int controlID, int event, void *callbackData, int eventData1, int eventData2)
{
	if( event==EVENT_COMMIT )
	{
		//Si le panneau n'est pas déjà remove
		if(PanneauQuelconqueQuitter == 0)
		{	
			RemovePopup(0);
			DiscardPanel (panelHandle);
		
			PanneauQuelconqueQuitter = 1;
			ProcessSystemEvents ();
			ProcessDrawEvents ();
		}		
			
	}
	return 0;
}


/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_PanneauQuelconque_Remove 
 *
 *      .DESCRIPTION  		: 	Ferme le panneau en cours 
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	
 *								int iHandlePanel : Handle du panneau retourné par Utilitaire_MAIN_PanneauQuelconque_Install()
 * 								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	20/09/2011
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_Remove(int iHandlePanel, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
long lErreur;
	
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	
	lErreur= 0;
	//Si le panneau n'est pas déjà remove
	if(PanneauQuelconqueQuitter == 0)
	{	

		RemovePopup(0);
		DiscardPanel (iHandlePanel);

		PanneauQuelconqueQuitter = 1;
		ProcessSystemEvents ();
		ProcessDrawEvents ();
	}
		
	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb Panneau");
   	}
}
/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_PanneauQuelconque_PasseMes 
 *
 *      .DESCRIPTION  		: 	Passe un message au Panneau en cours
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 
 *								int iHandlePanel : Handle du panneau retourné par Utilitaire_MAIN_PanneauQuelconque_Install()
 *								int *iPanelClose : =1 si le panneau a été fermé avant l'execution de cette fonction
 *								int iHdleCtrlMessagePrincipal  : Handle du controle message Principal
 *								char tcMessagePrincipal[64]	   : Message principal (Au milieu de la fenêtre)
 * 								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	20/09/2011
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_PasseMes(int iHandlePanel, int *iPanelClose, int iHdleCtrlMessagePrincipal, char tcMessagePrincipal[64], short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
int EventPanel, EventID;

long lErreur;

int iPanelWidth, iTextMesWidth;


	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	lErreur= 0;
	*iPanelClose = 0;
	
	//Pour permettre l'appui sur le bouton et le quit
	GetUserEvent(0, &EventPanel, &EventID);  //attente d'un evenement
	ProcessSystemEvents ();
	ProcessDrawEvents ();

	//Si le panneau n'est pas déjà remove
	if(PanneauQuelconqueQuitter == 0)
	{	
		SetCtrlVal (iHandlePanel, iHdleCtrlMessagePrincipal, tcMessagePrincipal);
		GetPanelAttribute (iHandlePanel, ATTR_WIDTH, &iPanelWidth);
		GetCtrlAttribute (iHandlePanel, iHdleCtrlMessagePrincipal, ATTR_WIDTH,&iTextMesWidth);
		SetCtrlAttribute (iHandlePanel, iHdleCtrlMessagePrincipal, ATTR_LEFT,((iPanelWidth/2)-(iTextMesWidth/2)));

	}
	else
	{
		*iPanelClose = 1;	
	}
	//Pour permettre l'appui sur le bouton et le quit
	GetUserEvent(0, &EventPanel, &EventID);  //attente d'un evenement
	ProcessSystemEvents ();
	ProcessDrawEvents ();
	
	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb Panneau");
   	}
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_PanneauQuelconque_GetUserEvent 
 *
 *      .DESCRIPTION  		: 	Pour permettre l'acquisition d'évènement sur le panneau
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	int *EventPanel, int *EventID : retour des evenements sur le panneau
 * 								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:  
 *
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	20/09/2011
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_PanneauQuelconque_GetUserEvent(int *EventPanel, int *EventID, short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
int iErreur;

	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	iErreur= 0;
	
	//Pour permettre l'acquisition d'évènement sur le panneau
	GetUserEvent(0, EventPanel, EventID);  
	ProcessSystemEvents ();
	ProcessDrawEvents ();

	
	//********************************** Gestion d'erreur
	if (iErreur < 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = iErreur;
		sprintf (errorMsg, "Pb GetUserEvent");
   	}
}

/*****************************************************************************
 *
 *      .NOM				: 	Utilitaire_MAIN_Panneau_Password 
 *
 *      .DESCRIPTION  		: 	Affiche un panneau avec une TextBox password, et retourne le Password en clair
 *
 *		.TRACABILITE 		: 
 *          
 *      .ENTREES        	: 	int *iAppuiAnnuler : =1 si appui sur annuler, sinon =0
 * 								char tcTitrePanelPassword[32] : Titre du panneau
 * 								char tcPassword[50] : Password à contrôler
 *								int iPanelHeight :		Hauteur du panneau
 *								int iPanelWidth  :		Largeur du panneau
 *								int iCouleurPanel:		Couleur du panneau
 * 								errorMsg : message d'erreur renvoyé par la fonction
 *								errorCode : code d'erreur renvoyé par la fonction
 *								errorOccurred : si erreur TRUE renvoyé par la fonction
 *
 *      .SORTIES      		:   
 *      
 *      .VARIABLES GLOBALES :   
 *
 *      .APPELS       		:   
 *								
 *      .REMARQUES    		:   La fenêtre reste affichée tant que le password n'est entré.
 *								Les conditions de sortie sont un appui sur Annuler dans ce cas iAppuiAnnuler = 1, sinon le password est bon et iAppuiAnnuler = 0
 *      .HISTORIQUE    		:
 *
 *      .CREATION     		:	12/10/2011
 *****************************************************************************/
void __declspec(dllexport) __stdcall Utilitaire_MAIN_Panneau_Password( char tcPassword[50], int *iAppuiAnnuler, char tcTitrePanelPassword[32], int iPanelHeight, int iPanelWidth, int iCouleurPanel, char tcLabelPwdMauvais[50], short *errorOccurred, long *errorCode, char errorMsg[1024]) 
{
char sErrMsg[1024] = {"\0"};
long lErreur;
int EventPanel, EventID, EventIDAnnuler;
int iHandlePanel, iHandleTextBox;
int iCtrlBoutonOK, iCtrlBoutonAnnuler, iBoutonWidth, iTextMesWidth, iBoutonTaillePolice;
int iTaillePoliceMesPrincipal;

int iPasswordID, iPasswordResult;
char tcPasswordEnClair[50];
	
	*errorOccurred = *errorCode = 0;
	strcpy(errorMsg, "");
	
	*iAppuiAnnuler = 1;
	
	lErreur= 0;
	
	//Création Panneau ======================================================================================================
	//iPanelHeight = 350; iPanelWidth = 500;
	iHandlePanel = NewPanel (0, tcTitrePanelPassword ,VAL_AUTO_CENTER ,VAL_AUTO_CENTER ,iPanelHeight ,iPanelWidth);
	SetPanelAttribute (iHandlePanel, ATTR_BACKCOLOR, iCouleurPanel);
	//SetPanelAttribute (*iHandlePanel, ATTR_BACKCOLOR, 0xECFC8F);
	
	//Création Bouton OK à 70% du bas du panel et à la moitié droite =========================================== 
	iBoutonWidth = 150;
	iCtrlBoutonOK = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, "OK", (iPanelHeight*70)/100 ,((iPanelWidth/2)-(iBoutonWidth)-30));
	SetCtrlAttribute (iHandlePanel, iCtrlBoutonOK, ATTR_LABEL_POINT_SIZE,17 );
	SetCtrlAttribute (iHandlePanel, iCtrlBoutonOK, ATTR_WIDTH, iBoutonWidth);
	SetCtrlAttribute (iHandlePanel, iCtrlBoutonOK, ATTR_CMD_BUTTON_COLOR, iCouleurPanel);

	//Création Bouton ANNULER à 70% du bas du panel et à la moitié droite =========================================== 
	iBoutonWidth = 150;
	iCtrlBoutonAnnuler = NewCtrl (iHandlePanel, CTRL_SQUARE_COMMAND_BUTTON, "ANNULER", (iPanelHeight*70)/100 ,((iPanelWidth/2)+ 30));
	SetCtrlAttribute (iHandlePanel, iCtrlBoutonAnnuler, ATTR_LABEL_POINT_SIZE,17 );
	SetCtrlAttribute (iHandlePanel, iCtrlBoutonAnnuler, ATTR_WIDTH, iBoutonWidth);
	SetCtrlAttribute (iHandlePanel, iCtrlBoutonAnnuler, ATTR_CMD_BUTTON_COLOR, iCouleurPanel);
	
	//Création TexteBox à 40% du bas du panel==============================================================================
	iTaillePoliceMesPrincipal = 10;
	iHandleTextBox = NewCtrl (iHandlePanel, CTRL_TEXT_BOX, "", (iPanelHeight*30)/100, 100);
	SetCtrlAttribute (iHandlePanel, iHandleTextBox, ATTR_WIDTH,(iPanelWidth/3));
	GetCtrlAttribute (iHandlePanel, iHandleTextBox, ATTR_WIDTH,&iTextMesWidth);
	SetCtrlAttribute (iHandlePanel, iHandleTextBox, ATTR_LEFT,((iPanelWidth/2)-(iTextMesWidth/2)));
	//Focus sur le TextBox
	SetActiveCtrl (iHandlePanel,iHandleTextBox);					
	//SetCtrlAttribute (iHandlePanel, iHandleTextBox, ATTR_CTRL_TAB_POSITION,0);

	//On convertie la textBox en password
	iPasswordID = PasswordCtrl_ConvertFromString (iHandlePanel, iHandleTextBox);

	//install du panneau
	InstallPopup (iHandlePanel);

	DisplayPanel (iHandlePanel); 
	ProcessDrawEvents ();
	

	//Attend evenement
	do
	{
		GetUserEvent(1, &EventPanel, &EventID);  //attente d'un evenement
		if(EventID == iCtrlBoutonOK)
		{
			PasswordCtrl_GetAttribute (iHandlePanel, iHandleTextBox, ATTR_PASSWORD_VAL, tcPasswordEnClair);
			iPasswordResult = strcmp(tcPasswordEnClair, tcPassword);
			if(iPasswordResult != 0) //mauvais Password
			{
				ResetTextBox (iHandlePanel, iHandleTextBox, "");
				SetCtrlAttribute (iHandlePanel, iHandleTextBox, ATTR_LABEL_TEXT, tcLabelPwdMauvais);
				SetCtrlAttribute (iHandlePanel, iHandleTextBox, ATTR_LABEL_COLOR, VAL_DK_RED);
				SetCtrlAttribute (iHandlePanel, iHandleTextBox, ATTR_FRAME_COLOR, VAL_RED);
				SetActiveCtrl (iHandlePanel,iHandleTextBox);
				PasswordCtrl_SetAttribute (iHandlePanel, iHandleTextBox, ATTR_PASSWORD_VAL, "");
			}
			else
			{
				*iAppuiAnnuler = 0;
				EventID = iCtrlBoutonAnnuler; //pour sortir
			}	
			//GetUserEvent(0, &EventPanel, &EventIDAnnuler);  //Si appui sur Annuler
		}
	}
	while ((EventPanel== iHandlePanel) && (EventID != iCtrlBoutonAnnuler));

	
	RemovePopup(0);

Erreur :
	DiscardPanel (iHandlePanel);
	ProcessDrawEvents ();
	//********************************** Gestion d'erreur
	if (lErreur != 0)
   	{
   		*errorOccurred = TRUE;
     	*errorCode = lErreur;
		sprintf (errorMsg, "Pb Panneau");
   	}
}


/****************************************************************************************************************/
/*	NOM :		main																							*/
/*																												*/
/*	DESCRIPTION :	Permet de tester la dll																		*/
/*																												*/
/*	TRACABILITE :																								*/
/*																												*/
/*	ENTREES :																									*/
/*																												*/
/*	SORTIES :																									*/
/*																												*/
/*	VARIABLES GLOBALES :																						*/
/*																												*/
/*	APPELS :																									*/
/*																												*/
/*	REMARQUES :																									*/
/*																												*/
/*	HISTORIQUE :					 																			*/
/*																												*/
/*	CREATION :	25/02/2009																						*/
/****************************************************************************************************************/
int main (int argc, char *argv[])
{
short errorOccurred = 0;
long errorCode = 0;
char errorMsg[1024] = "";

int iHandlePanel,iCtrlTextMes;
int iPanelClose;

int iAppuiAnnuler;
	
	if (InitCVIRTE (0, argv, 0) == 0)
		return -1;    /* out of memory */
	
//	Utilitaire_MAIN_TextePressePapierCTRLV ("Essai copie mon texte", &errorOccurred, &errorCode, errorMsg); 

	/*Utilitaire_MAIN_PanneauQuelconque_Install(&iHandlePanel, "Mon Panneau", 350, 500, 0xECFC8F, "    CONTINUER    ", &iCtrlTextMes, "12:00", 50, "Regler 12:00",32, &errorOccurred, &errorCode, errorMsg);
	Sleep(1000);
	Utilitaire_MAIN_PanneauQuelconque_PasseMes(iHandlePanel,&iPanelClose, iCtrlTextMes ,"mess2", &errorOccurred, &errorCode, errorMsg);
	Sleep(1000);
	Utilitaire_MAIN_PanneauQuelconque_Remove(iHandlePanel, &errorOccurred, &errorCode, errorMsg);
	*/
	
	Utilitaire_MAIN_Panneau_Password("toto", &iAppuiAnnuler, "Entrer le Mot de Passe", 180, 450, 0xD4D0C8, "Password Mauvais" ,&errorOccurred, &errorCode, errorMsg);

	
return 0;
}



