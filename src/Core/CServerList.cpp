/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CServerList.cpp
*  PURPOSE:     List of the game servers, from the master server
*
*****************************************************************************/

#include "StdInc.h"

// curl.h only knows this type from winsock2.h
typedef int socklen_t;
#include <curl/curl.h>

template<> CServerList * CSingleton < CServerList >::m_pSingleton = NULL;

// Buffer for the download
char* g_pBuffer = NULL;
unsigned int g_uiBufferSize = 0;
unsigned int g_uiBufferUsed = 0;

static size_t WriteCallback ( void* pData, size_t size, size_t count, void* pUserData )
{
    size_t sizeData = size * count;

    // Need a bigger buffer?
    if ( g_uiBufferUsed + sizeData > g_uiBufferSize )
    {
        if ( sizeData > 50 )
            g_uiBufferSize += sizeData * 2;
        else
            g_uiBufferSize += 50;

        g_pBuffer = ( char* ) realloc ( g_pBuffer, g_uiBufferSize );
    }

    // Append the data
    memcpy ( &g_pBuffer [g_uiBufferUsed], pData, sizeData );
    g_uiBufferUsed += sizeData;
    return sizeData;
}


bool CServerList::Download ( void )
{
    g_pBuffer = NULL;
    g_uiBufferSize = 0;
    g_uiBufferUsed = 0;

    // Download the list
    CURL* pCurl = curl_easy_init ();
    curl_easy_setopt ( pCurl, CURLOPT_URL, SERVER_LIST_URL );
    curl_easy_setopt ( pCurl, CURLOPT_WRITEFUNCTION, WriteCallback );
    curl_easy_setopt ( pCurl, CURLOPT_FAILONERROR, 1 );
    g_pBuffer = ( char* ) malloc ( 50 );
    g_uiBufferSize = 50;
    curl_easy_perform ( pCurl );

    // Write it into a file
    FILE* pFile = fopen ( SERVER_LIST_FILE, "wb" );
    if ( pFile )
    {
        fwrite ( g_pBuffer, 1, g_uiBufferUsed, pFile );
        fclose ( pFile );
        return true;
    }

    free ( g_pBuffer );
    return false;
}


const char* CServerList::GetStatus ( void )
{
    return m_szStatus;
}


void CServerList::SetUpdated ( bool bUpdated )
{
    m_bChanged = !bUpdated;
}


int CServerList::GetServerCount ( void )
{
    return m_Servers.size ();
}


void CServerListItem::Query ( void )
{
    unsigned int uiByte4 = Address.S_un.S_addr >> 24;
    unsigned int uiByte3 = ( Address.S_un.S_addr >> 16 ) & 0xFF;
    unsigned int uiByte2 = ( Address.S_un.S_addr >> 8 ) & 0xFF;
    unsigned int uiByte1 = Address.S_un.S_addr & 0xFF;

    char szAddress [50];
    _snprintf ( szAddress, 49, "%u.%u.%u.%u", uiByte1, uiByte2, uiByte3, uiByte4 );

    pQuery = new CASEQuery ( szAddress, usPort );
}


bool CServerList::Scan ( void )
{
    int iFinished = 0;
    bool bChanged = false;

    std::vector < CServerListItem* > ::iterator iter = m_Servers.begin ();
    for ( ; iter != m_Servers.end (); iter++ )
    {
        CASEQuery* pQuery = (*iter)->pQuery;
        if ( pQuery && !pQuery->bScanning )
        {
            iFinished++;
        }

        if ( pQuery && pQuery->bScanning )
        {
            pQuery->Pulse ();
            if ( !pQuery->bScanning )
            {
                m_iActiveQueries--;
                bChanged = true;
            }
        }
        else if ( m_iActiveQueries < SERVER_LIST_MAX_QUERIES && !pQuery )
        {
            (*iter)->Query ();
            m_iActiveQueries++;
        }
    }

    // Update the progress
    int iCount = m_Servers.size ();
    if ( iCount != 0 )
        m_fProgress = static_cast < float > ( iFinished / iCount );
    else
        m_fProgress = 0;

    // Tell whether the list changed
    static int iPreviousCount = -1;
    if ( ( m_iActiveQueries == 0 && bChanged ) || ( iCount == 0 && iPreviousCount != 0 ) )
    {
        iPreviousCount = iCount;
        return true;
    }

    iPreviousCount = iCount;
    return false;
}


bool CServerList::Pulse ( void )
{
    return Scan ();
}


void CServerList::GetServerInfo ( unsigned int uiIndex, char* szName, char* szHost, char* szPing, char* szPlayers, bool* pbLocked )
{
    if ( uiIndex < m_Servers.size () )
    {
        CServerListItem* pServer = m_Servers [uiIndex];

        char szAddress [50];
        _snprintf ( szAddress, 49, "%u.%u.%u.%u", pServer->Address.S_un.S_addr & 0xFF, ( pServer->Address.S_un.S_addr >> 8 ) & 0xFF, ( pServer->Address.S_un.S_addr >> 16 ) & 0xFF, pServer->Address.S_un.S_addr >> 24 );

        if ( pServer->pQuery && !pServer->pQuery->bScanning && !pServer->pQuery->bFailed )
        {
            strcpy ( szName, pServer->pQuery->szName );
            _snprintf ( szHost, 50, "%s:%s", szAddress, pServer->pQuery->szPort );
            _itoa ( pServer->pQuery->ulPing, szPing, 10 );
            _snprintf ( szPlayers, 50, "%d/%s", pServer->pQuery->Players.size (), pServer->pQuery->szMaxPlayers );
            *pbLocked = ( pServer->pQuery->szPassworded [0] == '1' );
        }
        else
        {
            strcpy ( szName, "<unscanned>" );
            szHost [0] = 0;
            szPing [0] = 0;
            szPlayers [0] = 0;
            *pbLocked = false;
        }
    }
}


CServerList::~CServerList ( void )
{
}


CServerList::CServerList ( void )
{
    m_bChanged = false;
    m_fProgress = 0;
    m_szStatus [0] = 0;
    m_iActiveQueries = 0;
}


void CServerList::Load ( void )
{
    if ( m_bRefresh )
    {
        m_bRefresh = false;

        // Remove the old servers
        std::vector < CServerListItem* > ::iterator iter = m_Servers.begin ();
        for ( ; iter != m_Servers.end (); iter++ )
        {
            if ( *iter )
                delete *iter;
        }
        m_Servers.clear ();

        // Read the file: the number of servers, then address and port of each server
        FILE* pFile = fopen ( SERVER_LIST_FILE, "rb" );
        if ( pFile )
        {
            unsigned short usCount = 0;
            if ( fread ( &usCount, 1, 2, pFile ) == 2 )
            {
                for ( int i = 0; i < usCount; i++ )
                {
                    unsigned long ulAddress = 0;
                    unsigned short usPort = 0;
                    if ( fread ( &ulAddress, 1, 4, pFile ) != 4 )
                        break;
                    if ( fread ( &usPort, 1, 2, pFile ) != 2 )
                        break;
                    if ( ulAddress == 0 )
                        break;

                    usPort = htons ( usPort );
                    m_Servers.push_back ( new CServerListItem ( ulAddress, usPort ) );
                }
            }
            fclose ( pFile );
        }

        Scan ();
    }
}


bool CServerList::Refresh ( void )
{
    m_bRefresh = true;

    remove ( SERVER_LIST_FILE );
    if ( Download () )
    {
        Load ();
        remove ( SERVER_LIST_FILE );
        return true;
    }

    return false;
}
