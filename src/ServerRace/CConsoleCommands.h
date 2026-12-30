/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CConsoleCommands.h
*  PURPOSE:     Console and RCON commands
*
*****************************************************************************/

#ifndef __CCONSOLECOMMANDS_H
#define __CCONSOLECOMMANDS_H

#include <list>

class CGame;
class CMapList;
class CPlayer;
class CPlayerManager;
class CRace;
class CRemoteAdmin;

struct SConsoleCommand
{
    int                     iLevel;
    char                    szName [256];
    char                    szHelp [256];
    bool                    bVisible;
};

class CConsoleCommands
{
public:
                            CConsoleCommands            ( CGame* pGame, CPlayerManager* pPlayerManager, CRemoteAdmin* pRemoteAdmin, CRace* pRace, CMapList* pMapList );
    virtual                 ~CConsoleCommands           ( void );

    void                    SetRemoteAdmin              ( CRemoteAdmin* pRemoteAdmin );

    void                    Add                         ( const char* szName, const char* szHelp, int iLevel );
    void                    Execute                     ( char* szText );
    void                    Process                     ( CPlayer* pPlayer, char* szText, bool bConsole );
    void                    Login                       ( CPlayer* pPlayer, const char* szPassword );
    void                    Kick                        ( CPlayer* pAdmin, CPlayer* pPlayer, bool bConsole, const char* szReason );

private:
    void                    Announce                    ( const char* szText );
    void                    SendText                    ( CPlayer* pPlayer, const char* szText );

    void                    Ban                         ( CPlayer* pAdmin, CPlayer* pPlayer, bool bConsole );
    void                    Mute                        ( CPlayer* pAdmin, CPlayer* pPlayer, bool bMute, bool bConsole );
    void                    Freeze                      ( CPlayer* pAdmin, CPlayer* pPlayer, bool bFreeze, bool bConsole );

    void                    CommandBan                  ( CPlayer* pPlayer, char* szName, bool bConsole );
    void                    CommandMute                 ( CPlayer* pPlayer, char* szName, bool bMute, bool bConsole );
    void                    CommandFreeze               ( CPlayer* pPlayer, char* szName, bool bFreeze, bool bConsole );
    bool                    CommandUnban                ( CPlayer* pPlayer, char* szText, bool bConsole );
    void                    CommandKick                 ( CPlayer* pPlayer, char* szName, bool bConsole );
    void                    CommandStartRace            ( CPlayer* pPlayer, char* szText, bool bConsole );

    void                    GetAdminLevel               ( const char* szName, const char* szPassword, char* szLevel );
    int                     GetLevel                    ( const char* szName );

    CGame*                  m_pGame;
    CPlayerManager*         m_pPlayerManager;
    CRemoteAdmin*           m_pRemoteAdmin;
    CRace*                  m_pRace;
    CMapList*               m_pMapList;
    list < SConsoleCommand* > m_Commands;
};

#endif
