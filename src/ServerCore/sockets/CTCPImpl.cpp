/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sockets/CTCPImpl.cpp
*  PURPOSE:     TCP class
*
*****************************************************************************/

#include "CTCPImpl.h"

CTCPImpl::CTCPImpl ( void )
{
    // Init
    m_bInitialized = false;
    m_szLastError [0] = 0;
}


CTCPImpl::~CTCPImpl ( void )
{
    if ( m_bInitialized )
    {
        // Clean up winsock
        WSACleanup ();
    }
}


CTCPClientSocket* CTCPImpl::CreateClient ( void )
{
    // Create the socket and initialize it
    CTCPClientSocketImpl* pSocket = new CTCPClientSocketImpl;
    if ( !pSocket->Initialize () )
    {
        // Copy the error details, delete it and return NULL
        strcpy ( m_szLastError, pSocket->GetLastError () );
        delete pSocket;
        return 0;
    }

    // Return the socket we created
    return pSocket;
}


CTCPServerSocket* CTCPImpl::CreateServer ( void )
{
    // Not implemented
    return 0;
}


void CTCPImpl::DestroyClient ( CTCPClientSocket* pClient )
{
    delete pClient;
}


void CTCPImpl::DestroyServer ( CTCPServerSocket* pServer )
{
    delete pServer;
}


const char* CTCPImpl::GetLastError ( void )
{
    return m_szLastError;
}


bool CTCPImpl::Initialize ( void )
{
    if ( !m_bInitialized )
    {
        // Initialize winsock
        WSADATA Data;
        if ( WSAStartup ( MAKEWORD ( 1, 1 ), &Data ) != 0 )
        {
            strcpy ( m_szLastError, "Unable to initialize Winsock" );
            return false;
        }

        // Confirm that winsock 1.1 is supported
        if ( LOBYTE ( Data.wVersion ) != 1 || HIBYTE ( Data.wVersion ) != 1 )
        {
            strcpy ( m_szLastError, "Winsock 1.1 is unsupported" );
            return false;
        }

        // Success
        m_bInitialized = true;
        return true;
    }

    return true;
}


// Inferred: the shipped file imports one more function before unused code is dropped, and the order of its imports
// fits a Winsock call here. Name and content are unknown, the linker removes the function.
int ListenSocket ( unsigned int uiSocket )
{
    return listen ( uiSocket, 5 );
}


// Dropped by the linker, so not in the program. It stands in for an unknown unused function, see "Inferred parts" in README.md.
int UnusedLeaf ( int a )
{
    return a;
}
