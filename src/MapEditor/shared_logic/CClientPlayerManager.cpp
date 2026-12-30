#include "StdInc.h"

CClientPlayer* CClientPlayerManager::Get ( unsigned long ulID )
{
    list < CClientPlayer* > ::iterator iter = m_pList->begin ();
    for ( ; iter != m_pList->end (); iter++ )
    {
        if ( (*iter)->GetID () == ulID )
        {
            return *iter;
        }
    }

    return NULL;
}


void CClientPlayerManager::DoPulse ( void )
{
    list < CClientPlayer* > ::iterator iter = m_pList->begin ();
    for ( ; iter != m_pList->end (); iter++ )
    {
        (*iter)->DoPulse ();
    }
}


CClientPlayerManager::CClientPlayerManager ( CClientManager* pManager, SClientLists* pLists )
{
    m_pManager = pManager;
    m_pLists = pLists;
    m_pLocalPlayer = NULL;
    m_pList = new list < CClientPlayer* >;
    m_pLists->pPlayers = m_pList;
}


CClientPlayerManager::~CClientPlayerManager ( void )
{
    DeleteAll ();
    delete m_pList;
    m_pLists->pPlayers = NULL;
}


void CClientPlayerManager::DeleteAll ( void )
{
    while ( m_pList->size () > 0 )
    {
        delete *m_pList->begin ();
    }
}
