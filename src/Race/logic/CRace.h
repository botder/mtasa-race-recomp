/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CRace.h
*  PURPOSE:     Race state
*
*****************************************************************************/

#ifndef __CRACE_H
#define __CRACE_H

class CClientGame;

class CRace
{
public:
    CRace ( CClientGame* pClientGame, CClientManager* pManager );
    ~CRace ( void );

    void DoPulse ( void );
    bool ProcessPacket ( char cPacketID, NetBitStreamInterface& bitStream );
    bool ProcessMessage ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam );

    void SetCheckpoint ( int iCheckpoint );

    bool IsWaiting ( void ) { return m_bWaiting; }
    bool IsDead ( void ) { return m_bDead; }
    void SetDead ( bool bDead ) { m_bDead = bDead; }
    void SetFinished ( bool bFinished ) { m_bFinished = bFinished; }
    void ResetSpectateTime ( void ) { m_ulSpectateTime = 0; }

private:
    void CheckpointPulse ( void );
    void UpdateStatus ( void );

    void Packet_ObjectList ( NetBitStreamInterface& bitStream );
    void Packet_ObjectClear ( NetBitStreamInterface& bitStream );
    void Packet_CheckpointAdd ( NetBitStreamInterface& bitStream );
    void Packet_CheckpointClear ( NetBitStreamInterface& bitStream );
    void Packet_CheckpointHit ( NetBitStreamInterface& bitStream );
    void Packet_CheckpointSet ( NetBitStreamInterface& bitStream );
    void Packet_RaceInfo ( NetBitStreamInterface& bitStream );
    void Packet_RaceStart ( NetBitStreamInterface& bitStream );
    void Packet_RaceGo ( NetBitStreamInterface& bitStream );
    void Packet_RaceEnd ( NetBitStreamInterface& bitStream );
    void Packet_PlayerFinish ( NetBitStreamInterface& bitStream );
    void Packet_RaceStop ( NetBitStreamInterface& bitStream );
    void Packet_RankList ( NetBitStreamInterface& bitStream );

    CClientGame* m_pClientGame;
    CClientManager* m_pManager;
    CClientCheckpointManager* m_pCheckpointManager;
    CClientPlayerManager* m_pPlayerManager;
    CClientRadarMarkerManager* m_pRadarMarkerManager;
    CClientTextDisplayManager* m_pTextDisplayManager;
    CSpectator* m_pSpectator;
    int m_iCheckpoint;
    bool m_bCheckpointReady;
    unsigned long m_ulCheckpointRetryTime;
    CClientTextDisplay* m_pCountdownDisplay;
    char m_szStatus [ 128 ];
    int m_iEndReason;
    bool m_bEnding;
    unsigned long m_ulEndTime;
    unsigned char m_ucWinner;
    bool m_bWaiting;
    bool m_bRunning;
    bool m_bFinished;
    bool m_bWeaponsDelayed;
    unsigned long m_ulWeaponsTime;
    bool m_bDead;
    char m_cOldWeather;
    char m_cNewWeather;
    unsigned long m_ulUnknownC8;
    unsigned long m_ulBrokenTime;
    unsigned char m_ucCheckpoints;
    unsigned char m_ucRank;
    bool m_bUnknownD2;
    unsigned long m_ulSpectateTime;
    unsigned long m_ulTimeLimit;
};

#endif
