/************************************************************************
*                     SAGEM Bayonne - UFR					        	*
*************************************************************************
*																		*
*	 Module	 : PROCESSFCT												*
*                                                                       *
*    Objet   : Fonctions de gestions des process						*
*                                                                       *
*	-> Ajouter dans le projet 		pdsapi.lib							*
************************************************************************/

#define	PROCESSFCT_INCONNU		0
#define	PROCESSFCT_EXISTANT		1

int PROCESSFCT_ExistenceProcess (const char *findProcessName);
int terminateProcess_Proces (const char *findProcessName);


