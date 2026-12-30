/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVoteManager.cpp
*  PURPOSE:     Runs one vote at a time
*
*****************************************************************************/

#include "StdInc.h"

unsigned long CVoteManager::GetDuration ( void )
{
    return m_ulDuration;
}


unsigned int CVoteManager::GetStatus ( void )
{
    return m_uiStatus;
}


void CVoteManager::SetRequired ( float fRequired )
{
    m_fRequired = fRequired;
}


bool CVoteManager::IsRunning ( void )
{
    return m_uiStatus == VOTE_RUNNING;
}


bool CVoteManager::IsFinished ( void )
{
    return m_uiStatus == VOTE_PASSED || m_uiStatus == VOTE_FAILED;
}


unsigned int CVoteManager::GetYesCount ( void )
{
    return m_uiYes;
}


unsigned int CVoteManager::GetNoCount ( void )
{
    return m_uiNo;
}


void CVoteManager::Reset ( void )
{
    m_uiStatus = VOTE_NONE;
    m_uiType = 0;
    m_uiYes = 0;
    m_uiNo = 0;
    m_ulStartTime = 0;
    m_Voters.clear ();
}


void CVoteManager::Evaluate ( unsigned int uiPlayerCount )
{
    if ( m_uiStatus == VOTE_RUNNING )
    {
        float fPlayers = static_cast < float > ( uiPlayerCount );
        if ( fPlayers > 0.0f )
        {
            float fYes = static_cast < float > ( m_uiYes );
            float fNo = static_cast < float > ( m_uiNo );
            float fPart = 1.0f / fPlayers;

            if ( fYes * fPart >= m_fRequired )
            {
                m_uiStatus = VOTE_PASSED;
            }
            else if ( fNo * fPart > 1.0f - m_fRequired )
            {
                m_uiStatus = VOTE_FAILED;
            }
            else if ( GetTime () >= m_ulStartTime + m_ulDuration )
            {
                float fVotes = fNo + fYes;
                if ( fVotes > 0.0f )
                {
                    if ( fYes / fVotes >= m_fRequired )
                    {
                        m_uiStatus = VOTE_PASSED;
                        return;
                    }
                }

                m_uiStatus = VOTE_FAILED;
            }
        }
        else
        {
            Reset ();
        }
    }
}


CVoteManager::CVoteManager ( void )
{
    m_uiStatus = VOTE_NONE;
    m_uiType = 0;
    m_uiYes = 0;
    m_uiNo = 0;
    m_ulStartTime = 0;
    m_ulDuration = 10000;
    m_fRequired = 0.51f;
}


bool CVoteManager::Vote ( CPlayer* pPlayer, bool bYes )
{
    if ( m_uiStatus == VOTE_RUNNING && !HasVoted ( pPlayer ) )
    {
        m_Voters.push_back ( pPlayer );

        if ( bYes )
        {
            m_uiYes++;
        }
        else
        {
            m_uiNo++;
        }

        return true;
    }

    return false;
}


bool CVoteManager::Start ( CPlayer* pPlayer )
{
    if ( m_uiStatus != VOTE_RUNNING )
    {
        m_uiStatus = VOTE_RUNNING;
        m_ulStartTime = GetTime ();

        if ( pPlayer )
        {
            Vote ( pPlayer, true );
        }

        return true;
    }

    return false;
}


bool CVoteManager::HasVoted ( CPlayer* pPlayer )
{
    list < CPlayer* > ::iterator iter = m_Voters.begin ();
    for ( ; iter != m_Voters.end (); iter++ )
    {
        if ( pPlayer == *iter )
        {
            return true;
        }
    }

    return false;
}
