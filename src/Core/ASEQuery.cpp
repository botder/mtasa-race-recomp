/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        ASEQuery.cpp
*  PURPOSE:     Queries the state of a server with the protocol of the All-Seeing Eye
*
*****************************************************************************/

#include "StdInc.h"

char* CASEQuery::ReadString ( void )
{
    // The first byte is the length, including itself
    char cLength = m_szBuffer [ m_uiPosition++ ];
    int iLength = cLength;
    char* szString = new char [ iLength ];
    szString [ iLength - 1 ] = 0;
    memcpy ( szString, &m_szBuffer [ m_uiPosition ], iLength - 1 );
    m_uiPosition += iLength - 1;
    return szString;
}


bool CASEQuery::CheckHeader ( void )
{
    return ( m_szBuffer [ m_uiPosition++ ] == 'E' &&
             m_szBuffer [ m_uiPosition++ ] == 'Y' &&
             m_szBuffer [ m_uiPosition++ ] == 'E' &&
             m_szBuffer [ m_uiPosition++ ] == '1' );
}


bool CASEQuery::Init ( void )
{
    WSADATA WsaData;
    if ( WSAStartup ( MAKEWORD ( 2, 0 ), &WsaData ) != 0 )
        return false;

    m_Socket = socket ( AF_INET, SOCK_DGRAM, IPPROTO_UDP );
    if ( ( int ) m_Socket < 0 )
        return false;

    // Don't block
    unsigned long ulNonBlocking = 1;
    ioctlsocket ( m_Socket, FIONBIO, &ulNonBlocking );
    return true;
}


int CASEQuery::Send ( const char* pData, int iLength, const char* szHost, unsigned short usPort )
{
    sockaddr_in Address;
    memset ( &Address, 0, sizeof ( Address ) );
    Address.sin_family = AF_INET;

    hostent* pHost = gethostbyname ( szHost );
    if ( !pHost )
        return -666;

    Address.sin_addr = *( in_addr* ) pHost->h_addr_list [ 0 ];
    Address.sin_port = htons ( usPort );

    int iSent = sendto ( m_Socket, pData, iLength, 0, ( sockaddr* ) &Address, sizeof ( Address ) );
    return iSent == iLength ? 0 : iSent;
}


int CASEQuery::Receive ( char* pBuffer, int iLength, char* szHost, unsigned short* pusPort )
{
    sockaddr_in Address;
    int iAddressLength = sizeof ( Address );

    int iReceived = recvfrom ( m_Socket, pBuffer, iLength, MSG_PARTIAL, ( sockaddr* ) &Address, &iAddressLength );
    if ( iReceived < 0 )
    {
        WSAGetLastError ();
        return iReceived;
    }

    szHost = inet_ntoa ( Address.sin_addr );
    *pusPort = ntohs ( Address.sin_port );
    return iReceived;
}


CASEQuery::~CASEQuery ( void )
{
    std::list < CASEPlayer* > ::iterator iterPlayers = Players.begin ();
    for ( ; iterPlayers != Players.end (); iterPlayers++ )
    {
        delete *iterPlayers;
    }

    std::list < CASERule* > ::iterator iterRules = Rules.begin ();
    for ( ; iterRules != Rules.end (); iterRules++ )
    {
        delete *iterRules;
    }

    if ( szGameName )
        delete [] szGameName;
    if ( szPort )
        delete [] szPort;
    if ( szName )
        delete [] szName;
    if ( szGameMode )
        delete [] szGameMode;
    if ( szMapName )
        delete [] szMapName;
    if ( szVersion )
        delete [] szVersion;
    if ( szPassworded )
        delete [] szPassworded;
    if ( szPlayers )
        delete [] szPlayers;
    if ( szMaxPlayers )
        delete [] szMaxPlayers;
}


void CASEQuery::Pulse ( void )
{
    unsigned short usPort;
    int iLength = Receive ( m_szBuffer, ASE_BUFFER_SIZE, NULL, &usPort );
    if ( iLength <= 0 )
    {
        if ( ++m_iRetries > ASE_MAX_RETRIES )
        {
            bFailed = true;
            bScanning = false;
        }
    }
    else
    {
        bScanning = false;
        ulPing = timeGetTime () - ulStartTime;

        if ( CheckHeader () )
        {
            szGameName = ReadString ();
            szPort = ReadString ();
            szName = ReadString ();
            szGameMode = ReadString ();
            szMapName = ReadString ();
            szVersion = ReadString ();
            szPassworded = ReadString ();
            szPlayers = ReadString ();
            szMaxPlayers = ReadString ();

            // The rules end with an empty string
            while ( m_uiPosition < iLength )
            {
                if ( m_szBuffer [ m_uiPosition ] == 1 )
                {
                    m_uiPosition++;
                    break;
                }

                // The arguments are evaluated from right to left: the value comes first
                CASERule* pRule = new CASERule ( ReadString (), ReadString () );
                Rules.push_back ( pRule );
            }

            while ( m_uiPosition < iLength )
            {
                char cFlags = m_szBuffer [ m_uiPosition++ ];
                CASEPlayer* pPlayer = new CASEPlayer;

                if ( cFlags & ASE_PLAYER_NICK )
                    pPlayer->szNick = ReadString ();
                if ( cFlags & ASE_PLAYER_TEAM )
                    pPlayer->szTeam = ReadString ();
                if ( cFlags & ASE_PLAYER_SKIN )
                    pPlayer->szSkin = ReadString ();
                if ( cFlags & ASE_PLAYER_SCORE )
                    pPlayer->sScore = atoi ( ReadString () );
                if ( cFlags & ASE_PLAYER_PING )
                    pPlayer->sPing = atoi ( ReadString () );
                if ( cFlags & ASE_PLAYER_TIME )
                    pPlayer->sTime = atoi ( ReadString () );

                Players.push_back ( pPlayer );
            }
        }
        else
        {
            bFailed = true;
        }
    }
}


CASEQuery::CASEQuery ( const char* szHost, unsigned short usPort )
{
    m_uiPosition = 0;
    bScanning = true;
    bFailed = false;
    m_iRetries = 0;
    szGameName = NULL;
    szPort = NULL;
    szName = NULL;
    szGameMode = NULL;
    szMapName = NULL;
    szVersion = NULL;
    szPassworded = NULL;
    szPlayers = NULL;
    szMaxPlayers = NULL;

    Init ();
    ulStartTime = timeGetTime ();
    Send ( "s", 1, szHost, usPort );
    Pulse ();
}
