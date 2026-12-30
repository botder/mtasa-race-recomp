/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRemoteAdminSessions.h
*  PURPOSE:     Remote admin connections
*
*****************************************************************************/

#ifndef __CREMOTEADMINSESSIONS_H
#define __CREMOTEADMINSESSIONS_H

#include <winsock.h>
#include <map>

struct SRemoteAdminSession
{
    char                    szIP [24];
    int                     iPort;
    char                    szName [20];
    bool                    bConnected;
    int                     iID;
    sockaddr_in             Address;
    int                     iPings;
    unsigned long           ulLastAction;
    int                     iShutdownTime;
    bool                    bShutdownRequested;
};

class CRemoteAdminSessions
{
public:
                            CRemoteAdminSessions        ( void );
                            ~CRemoteAdminSessions       ( void );

    int                     Add                         ( sockaddr_in* pAddress, char* szName );
    void                    Remove                      ( int iID );

    int                     GetID                       ( sockaddr_in* pAddress );
    void                    GetName                     ( int iID, char* szName );
    sockaddr_in*            GetAddress                  ( int iID );
    bool                    IsConnected                 ( int iID );
    int                     Count                       ( void );

    void                    ResetPings                  ( int iID );
    void                    AddPing                     ( int iID );
    int                     GetPings                    ( int iID );

    unsigned long           GetLastAction               ( int iID );
    void                    SetLastAction               ( int iID, unsigned long ulTime );

    int                     GetShutdownTime             ( int iID );
    void                    SetShutdownTime             ( int iID, int iTime );
    bool                    IsShutdownRequested         ( int iID );
    void                    SetShutdownRequested        ( int iID, bool bRequested );

    int                     CountIP                     ( const char* szIP );
    int                     CountName                   ( const char* szName );

private:
    int                     GetFreeID                   ( void );

    map < int, SRemoteAdminSession > m_Sessions;
    unsigned long           m_ulLastAction;
    int                     m_iTime;
};

#endif
