/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        tracking/CTCPManager.cpp
*  PURPOSE:     TCP socket manager
*
*****************************************************************************/

#include "CTCPManager.h"

template<> CTCPManager * CSingleton< CTCPManager >::m_pSingleton = NULL;

CTCPManager::CTCPManager ( void )
{
    // Init
    m_bInitialized = false;
    m_szLastError [ 0 ] = 0;

    // NULL the array of socket pointers
    memset ( &m_pSocket [ 0 ], NULL, sizeof ( m_pSocket ) );
}


CTCPManager::~CTCPManager ( void )
{
    if ( m_bInitialized )
    {
        // Clean up winsock
        WSACleanup ();
    }

    // Clean up the array of socket pointers
    for ( unsigned int i = 0; i < 255; i++ )
    {
        if ( m_pSocket [ i ] != NULL )
            delete m_pSocket [ i ];
        m_pSocket [ i ] = NULL;
    }
}


void CTCPManager::HandleEvent ( unsigned int uiID, LPARAM lType )
{
    // Call the event handler of the socket with this ID
    if ( m_pSocket [ uiID ] != NULL )
    {
        CTCPSocket* pSocket = m_pSocket [ uiID ];
        pSocket->FireEvent ( lType );
    }
}
