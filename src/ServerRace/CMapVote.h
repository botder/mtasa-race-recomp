/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMapVote.h
*  PURPOSE:     Vote for the next map
*
*****************************************************************************/

#ifndef __CMAPVOTE_H
#define __CMAPVOTE_H

#include <list>

#define MAX_NOMINATIONS 9

class CMapVote
{
public:
                                        CMapVote                    ( void );

    bool                    IsRunning                   ( void )                                                    { return m_bRunning; };
    bool                    IsFinished                  ( void )                                                    { return m_bFinished; };
    unsigned int            GetRanking                  ( unsigned int uiPlace )                                    { return m_uiRanking [uiPlace]; };
    void                    SetDuration                 ( unsigned long ulDuration )                                { m_ulDuration = ulDuration; };

    void                                Start                       ( void );
    void                                Stop                        ( void );
    void                                DoPulse                     ( unsigned int uiPlayerCount );

    bool                                AddMap                      ( const char* szName );
    void                                ClearMaps                   ( void );
    unsigned int                        CountMaps                   ( void );
    unsigned int                        FindMap                     ( const char* szName );
    const char*                         GetMap                      ( unsigned int uiIndex );

    bool                                Vote                        ( CPlayer* pPlayer, unsigned int uiIndex );
    unsigned int                        CountVotedMaps              ( void );

private:
    void                                Evaluate                    ( void );

    unsigned long                       m_ulStartTime;
    bool                                m_bRunning;
    bool                                m_bFinished;
    list < CPlayer* >                   m_Voters;
    unsigned int                        m_uiVotes [MAX_NOMINATIONS];
    unsigned int                        m_uiRanking [MAX_NOMINATIONS];
    unsigned int                        m_uiMaps;
    char*                               m_szMaps [MAX_NOMINATIONS];
    unsigned long                       m_ulDuration;
};

#endif
