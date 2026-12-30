/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIGridList.cpp
*  PURPOSE:     Multi column list
*
*****************************************************************************/

#include "StdInc.h"


CGUIGridList::CGUIGridList ( CGUI* pGUI, CGUIElement* pParent )
{
    m_hUniqueHandle = 0;
    m_iRowIndex = 0;
    m_pItems = new CGUIPool ( 0, true, false );

    // Get an unique identifier for CEGUI
    char szUnique [ CGUI_CHAR_SIZE ];
    pGUI->GetUniqueName ( szUnique );

    // Create the window and set default settings
    m_pWindow = pGUI->GetWindowManager ()->createWindow ( "SharpHour/MultiColumnList", szUnique );
    m_pWindow->setDestroyedByParent ( false );
    m_pWindow->setRect ( CEGUI::Relative, CEGUI::Rect ( 0.00f, 0.00f, 0.40f, 0.40f ) );
    reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->setSelectionMode ( CEGUI::MultiColumnList::RowSingle );

    // If a parent is specified, add it to its children list, if not, add it as a child to the root window
    if ( pParent )
    {
        SetParent ( pParent );
    }
    else
    {
        pGUI->AddChild ( this );
    }
}


CGUIGridList::~CGUIGridList ( void )
{
    m_pWindow->destroy ();

    delete m_pItems;
}


int CGUIGridList::AddColumn ( const char* szTitle, float fWidth )
{
    // Create a new column with an unique handle
    int hUniqueHandle = GetUniqueHandle ();
    reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->addColumn ( szTitle, hUniqueHandle, fWidth );

    return hUniqueHandle;
}


int CGUIGridList::AddRow ( void )
{
    return reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->addRow ( m_iRowIndex++ );
}


void CGUIGridList::Clear ( void )
{
    m_iRowIndex = 0;

    reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->setSortColumn ( 0 );
    reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->setSortDirection ( CEGUI::ListHeaderSegment::None );
    reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->resetList ();
    m_pItems->Clear ();
}


CGUIListItem* CGUIGridList::GetItem ( int iRow, int hColumn )
{
    try
    {
        // Grab the item at the chosen row and column
        CEGUI::ListboxItem* pItem = reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->getItemAtGridReference ( CEGUI::MCLGridRef ( iRow, GetColumnIndex ( hColumn ) ) );
        if ( pItem )
        {
            return m_pItems->Find ( pItem );
        }
    }
    catch ( CEGUI::Exception )
    {
    }

    return NULL;
}


CEGUI::String CGUIGridList::GetItemText ( int iRow, int hColumn )
{
    try
    {
        // Grab the item at the chosen row and column
        CEGUI::ListboxItem* pItem = reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->getItemAtGridReference ( CEGUI::MCLGridRef ( iRow, GetColumnIndex ( hColumn ) ) );
        if ( pItem )
        {
            return pItem->getText ();
        }
    }
    catch ( CEGUI::Exception )
    {
        return "";
    }

    return "";
}


void CGUIGridList::SetItemText ( int iRow, int hColumn, const char* szText, bool bNumber )
{
    // Get the current item at that offset and set the text
    CGUIListItem* pItem = GetItem ( iRow, hColumn );
    if ( pItem )
    {
        pItem->SetText ( szText );
    }
    else
    {
        // If it doesn't exist, create it and set it in the grid list
        CGUIListItem* pNewItem = new CGUIListItem ( szText, bNumber );
        CEGUI::ListboxItem* pListItem = pNewItem->GetListItem ();
        m_pItems->Add ( pNewItem, pListItem );
        reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->setItem ( pListItem, hColumn, iRow );
    }
}


void CGUIGridList::SetItemImage ( int iRow, int hColumn, CGUIStaticImage* pImage )
{
    // Get the current item at that offset and set the image
    CGUIListItem* pItem = GetItem ( iRow, hColumn );
    if ( pItem )
    {
        pItem->SetImage ( pImage );
    }
    else
    {
        // If it doesn't exist, create it and set it in the grid list
        CGUIListItem* pNewItem = new CGUIListItem ( "", CGUIListItem::ImageItem, pImage );
        CEGUI::ListboxItem* pListItem = pNewItem->GetListItem ();
        m_pItems->Add ( pNewItem, pListItem );
        reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->setItem ( pListItem, hColumn, iRow );
    }
}


int CGUIGridList::GetColumnIndex ( int hColumn )
{
    try
    {
        return reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->getColumnWithID ( hColumn );
    }
    catch ( CEGUI::Exception )
    {
        return -1;
    }
}


int CGUIGridList::GetSelectedCount ( void )
{
    return reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->getSelectedCount ();
}


int CGUIGridList::GetItemRowIndex ( CGUIListItem* pItem )
{
    try
    {
        return reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->getItemRowIndex ( pItem->GetListItem () );
    }
    catch ( CEGUI::Exception )
    {
        return -1;
    }
}


int CGUIGridList::GetSelectedItemRow ( void )
{
    CEGUI::ListboxItem* pItem = reinterpret_cast < CEGUI::MultiColumnList* > ( m_pWindow )->getFirstSelectedItem ();
    if ( pItem )
    {
        CGUIListItem* pListItem = m_pItems->Find ( pItem );
        if ( pListItem )
        {
            return GetItemRowIndex ( pListItem );
        }
    }

    return -1;
}


void CGUIGridList::SetDoubleClickHandler ( GUI_CALLBACK Callback )
{
    m_pWindow->subscribeEvent ( CEGUI::Window::EventMouseDoubleClick, Callback );
}


int CGUIGridList::GetUniqueHandle ( void )
{
    return ++m_hUniqueHandle;
}
