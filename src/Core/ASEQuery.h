/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        ASEQuery.h
*  PURPOSE:     Queries the state of a server with the protocol of the All-Seeing Eye
*
*****************************************************************************/

#ifndef __ASEQUERY_H
#define __ASEQUERY_H

#include <windows.h>
#include <list>

#define ASE_BUFFER_SIZE     10240
#define ASE_MAX_RETRIES     100

// Bits that tell which fields a player has
#define ASE_PLAYER_NICK     0x01
#define ASE_PLAYER_TEAM     0x02
#define ASE_PLAYER_SKIN     0x04
#define ASE_PLAYER_SCORE    0x08
#define ASE_PLAYER_PING     0x10
#define ASE_PLAYER_TIME     0x20

class CASEPlayer
{
public:
    ~CASEPlayer ( void )
    {
        if ( szNick )
            delete [] szNick;
        if ( szTeam )
            delete [] szTeam;
        if ( szSkin )
            delete [] szSkin;
    }

    char*               szNick;
    char*               szTeam;
    char*               szSkin;
    short               sScore;
    short               sPing;
    short               sTime;
};

class CASERule
{
public:
    CASERule ( char* szTheName, char* szTheValue )
    {
        szName = szTheName;
        szValue = szTheValue;
    }

    ~CASERule ( void )
    {
        if ( szName )
            delete [] szName;
        if ( szValue )
            delete [] szValue;
    }

    char*               szName;
    char*               szValue;
};

class CASEQuery
{
public:
                        CASEQuery           ( const char* szHost, unsigned short usPort );
                        ~CASEQuery          ( void );

    void                Pulse               ( void );

    char*                       szGameName;
    char*                       szPort;
    char*                       szName;
    char*                       szGameMode;
    char*                       szMapName;
    char*                       szVersion;
    char*                       szPassworded;
    char*                       szPlayers;
    char*                       szMaxPlayers;
    std::list < CASEPlayer* >   Players;
    std::list < CASERule* >     Rules;
    bool                        bScanning;
    bool                        bFailed;
    unsigned long               ulStartTime;
    unsigned long               ulPing;

private:
    char*               ReadString          ( void );
    bool                CheckHeader         ( void );
    bool                Init                ( void );
    int                 Send                ( const char* pData, int iLength, const char* szHost, unsigned short usPort );
    int                 Receive             ( char* pBuffer, int iLength, char* szHost, unsigned short* pusPort );

    SOCKET                      m_Socket;
    char                        m_szBuffer [ ASE_BUFFER_SIZE ];
    unsigned int                m_uiPosition;
    int                         m_iRetries;
};

#endif
