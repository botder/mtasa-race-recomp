/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRemoteAdmin.h
*  PURPOSE:     Remote administration over UDP
*
*****************************************************************************/

#ifndef __CREMOTEADMIN_H
#define __CREMOTEADMIN_H

#include <winsock.h>
#include <list>

class CGame;
class CMapList;
class CPlayer;
class CPlayerManager;
class CRace;
class CRemoteAdminSessions;

struct SRemoteAdminFailure
{
    char                    szIP [22];
    unsigned char           ucAttempts;
};

class CRemoteAdmin
{
public:
                            CRemoteAdmin                ( int iPort, CGame* pGame, CPlayerManager* pPlayerManager, CMapList* pMapList, CRace* pRace, bool bShutdownEnabled, bool* pbQuit, bool bPasswordEnabled, char* szServerPassword, const char* szPassword, unsigned char ucMaxPlayers );
                            ~CRemoteAdmin               ( void );

    void                    PulseShutdown               ( void );
    void                    PulsePings                  ( void );

    bool                    IsDataAvailable             ( long lTimeout );
    int                     Receive                     ( sockaddr_in* pAddress, char* szBuffer, int iLength );
    void                    Send                        ( sockaddr_in* pAddress, const char* szBuffer, int iLength );

    void                    NotifyJoin                  ( unsigned char ucPlayerID );
    void                    NotifyQuit                  ( unsigned char ucPlayerID, unsigned char ucReason );
    void                    NotifyChat                  ( unsigned char ucPlayerID, const char* szText, unsigned char ucType );
    void                    NotifyLogin                 ( unsigned char ucPlayerID, char cLevel, unsigned char ucResult );
    void                    NotifyMute                  ( unsigned char ucPlayerID, unsigned char ucAdminID, bool bMuted );
    void                    NotifyFreeze                ( unsigned char ucPlayerID, unsigned char ucAdminID, bool bFrozen );
    void                    NotifyNick                  ( unsigned char ucPlayerID, const char* szNick );
    void                    NotifyDeath                 ( unsigned char ucPlayerID );
    void                    NotifyPrivateMessage        ( unsigned char ucFromID, unsigned char ucToID, const char* szText );
    void                    NotifyMap                   ( unsigned short usMap, unsigned char ucResult, bool bBroadcast, int iID );
    void                    NotifyFinish                ( unsigned char ucPlayerID );
    void                    NotifySpawn                 ( unsigned char ucPlayerID );

    CRemoteAdminSessions*   GetSessions                 ( void );
    void                    GetName                     ( int iID, char* szName );
    unsigned char           GetMaxPlayers               ( void );
    void                    SetMaxPlayers               ( unsigned char ucMaxPlayers );
    void                    SendMapList                 ( bool bBroadcast, int iID );

    void                    Chat                        ( int iID, char* szText, bool bLog );
    void                    PrivateMessage              ( int iID, unsigned char ucPlayerID, char* szText, bool bAnonymous );
    void                    Ban                         ( int iID, unsigned char ucPlayerID );
    void                    BanIP                       ( int iID, const char* szIP );
    void                    UnbanIP                     ( int iID, const char* szIP );
    void                    Mute                        ( int iID, unsigned char ucPlayerID, bool bMute );
    void                    Freeze                      ( int iID, unsigned char ucPlayerID, bool bFreeze );
    void                    Kick                        ( int iID, unsigned char ucPlayerID );

    void                    ProcessMessage              ( sockaddr_in* pAddress, char* szBuffer );

private:
    bool                    Listen                      ( int iPort, const char* szIP );
    void                    SendPlayerPings             ( void );

    void                    ReplyBanIP                  ( int iID, unsigned char ucResult, char* szIP );
    void                    ReplyUnbanIP                ( int iID, unsigned char ucResult, char* szIP );
    void                    ReplyPrivateMessage         ( int iID, unsigned char ucResult, const char* szText, CPlayer* pPlayer );
    void                    ReplyMute                   ( int iID, unsigned char ucPlayerID, unsigned char ucResult );
    void                    ReplyFreeze                 ( int iID, unsigned char ucPlayerID, unsigned char ucResult );

    void                    ResetFailures               ( const char* szIP );
    void                    AddFailure                  ( const char* szIP );

    CRemoteAdminSessions*   m_pSessions;
    CPlayerManager*         m_pPlayerManager;
    CMapList*               m_pMapList;
    CGame*                  m_pGame;
    CRace*                  m_pRace;
    bool                    m_bPasswordEnabled;
    const char*             m_szPassword;
    char*                   m_szServerPassword;
    bool                    m_bShutdownEnabled;
    sockaddr_in             m_Address;
    bool                    m_bListening;
    int                     m_iBytesReceived;
    int                     m_iBytesSent;
    int                     m_iPort;
    SOCKET                  m_Socket;
    int                     m_iLastPing;
    bool                    m_bShutdownPending;
    bool*                   m_pbQuit;
    unsigned char           m_ucMaxPlayersLimit;
    unsigned char           m_ucMaxPlayers;
    list < SRemoteAdminFailure* > m_Failures;
};

#endif
