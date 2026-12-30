/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVoteManager.h
*  PURPOSE:     Runs one vote at a time
*
*****************************************************************************/

#ifndef __CVOTEMANAGER_H
#define __CVOTEMANAGER_H

#include <list>

class CVoteManager
{
public:
    enum eStatus
    {
        VOTE_NONE,
        VOTE_RUNNING,
        VOTE_PASSED,
        VOTE_FAILED,
    };

                                        CVoteManager                ( void );
                            ~CVoteManager               ( void )                                                    { Reset (); };

    unsigned int            GetStatus                   ( void );
    void                    SetRequired                 ( float fRequired );

    unsigned long                       GetDuration                 ( void );
    bool                                IsRunning                   ( void );
    bool                                IsFinished                  ( void );
    unsigned int                        GetYesCount                 ( void );
    unsigned int                        GetNoCount                  ( void );

    void                                Reset                       ( void );
    void                                Evaluate                    ( unsigned int uiPlayerCount );

    bool                                Start                       ( CPlayer* pPlayer );
    bool                                Vote                        ( CPlayer* pPlayer, bool bYes );

private:
    bool                                HasVoted                    ( CPlayer* pPlayer );

    list < CPlayer* >                   m_Voters;
    unsigned int                        m_uiStatus;
    unsigned int                        m_uiType;
    unsigned long                       m_ulStartTime;
    unsigned long                       m_ulDuration;
    float                               m_fRequired;
    unsigned int                        m_uiYes;
    unsigned int                        m_uiNo;
};

#endif
