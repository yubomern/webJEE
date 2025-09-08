/*============================================================================*/
/*						  L a b W i n d o w s / C V I						  */
/*----------------------------------------------------------------------------*/
/*	  Copyright (c) National Instruments 2002-2013.	 All Rights Reserved.	  */
/*----------------------------------------------------------------------------*/
/*																			  */
/* Title:		radioGroup.h												  */
/* Purpose:		implements radio group controls								  */
/*																			  */
/*============================================================================*/

#ifndef RADIO_GROUP_HEADER
#define RADIO_GROUP_HEADER

#include <cvidef.h>

#ifdef __cplusplus
    extern "C" {
#endif

int CVIFUNC Radio_Create(int panel, int top, int left);
int CVIFUNC Radio_ConvertFromTree(int panel, int tree);
int CVIFUNC Radio_RevertToTree(int panel, int tree);
int CVIFUNC Radio_AddOption(int panel, int tree, char *label);
int CVIFUNC Radio_RemoveOption(int panel, int tree, int index);
int CVIFUNC Radio_GetMarkedOption(int panel, int tree, int *option);
int CVIFUNC Radio_SetMarkedOption(int panel, int tree, int option);

#ifdef __cplusplus
    }
#endif

#endif /* RADIO_GROUP_HEADER */
