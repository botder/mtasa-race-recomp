#include "StdInc.h"

void CClientPathManager::DeleteAll ( void )
{
    m_bRemovingAll = true;

    list < CClientEntity* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_bRemovingAll = false;
    m_List.clear ();
}


CClientPathManager::~CClientPathManager ( void )
{
    DeleteAll ();
}


CClientPathManager::CClientPathManager ( CClientManager* pManager )
{
    m_pManager = pManager;
    m_bRemovingAll = false;
    m_bUnknown11 = false;
}
