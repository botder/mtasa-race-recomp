/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CClientGame.h
*  PURPOSE:     Main game class
*
*****************************************************************************/

// The layout and the packets come from the shipped file, names are inferred

#ifndef __CCLIENTGAME_H
#define __CCLIENTGAME_H

class CAdmin;
class CClientPickups;
class CMapInfo;
class CNetAPI;
class CPacketHandler57;
class CPacketHandler65;
class CRace;
class CRanking;
class CScoreboard;
class CSpectator;

// Verification module that core.dll or the server provides
class CVerifyModule
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Process ( const char* pData, unsigned int uiLength ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual int GetMaximumLength ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual void Unknown30 ( void ) = 0;
    virtual void Unknown34 ( bool bUnknown ) = 0;

    static void Cleanup ( void );
};

class CRaceList
{
public:
    CRaceList ( void ) {};
    ~CRaceList ( void ) { DeleteAll (); }

    list < char* > ::const_iterator IterBegin ( void ) { return m_List.begin (); }
    list < char* > ::const_iterator IterEnd ( void ) { return m_List.end (); }

    void Add ( const char* szName );
    void DeleteAll ( void );
    bool ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );

private:
    list < char* > m_List;
};

class CIgnoreList
{
public:
    void Add ( CClientPlayer* pPlayer ) { m_List.push_back ( pPlayer ); }
    void Remove ( CClientPlayer* pPlayer ) { m_List.remove ( pPlayer ); }

    bool Exists ( CClientPlayer* pPlayer );

private:
    list < CClientPlayer* > m_List;
};

#include "CAdmin.h"
#include "CClientPickups.h"
#include "CMapInfo.h"
#include "CNetAPI.h"
#include "CPacketHandlers.h"
#include "CRace.h"
#include "CRanking.h"
#include "CScoreboard.h"
#include "CSpectator.h"

class CClientGame
{
public:
    CClientGame ( void );
    ~CClientGame ( void );

    bool StartGame ( const char* szNick, const char* szHost, unsigned int uiPort, const char* szPassword );
    void DoPulse ( void );
    void HandleException ( CExceptionInformation* pExceptionInformation );

    bool IsGameInitialized ( void ) { return m_bGameInitialized; }
    bool IsJoined ( void ) { return m_bJoined; }
    bool IsGameStarted ( void ) { return m_bGameStarted; }
    const char* GetHost ( void ) { return m_szHost; }
    unsigned short GetPort ( void ) { return m_usPort; }
    const char* GetNick ( void ) { return m_szNick; }
    const char* GetModRoot ( void ) { return m_szModRoot; }

    CClientManager* GetManager ( void ) { return m_pManager; }
    CRaceList* GetRaceList ( void ) { return m_pRaceList; }
    CIgnoreList* GetIgnoreList ( void ) { return m_pIgnoreList; }
    CAdmin* GetAdmin ( void ) { return m_pAdmin; }
    CSpectator* GetSpectator ( void ) { return m_pSpectator; }
    CRanking* GetRanking ( void ) { return m_pRanking; }
    CScoreboard* GetScoreboard ( void ) { return m_pScoreboard; }
    CPickupManager* GetPickupManager ( void ) { return m_pPickupManager; }
    CRace* GetRace ( void ) { return m_pRace; }
    CVerifyModule* GetModule ( void ) { return m_pModule; }

    bool GetDebugPools ( void ) { return m_bDebugPools; }
    void SetDebugPools ( bool bDebugPools ) { m_bDebugPools = bDebugPools; }

    void HideSpawnDisplay ( void );

private:
    void InitializeGame ( void );
    void DrawNametags ( void );
    void SendJoin ( void );

    bool ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );
    bool ProcessMessage ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
    {
        if ( m_pRace->ProcessMessage ( hWnd, uMsg, wParam, lParam ) )
        {
            return true;
        }

        return m_pVote->ProcessMessage ( uMsg, wParam, lParam );
    }

    static bool Static_ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );
    static bool Static_ProcessMessage ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam );

    void Packet_ServerJoinReply ( NetBitStreamInterface& bitStream );
    void Packet_ServerJoinComplete ( NetBitStreamInterface& bitStream );
    void Packet_PlayerList ( NetBitStreamInterface& bitStream );
    void Packet_PlayerQuit ( NetBitStreamInterface& bitStream );
    void Packet_PlayerSay ( NetBitStreamInterface& bitStream );
    void Packet_PrivateMessage ( NetBitStreamInterface& bitStream );
    void Packet_PlayerSpawn ( NetBitStreamInterface& bitStream );
    void Packet_PlayerRespawn ( NetBitStreamInterface& bitStream );
    void Packet_PlayerUnfreeze ( NetBitStreamInterface& bitStream );
    void Packet_PlayerDied ( NetBitStreamInterface& bitStream );
    void Packet_PlayerChangeNick ( NetBitStreamInterface& bitStream );
    void Packet_PlayerSpawnTime ( NetBitStreamInterface& bitStream );
    void Packet_PlayerPings ( NetBitStreamInterface& bitStream );
    void Packet_VoteStart ( NetBitStreamInterface& bitStream );
    void Packet_VoteStop ( NetBitStreamInterface& bitStream );
    void Packet_VoteResult ( NetBitStreamInterface& bitStream );
    void Packet_ModuleData ( NetBitStreamInterface& bitStream );
    void Packet_ServerText ( NetBitStreamInterface& bitStream );
    void Packet_ServerDisconnected ( NetBitStreamInterface& bitStream );

    bool m_bGameStarted;
    char* m_szHost;
    unsigned short m_usPort;
    unsigned long m_ulConnectTime;
    bool m_bConnected;
    bool m_bGameInitialized;
    bool m_bJoined;
    bool m_bJoinSent;
    unsigned long m_ulVerifyTime;
    CClientManager* m_pManager;
    CClientCheckpointManager* m_pCheckpointManager;
    CClientObjectManager* m_pObjectManager;
    CClientPlayerManager* m_pPlayerManager;
    CClientRadarMarkerManager* m_pRadarMarkerManager;
    CClientTextDisplayManager* m_pTextDisplayManager;
    CClientVehicleManager* m_pVehicleManager;
    CClientVote* m_pVote;
    CMapInfo* m_pMapInfo;
    CClientPickups* m_pPickups;
    CPickupManager* m_pPickupManager;
    CRanking* m_pRanking;
    CScoreboard* m_pScoreboard;
    CRaceList* m_pRaceList;
    CSpectator* m_pSpectator;
    CClientScreenshot* m_pScreenshot;
    CIgnoreList* m_pIgnoreList;
    CPacketHandler65* m_pPacketHandler65;
    bool m_bUnknown60;
    bool m_bUnknown61;
    unsigned char m_ucLocalID;
    CPacketHandler57* m_pPacketHandler57;
    CAdmin* m_pAdmin;
    CNetAPI* m_pNetAPI;
    CRace* m_pRace;
    CVerifyModule* m_pModule;
    CClientTextDisplay* m_pSpawnDisplay;
    unsigned long m_ulSpawnTime;
    char m_szNick [ 33 ];
    char m_szModRoot [ MAX_PATH ];
    bool m_bDebugPools;
};

#endif
