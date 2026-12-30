/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CServer.cpp
*  PURPOSE:     The mod as the server core sees it
*
*****************************************************************************/

#include "StdInc.h"
#include "CServer.h"
#include "CGame.h"

CServerInterface* g_pServerInterface = NULL;
CNetServer* g_pNetServer = NULL;

void CServer::ServerInitialize ( CServerInterface* pServerInterface )
{
    g_pServerInterface = pServerInterface;
    g_pNetServer = pServerInterface->GetNetwork ();
}


bool CServer::ServerStartup ( void )
{
    if ( !m_pGame )
    {
        m_pGame = new CGame;
        return m_pGame->Start ();
    }
    return true;
}


void CServer::ServerShutdown ( void )
{
    if ( m_pGame )
    {
        delete m_pGame;
        m_pGame = NULL;
    }
}


void CServer::GetTag ( char* szBuffer, int iLength )
{
    if ( m_pGame )
    {
        m_pGame->GetTag ( szBuffer, iLength );
    }
}


void CServer::HandleInput ( char* szText )
{
    if ( m_pGame )
    {
        m_pGame->HandleInput ( szText );
    }
}


void CServer::DoPulse ( void )
{
    if ( m_pGame )
    {
        m_pGame->DoPulse ();
    }
}


bool CServer::IsFinished ( void )
{
    if ( m_pGame )
    {
        return m_pGame->IsFinished ();
    }
    return false;
}


CServer::CServer ( void ) throw ()
{
    m_pGame = NULL;
}


CServer::~CServer ( void )
{
    delete m_pGame;
}
