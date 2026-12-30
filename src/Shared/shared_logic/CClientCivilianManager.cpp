#include "StdInc.h"

CClientCivilianManager::CClientCivilianManager ( CClientManager* pManager, SClientLists* pLists )
{
    m_pManager = pManager;
    m_pLists = pLists;
    m_pList = new list < CClientCivilian* >;
    m_pLists->pCivilians = m_pList;
}


CClientCivilianManager::~CClientCivilianManager ( void )
{
    DeleteAll ();
    delete m_pList;
    m_pLists->pCivilians = NULL;
}


void CClientCivilianManager::DeleteAll ( void )
{
    while ( m_pList->size () > 0 )
    {
        delete *m_pList->begin ();
    }
}
