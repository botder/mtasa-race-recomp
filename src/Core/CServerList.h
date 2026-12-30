/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CServerList.h
*  PURPOSE:     List of the game servers, from the master server
*
*****************************************************************************/

#ifndef __CSERVERLIST_H
#define __CSERVERLIST_H

#include <windows.h>
#include <vector>
#include "ASEQuery.h"
#include "CSingleton.h"

#define SERVER_LIST_URL             "http://1mgg.com/affil/mta-1.1"
#define SERVER_LIST_FILE            "serverlist.temp"
#define SERVER_LIST_MAX_QUERIES     20

class CServerListItem
{
public:
    CServerListItem ( unsigned long ulTheAddress, unsigned short usThePort )
    {
        Address.S_un.S_addr = ulTheAddress;
        usPort = usThePort;
        pQuery = NULL;
    }

    ~CServerListItem ( void )
    {
        if ( pQuery )
            delete pQuery;
    }

    void                Query                   ( void );

    in_addr             Address;                // +0x00
    unsigned short      usPort;
    CASEQuery*          pQuery;                 // +0x08
};

class CServerList : public CSingleton < CServerList >
{
public:
                        CServerList             ( void );
                        ~CServerList            ( void );

    bool                Pulse                   ( void );
    bool                Refresh                 ( void );

    int                 GetServerCount          ( void );
    void                GetServerInfo           ( unsigned int uiIndex, char* szName, char* szHost, char* szPing, char* szPlayers, bool* pbLocked );

    const char*         GetStatus               ( void );
    void                SetUpdated              ( bool bUpdated );

private:
    bool                Download                ( void );
    void                Load                    ( void );
    bool                Scan                    ( void );

    bool                m_bChanged;             // +0x00
    float               m_fProgress;
    char                m_szStatus [ 128 ];     // +0x08
    int                 m_iActiveQueries;       // +0x88
    bool                m_bRefresh;
    std::vector < CServerListItem* >    m_Servers;  // +0x90
};

#endif
