#include "StdInc.h"

CClientObject* CClientObjectManager::Create ( unsigned short usModelID, unsigned long ulID )
{
    return new CClientObject ( m_pManager, m_pLists, usModelID, ulID );
}


bool CClientObjectManager::IsValidModel ( unsigned long ulModelID )
{
    if ( ulModelID >= 615 && ulModelID <= 18630 && ulModelID != 1373 && ulModelID != 3118 && ulModelID != 3553 )
    {
        return g_pGame->GetModelInfo ( ulModelID ) ? true : false;
    }

    return false;
}


CClientObjectManager::CClientObjectManager ( CClientManager* pManager, SClientLists* pLists )
{
    m_pManager = pManager;
    m_pLists = pLists;
    m_pList = new list < CClientObject* >;
    m_pLists->pObjects = m_pList;
}


CClientObjectManager::~CClientObjectManager ( void )
{
    DeleteAll ();
    delete m_pList;
    m_pLists->pObjects = NULL;
}


void CClientObjectManager::DeleteAll ( void )
{
    while ( m_pList->size () > 0 )
    {
        delete *m_pList->begin ();
    }
}
