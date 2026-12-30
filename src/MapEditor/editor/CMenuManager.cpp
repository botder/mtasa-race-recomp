#include "StdInc.h"

void CMenuManager::Draw ( void )
{
    list < CMenu* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        (*iter)->Draw ();
    }
}


bool CMenuManager::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    list < CMenu* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( (*iter)->ProcessMessage ( uMsg, wParam, lParam ) )
        {
            return true;
        }
    }

    return false;
}


void CMenuManager::DeleteAll ( void )
{
    list < CMenu* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
}


CMenuManager::~CMenuManager ( void )
{
    DeleteAll ();
}


CMenu* CMenuManager::Create ( void )
{
    CMenu* pMenu = new CMenu ( m_pManager );
    m_List.push_back ( pMenu );
    return pMenu;
}


CMenuManager::CMenuManager ( CClientManager* pManager )
{
    m_pManager = pManager;
}
