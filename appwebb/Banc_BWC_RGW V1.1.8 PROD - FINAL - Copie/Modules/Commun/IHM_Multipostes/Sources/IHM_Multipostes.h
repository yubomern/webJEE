/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 2021. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panels and Controls: */

#define  PANEL                            1
#define  PANEL_LED_TEST5_KO               2
#define  PANEL_LED_TEST4_KO               3
#define  PANEL_LED_TEST3_KO               4
#define  PANEL_LED_TEST2_KO               5
#define  PANEL_LED_TEST5_ENCOURS          6
#define  PANEL_LED_TEST4_ENCOURS          7
#define  PANEL_LED_TEST3_ENCOURS          8
#define  PANEL_LED_TEST2_ENCOURS          9
#define  PANEL_LED_TEST1_ENCOURS          10
#define  PANEL_LED_TEST1_KO               11
#define  PANEL_LED_RESULT_KO              12
#define  PANEL_LED_RESULT_OK              13
#define  PANEL_LED_TEST5_OK               14
#define  PANEL_LED_TEST4_OK               15
#define  PANEL_LED_TEST3_OK               16
#define  PANEL_LED_TEST2_OK               17
#define  PANEL_LED_TEST1_OK               18
#define  PANEL_TEXTMSG_TEST5              19
#define  PANEL_TEXTMSG_RESULT             20
#define  PANEL_TEXTMSG_TEST4              21
#define  PANEL_TEXTMSG_TEST3              22
#define  PANEL_TEXTMSG_TEST2              23
#define  PANEL_TEXTMSG_TEST1              24
#define  PANEL_TEXTMSG_POSITION           25
#define  PANEL_DECORATION                 26
#define  PANEL_DECORATION_2               27
#define  PANEL_SPLITTER                   28
#define  PANEL_TEXTBOX_MESSAGE            29
#define  PANEL_COMMANDBUTTON_GO           30      /* callback function: Continuer */
#define  PANEL_COMMANDBUTTON_ARRET        31      /* callback function: Fermeture_Panneau */


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK Continuer(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Fermeture_Panneau(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
