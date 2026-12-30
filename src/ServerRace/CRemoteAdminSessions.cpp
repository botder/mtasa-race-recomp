/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRemoteAdminSessions.cpp
*  PURPOSE:     Remote admin connections
*
*****************************************************************************/

#include "StdInc.h"
#include "CRemoteAdminSessions.h"

int CRemoteAdminSessions::GetID ( sockaddr_in* pAddress )
{
    int iID = -1;
    if ( pAddress )
    {
        map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.begin ();
        for ( ; iter != m_Sessions.end (); iter++ )
        {
            if ( iter->second.bConnected &&
                 strcmp ( iter->second.szIP, inet_ntoa ( pAddress->sin_addr ) ) == 0 &&
                 iter->second.iPort == pAddress->sin_port )
            {
                iID = iter->first;
            }
        }
    }
    return iID;
}

void CRemoteAdminSessions::GetName ( int iID, char* szName )
{
    if ( iID == -1 )
    {
        strcpy ( szName, "Console" );
    }
    else
    {
        map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
        if ( iter != m_Sessions.end () )
        {
            strcpy ( szName, iter->second.szName );
        }
    }
}

sockaddr_in* CRemoteAdminSessions::GetAddress ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        return &iter->second.Address;
    }
    return NULL;
}

bool CRemoteAdminSessions::IsConnected ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        return iter->second.bConnected;
    }
    return false;
}

int CRemoteAdminSessions::Count ( void )
{
    int iCount = 0;
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.begin ();
    for ( ; iter != m_Sessions.end (); iter++ )
    {
        if ( iter->second.bConnected )
        {
            iCount++;
        }
    }
    return iCount;
}

void CRemoteAdminSessions::ResetPings ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        iter->second.iPings = 0;
    }
}

void CRemoteAdminSessions::AddPing ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        iter->second.iPings++;
    }
}

int CRemoteAdminSessions::GetPings ( int iID )
{
    int iPings = 0;
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        iPings = iter->second.iPings;
    }
    return iPings;
}

unsigned long CRemoteAdminSessions::GetLastAction ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        m_ulLastAction = iter->second.ulLastAction;
    }
    return m_ulLastAction;
}

int CRemoteAdminSessions::GetShutdownTime ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        return iter->second.iShutdownTime;
    }
    return 0;
}

bool CRemoteAdminSessions::IsShutdownRequested ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        return iter->second.bShutdownRequested;
    }
    return false;
}

void CRemoteAdminSessions::SetLastAction ( int iID, unsigned long ulTime )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        iter->second.ulLastAction = ulTime;
    }
}

void CRemoteAdminSessions::SetShutdownTime ( int iID, int iTime )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        iter->second.iShutdownTime = iTime;
    }
}

void CRemoteAdminSessions::SetShutdownRequested ( int iID, bool bRequested )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        iter->second.bShutdownRequested = bRequested;
    }
}

int CRemoteAdminSessions::CountIP ( const char* szIP )
{
    int iCount = 0;
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.begin ();
    for ( ; iter != m_Sessions.end (); iter++ )
    {
        if ( strcmp ( szIP, iter->second.szIP ) == 0 )
        {
            iCount++;
        }
    }
    return iCount;
}

int CRemoteAdminSessions::CountName ( const char* szName )
{
    int iCount = 0;
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.begin ();
    for ( ; iter != m_Sessions.end (); iter++ )
    {
        if ( strcmp ( szName, iter->second.szName ) == 0 )
        {
            iCount++;
        }
    }
    return iCount;
}

void CRemoteAdminSessions::Remove ( int iID )
{
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.find ( iID );
    if ( iter != m_Sessions.end () )
    {
        m_Sessions.erase ( iter );
    }
}

CRemoteAdminSessions::~CRemoteAdminSessions ( void )
{
    m_Sessions.erase ( m_Sessions.begin (), m_Sessions.end () );
}

int CRemoteAdminSessions::GetFreeID ( void )
{
    int iID = 0;
    map < int, SRemoteAdminSession > ::iterator iter = m_Sessions.begin ();
    for ( ; iter != m_Sessions.end (); iter++, iID++ )
    {
        if ( iID != iter->first )
        {
            break;
        }
    }
    return iID;
}

CRemoteAdminSessions::CRemoteAdminSessions ( void )
{
    m_ulLastAction = GetTime ();
    m_iTime = time ( NULL );
}

int CRemoteAdminSessions::Add ( sockaddr_in* pAddress, char* szName )
{
    int iID = GetFreeID ();
    if ( iID >= 0 )
    {
        char* szStrippedName = RemoveFormatCharacters ( szName );

        SRemoteAdminSession Session;
        memset ( &Session, 0, sizeof ( SRemoteAdminSession ) );
        strcpy ( Session.szIP, inet_ntoa ( pAddress->sin_addr ) );
        Session.iPort = pAddress->sin_port;
        strcpy ( Session.szName, szStrippedName );
        Session.iID = iID;
        Session.bConnected = true;
        Session.Address = *pAddress;
        Session.iPings = 0;
        Session.ulLastAction = GetTime ();
        Session.bShutdownRequested = false;

        m_Sessions [ iID ] = Session;
    }

    return iID;
}
