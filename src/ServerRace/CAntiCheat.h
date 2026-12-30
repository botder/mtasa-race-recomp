/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CAntiCheat.h
*  PURPOSE:     Anti-cheat
*
*****************************************************************************/

#ifndef __CANTICHEAT_H
#define __CANTICHEAT_H

class CAntiCheatCheck;
class CAntiCheatDefinitions;
class CConsoleCommands;
class CGame;
class CPacket;
class CPacket67;
class CPacket68;
class CPlayer;
class CPlayerManager;
class CRace;
struct SPacket67Item;

class CAntiCheat
{
public:
                            CAntiCheat                  ( CGame* pGame, CPlayerManager* pPlayerManager, CRace* pRace, CConsoleCommands* pConsoleCommands );
                            ~CAntiCheat                 ( void );

    bool                    Load                        ( const char* szFilename );
    void                    DoPulse                     ( void );
    bool                    ProcessPacket               ( CPacket& Packet );

    void                    SetEnabled                  ( bool bEnabled )                                           { m_bEnabled = bEnabled; };

private:
    bool                    SendChecks                  ( CPlayer* pPlayer, bool bJoin );
    void                    ProcessResponses            ( CPacket67& Packet );
    void                    ProcessCheatReport          ( CPacket68& Packet );
    bool                    CheckResponses              ( CPlayer* pPlayer, CPacket67& Packet );
    bool                    CheckResponse               ( CAntiCheatCheck& Check, SPacket67Item& Response );

    CGame*                  m_pGame;
    CPlayerManager*         m_pPlayerManager;
    CRace*                  m_pRace;
    CConsoleCommands*       m_pConsoleCommands;
    CAntiCheatDefinitions*  m_pDefinitions;
    bool                    m_bEnabled;
};

#endif
