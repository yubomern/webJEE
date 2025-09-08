/*============================================================================*/
/*						  L a b W i n d o w s / C V I						  */
/*----------------------------------------------------------------------------*/
/*	  Copyright (c) National Instruments 2002-2013.	 All Rights Reserved.	  */
/*----------------------------------------------------------------------------*/
/*																			  */
/* Title:		radioGroup.c												  */
/* Purpose:		implements radio group controls								  */
/*																			  */
/*============================================================================*/

#include "toolbox.h"
#include "radioGroup.h"

/*****************************************************************************************/

static int 		SizeRadioGroup (int panel, int tree);

/*****************************************************************************************/

int CVIFUNC Radio_Create(int panel, int top, int left)
{
	int radio;
	int error  = 0;

	errChk(radio = NewCtrl(panel, CTRL_TREE, "Radio", top, left));

	errChk(Radio_ConvertFromTree(panel, radio));

Error:
	if (error < 0)
		DiscardCtrl(panel, radio);
	return error;
}

/*****************************************************************************************/

int CVIFUNC Radio_ConvertFromTree(int panel, int tree)
{
	int         error = UIENoError;

		/* set control defaults */
	errChk(SetCtrlAttribute (panel, tree, ATTR_ENABLE_POPUP_MENU, 0));
	errChk(SetCtrlAttribute (panel, tree, ATTR_TREE_BGCOLOR, VAL_TRANSPARENT));
	errChk(SetCtrlAttribute (panel, tree, ATTR_FRAME_VISIBLE, 0));
	errChk(SetCtrlAttribute (panel, tree, ATTR_SHOW_CONNECTION_LINES, 0));
	errChk(SetCtrlAttribute (panel, tree, ATTR_SHOW_PLUS_MINUS, 0));
	errChk(SetCtrlAttribute (panel, tree, ATTR_SHOW_MARKS, 1));
	errChk(SetCtrlAttribute (panel, tree, ATTR_SELECTION_MODE, VAL_SELECTION_NONE));
	errChk(SetCtrlAttribute (panel, tree, ATTR_SCROLL_BARS, VAL_NO_SCROLL_BARS));
	errChk(SetCtrlAttribute (panel, tree, ATTR_RADIO_SIBLING_ALWAYS_MARKED, 1));
	errChk(SetCtrlAttribute (panel, tree, ATTR_TEXT_CLICK_TOGGLES_MARK, 1));
	errChk(SetCtrlAttribute (panel, tree, ATTR_HIDE_ACTIVE_ITEM, 1));
	errChk(SetCtrlAttribute (panel, tree, ATTR_ENABLE_DRAG_DROP, 0));
	errChk(SetCtrlAttribute (panel, tree, ATTR_LABEL_TEXT, "Radio"));
	errChk(SetCtrlAttribute (panel, tree, ATTR_LABEL_TOP, -32000));
	errChk(SetTreeItemAttribute (panel, tree, VAL_DFLT_FOR_NEW_OBJECTS, ATTR_MARK_TYPE, VAL_MARK_RADIO));
	errChk(SetTreeItemAttribute (panel, tree, VAL_DFLT_FOR_NEW_OBJECTS, ATTR_LABEL_BGCOLOR, VAL_TRANSPARENT));
	errChk(SetTreeItemAttribute (panel, tree, VAL_DFLT_FOR_NEW_OBJECTS, ATTR_NO_EDIT_LABEL, TRUE));
	errChk(SizeRadioGroup (panel, tree));
Error:
	return (error < 0) ? error : tree;
}

/*****************************************************************************************/

int CVIFUNC Radio_RevertToTree(int panel, int tree)
{
	int			error = UIENoError;

//Error:
	return (error < 0) ? error : tree;
}

/*****************************************************************************************/

static int SizeRadioGroup (int panel, int tree)
{
	int		error = UIENoError;
	int		i, numItems, height, totalHeight = 0, columnWidth;

	errChk(GetNumListItems (panel, tree, &numItems));

	for (i=0; i<numItems; ++i)
		{
		errChk(GetTreeItemAttribute (panel, tree, i, ATTR_ITEM_ACTUAL_HEIGHT, &height));
		totalHeight += height;
		}
	errChk(SetCtrlAttribute (panel, tree, ATTR_HEIGHT, totalHeight));
	errChk(columnWidth = SetColumnWidthToWidestCellContents (panel, tree, 0));
	errChk(SetCtrlAttribute (panel, tree, ATTR_WIDTH, columnWidth));
Error:
	return error;
}

/*****************************************************************************************/

int CVIFUNC Radio_AddOption(int panel, int tree, char *label)
{
	int		error = UIENoError;
	int		index;

	errChk(index = InsertTreeItem (panel, tree, VAL_SIBLING, 0, VAL_LAST, label, 0, 0, 0));
	errChk(SizeRadioGroup (panel, tree));

Error:
	return (error < 0) ? error : index;
}

/*****************************************************************************************/

int CVIFUNC Radio_RemoveOption(int panel, int tree, int option)
{
	int		error = UIENoError;

	errChk(DeleteListItem (panel, tree, option, 1));
	errChk(SizeRadioGroup (panel, tree));

Error:
	return error;
}

/*****************************************************************************************/

int CVIFUNC Radio_GetMarkedOption(int panel, int tree, int *option)
{
	int		error = UIENoError;

	errChk(GetTreeItem (panel, tree, VAL_ALL, 0, VAL_FIRST,
						VAL_NEXT_PLUS_SELF, VAL_MARKED, option));
Error:
	return error;
}

/*****************************************************************************************/

int CVIFUNC Radio_SetMarkedOption(int panel, int tree, int option)
{
	int		error = UIENoError;

	errChk(SetTreeItemAttribute (panel, tree, option, ATTR_MARK_STATE, VAL_MARK_ON));

Error:
	return error;
}

/*****************************************************************************************/
