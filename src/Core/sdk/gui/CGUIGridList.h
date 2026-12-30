/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIGridList.h
*  PURPOSE:     Multi column list
*
*****************************************************************************/

#ifndef __CGUIGRIDLIST_H
#define __CGUIGRIDLIST_H

#include "CGUIElement.h"

class CGUIListItem;
class CGUIPool;
class CGUIStaticImage;

class CGUIGridList : public CGUIElement
{
public:
                    CGUIGridList            ( CGUI* pGUI, CGUIElement* pParent );
                    ~CGUIGridList           ( void );

    int             AddColumn               ( const char* szTitle, float fWidth );
    int             AddRow                  ( void );
    void            Clear                   ( void );

    CGUIListItem*   GetItem                 ( int iRow, int hColumn );
    CEGUI::String   GetItemText             ( int iRow, int hColumn );
    void            SetItemText             ( int iRow, int hColumn, const char* szText, bool bNumber = false );
    void            SetItemImage            ( int iRow, int hColumn, CGUIStaticImage* pImage );

    int             GetColumnIndex          ( int hColumn );
    int             GetSelectedCount        ( void );
    int             GetSelectedItemRow      ( void );
    int             GetItemRowIndex         ( CGUIListItem* pItem );

    void            SetDoubleClickHandler   ( GUI_CALLBACK Callback );

private:
    int             GetUniqueHandle         ( void );

    int             m_iRowIndex;            // +0x08
    int             m_hUniqueHandle;
    CGUIPool*       m_pItems;               // +0x10
};

#endif
