/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CScoreboard.h
*  PURPOSE:     Player list that the tab key shows
*
*****************************************************************************/

#ifndef __CSCOREBOARD_H
#define __CSCOREBOARD_H

class CScoreboard
{
public:
    CScoreboard ( CClientManager* pManager, CRanking* pRanking );

    void DoPulse ( void );
    void SetShowRanking ( bool bShowRanking ) { m_bShowRanking = bShowRanking; }
    void SetForced ( bool bForced ) { m_bForced = bForced; }

private:
    void Hide ( void );
    void Show ( void );

    CClientManager* m_pManager;
    CClientPlayerManager* m_pPlayerManager;
    CRanking* m_pRanking;
    float m_fVerticalSize;
    float m_fHorizontalSize;
    float m_fResWidth;
    float m_fResHeight;
    int m_iUnknown1C;
    bool m_bShowRanking;
    bool m_bForced;
};

#endif
