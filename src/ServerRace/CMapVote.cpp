/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMapVote.cpp
*  PURPOSE:     Vote for the next map
*
*****************************************************************************/

#include "StdInc.h"

unsigned int CMapVote::CountVotedMaps ( void )
{
    unsigned int uiCount = 0;
    for ( unsigned int i = 0; i < MAX_NOMINATIONS; i++ )
    {
        if ( m_uiVotes [i] > 0 )
        {
            uiCount++;
        }
    }

    return uiCount;
}


const char* CMapVote::GetMap ( unsigned int uiIndex )
{
    if ( uiIndex < MAX_NOMINATIONS )
    {
        return m_szMaps [uiIndex];
    }

    return NULL;
}


unsigned int CMapVote::FindMap ( const char* szName )
{
    for ( unsigned int i = 0; i < MAX_NOMINATIONS; i++ )
    {
        if ( m_szMaps [i] && strcmp ( m_szMaps [i], szName ) == 0 )
        {
            return i;
        }
    }

    return 0xFF;
}


void CMapVote::ClearMaps ( void )
{
    for ( unsigned int i = 0; i < MAX_NOMINATIONS; i++ )
    {
        if ( m_szMaps [i] )
        {
            delete [] m_szMaps [i];
            m_szMaps [i] = NULL;
        }
    }
}


unsigned int CMapVote::CountMaps ( void )
{
    unsigned int uiCount = 0;
    for ( unsigned int i = 0; i < MAX_NOMINATIONS; i++ )
    {
        if ( m_szMaps [i] )
        {
            uiCount++;
        }
    }

    return uiCount;
}


void CMapVote::Evaluate ( void )
{
    unsigned int uiVotes [MAX_NOMINATIONS];
    memcpy ( uiVotes, m_uiVotes, sizeof ( uiVotes ) );

    for ( unsigned int i = 0; i < m_uiMaps; i++ )
    {
        unsigned int uiMost = 0;
        unsigned int uiMap = 0xFF;
        for ( unsigned int j = 0; j < m_uiMaps; j++ )
        {
            if ( uiVotes [j] != 0xFF && uiVotes [j] >= uiMost )
            {
                uiMap = j;
                uiMost = uiVotes [j];
            }
        }

        if ( uiMap == 0xFF )
            break;

        m_uiRanking [i] = uiMap;
        uiVotes [uiMap] = 0xFF;
    }
}


bool CMapVote::AddMap ( const char* szName )
{
    for ( unsigned int i = 0; i < MAX_NOMINATIONS; i++ )
    {
        if ( !m_szMaps [i] )
        {
            m_szMaps [i] = new char [ strlen ( szName ) + 1 ];
            strcpy ( m_szMaps [i], szName );
            return true;
        }
    }

    return false;
}


void CMapVote::Start ( void )
{
    m_bRunning = true;
    m_bFinished = false;
    m_ulStartTime = GetTime ();
    m_Voters.clear ();
    memset ( m_uiVotes, 0, sizeof ( m_uiVotes ) );
    memset ( m_uiRanking, 0, sizeof ( m_uiRanking ) );
    m_uiMaps = CountMaps ();
}


void CMapVote::Stop ( void )
{
    m_bRunning = false;
    m_bFinished = false;
    m_Voters.clear ();
    memset ( m_uiVotes, 0, sizeof ( m_uiVotes ) );
}


void CMapVote::DoPulse ( unsigned int uiPlayerCount )
{
    if ( m_bRunning && !m_bFinished )
    {
        if ( uiPlayerCount > 0 )
        {
            if ( GetTime () >= m_ulStartTime + m_ulDuration || m_Voters.size () >= uiPlayerCount )
            {
                m_bFinished = true;
                Evaluate ();
            }
        }
        else
        {
            Stop ();
        }
    }
}


CMapVote::CMapVote ( void )
{
    m_bRunning = false;
    m_bFinished = false;
    m_uiMaps = 0;
    memset ( m_szMaps, 0, sizeof ( m_szMaps ) );
    m_ulDuration = 10000;
}


bool CMapVote::Vote ( CPlayer* pPlayer, unsigned int uiIndex )
{
    list < CPlayer* > ::iterator iter = m_Voters.begin ();
    for ( ; iter != m_Voters.end (); iter++ )
    {
        if ( *iter == pPlayer )
        {
            return false;
        }
    }

    if ( uiIndex < m_uiMaps )
    {
        m_Voters.push_back ( pPlayer );
        m_uiVotes [uiIndex]++;
    }

    return false;
}
