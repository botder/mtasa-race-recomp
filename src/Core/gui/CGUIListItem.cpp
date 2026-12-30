/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIListItem.cpp
*  PURPOSE:     Item of a grid list
*
*****************************************************************************/

#include "StdInc.h"


CGUIListItem::~CGUIListItem ( void )
{
    delete m_pListItem;
}


void CGUIListItem::SetText ( CEGUI::String Text )
{
    m_pListItem->setText ( Text );
}


void CGUIListItem::SetImage ( CGUIStaticImage* pImage )
{
    if ( m_uiType == ImageItem )
        reinterpret_cast < CEGUI::ListboxImageItem* > ( m_pListItem )->setImage ( pImage->GetDirectImage () );
}


CEGUI::ListboxItem* CGUIListItem::GetListItem ( void )
{
    return m_pListItem;
}


CGUIListItem::CGUIListItem ( const char* szText, unsigned int uiType, CGUIStaticImage* pImage )
{
    m_uiType = uiType;

    // Create the requested list item type
    switch ( uiType )
    {
        case TextItem:
            m_pListItem = new CEGUI::ListboxTextItem ( CEGUI::String ( szText ) );
            break;
        case ImageItem:
            m_pListItem = new CEGUI::ListboxImageItem ( *pImage->GetDirectImage () );
            break;
        case NumberItem:
            m_pListItem = new CEGUI::ListboxNumberItem ( CEGUI::String ( szText ) );
            break;
    }

    // Set flags and properties
    m_pListItem->setAutoDeleted ( false );
    m_pListItem->setSelectionBrushImage ( "SharpHour-Images", "ListboxSelectionBrush" );
}
