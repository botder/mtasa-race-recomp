/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CRanking.cpp
*  PURPOSE:     Player ranking
*
*****************************************************************************/

#include "StdInc.h"

unsigned long CRanking::GetStartTime ( void )
{
    return m_ulStartTime;
}


void CRanking::SetStartTime ( unsigned long ulStartTime )
{
    m_ulStartTime = ulStartTime;
}


SRankingEntry* CRanking::Get ( CClientPlayer* pPlayer )
{
    list < SRankingEntry* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        if ( ( *iter )->pPlayer == pPlayer )
        {
            return *iter;
        }
    }

    return NULL;
}


void CRanking::DeleteAll ( void )
{
    list < SRankingEntry* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        delete *iter;
    }

    m_List.clear ();
    m_ulStartTime = 0;
}


bool CRanking::HasFinished ( CClientPlayer* pPlayer )
{
    SRankingEntry* pEntry = Get ( pPlayer );
    if ( pEntry )
    {
        return pEntry->ulTime != 0;
    }

    return false;
}


CRanking::~CRanking ( void )
{
    DeleteAll ();
}


void CRanking::Remove ( CClientPlayer* pPlayer )
{
    list < SRankingEntry* > ::const_iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        SRankingEntry* pEntry = *iter;
        if ( pEntry->pPlayer == pPlayer )
        {
            m_List.remove ( pEntry );
            delete pEntry;
            return;
        }
    }
}


CRanking::CRanking ( void )
{
    m_ulStartTime = 0;
}


SRankingEntry* CRanking::Add ( CClientPlayer* pPlayer )
{
    SRankingEntry* pEntry = new SRankingEntry;
    pEntry->pPlayer = pPlayer;
    m_List.push_back ( pEntry );
    return pEntry;
}


void CRanking::Set ( CClientPlayer* pPlayer, unsigned char ucRank, unsigned long ulTime )
{
    SRankingEntry* pEntry = Get ( pPlayer );
    if ( !pEntry )
    {
        pEntry = Add ( pPlayer );
    }

    pEntry->ucRank = ucRank;
    pEntry->ulTime = ulTime;
}
