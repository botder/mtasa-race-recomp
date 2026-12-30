/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CSpectator.h
*  PURPOSE:     Spectator mode
*
*****************************************************************************/

#ifndef __CSPECTATOR_H
#define __CSPECTATOR_H

class CSpectator
{
public:
    CSpectator ( CClientManager* pManager, CRanking* pRanking );
    ~CSpectator ( void );

    void DoPulse ( void );
    void Start ( void );
    void Stop ( void );

    void SpectateNext ( CClientPlayer* pIgnore );
    void SpectatePrevious ( CClientPlayer* pIgnore );
    void SetMode ( int iMode );

    bool IsSpectating ( void ) { return m_bSpectating; }
    CClientPlayer* GetTarget ( void ) { return m_pTarget; }

private:
    bool CanSpectate ( CClientPlayer* pPlayer );

    void HideLocalPlayer ( void );
    void ShowWorld ( void );
    void HideWorld ( void );
    void SetTarget ( CClientPlayer* pPlayer );
    void SpectateNobody ( void );

    CClientPlayer* FindNext ( CClientPlayer* pPlayer, CClientPlayer* pIgnore );
    CClientPlayer* FindPrevious ( CClientPlayer* pPlayer, CClientPlayer* pIgnore );
    CClientPlayer* FindFirst ( CClientPlayer* pIgnore );

    CClientManager* m_pManager;
    CClientCamera* m_pCamera;
    CClientPlayerManager* m_pPlayerManager;
    CRanking* m_pRanking;
    int m_iMode;
    int m_iLastMode;
    bool m_bSpectating;
    bool m_bNobody;
    CClientPlayer* m_pTarget;
    unsigned long m_ulNextTime;
    CClientTextDisplay* m_pTextDisplay;
};

#endif
