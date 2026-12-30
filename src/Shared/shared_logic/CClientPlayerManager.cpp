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


CClientPlayer* CClientPlayerManager::Get ( const char* szNick, bool bCaseSensitive )
{
    if ( szNick )
    {
        list < CClientPlayer* > ::iterator iter = m_pList->begin ();
        for ( ; iter != m_pList->end (); iter++ )
        {
            const char* szPlayerNick = (*iter)->GetNick ();
            if ( szPlayerNick )
            {
                if ( ( bCaseSensitive ? strcmp ( szNick, szPlayerNick ) : stricmp ( szNick, szPlayerNick ) ) == 0 )
                {
                    return *iter;
                }
            }
        }
    }

    return NULL;
}


list < CClientPlayer* > ::const_iterator CClientPlayerManager::IterGet ( CClientPlayer* pPlayer )
{
    list < CClientPlayer* > ::const_iterator iter = m_pList->begin ();
    for ( ; iter != m_pList->end (); iter++ )
    {
        if ( *iter == pPlayer )
        {
            return iter;
        }
    }

    return m_pList->begin ();
}


list < CClientPlayer* > ::const_reverse_iterator CClientPlayerManager::IterGetReverse ( CClientPlayer* pPlayer )
{
    list < CClientPlayer* > ::reverse_iterator iter = m_pList->rbegin ();
    for ( ; iter != m_pList->rend (); iter++ )
    {
        if ( *iter == pPlayer )
        {
            return iter;
        }
    }

    return m_pList->rbegin ();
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
