/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CASE.cpp
*  PURPOSE:     All Seeing Eye server listing
*
*****************************************************************************/

#include "StdInc.h"
#include "CASE.h"
#include "CRemoteAdmin.h"
#include "ase/ASEQuerySDK.h"

CASE* CASE::ms_pInstance = NULL;

CASE::CASE ( CMainConfig* pMainConfig, CPlayerManager* pPlayerManager, CRemoteAdmin* pRemoteAdmin, int iPort, char* szAddress )
{
    ms_pInstance = this;

    WSADATA wsaData;
    WSAStartup ( MAKEWORD ( 1, 1 ), &wsaData );

    m_pMainConfig = pMainConfig;
    m_pPlayerManager = pPlayerManager;
    m_pRemoteAdmin = pRemoteAdmin;

    if ( ASEQuery_initialize ( iPort, 1, szAddress ) )
    {
        CLogger::LogPrintf ( "All Seeing Eye listing enabled. Port %d (UDP) must be accessible\n           from the internet\n", iPort + 123 );
    }
    else
    {
        CLogger::ErrorPrintf ( "ERROR: All Seeing Eye registration failed\n" );
    }
}

CASE::~CASE ( void )
{
    ms_pInstance = NULL;
}

void CASE::DoPulse ( void )
{
    ASEQuery_check ();
}

void ASEQuery_wantrules ( void )
{
    ASEQuery_addrule ( "ListenServer", "no" );
}

CASE* CASE::GetInstance ( void )
{
    if ( !ms_pInstance )
    {
        ms_pInstance = new CASE;
    }
    return ms_pInstance;
}

void ASEQuery_wantstatus ( void )
{
    CMainConfig* pMainConfig = CASE::GetInstance ()->m_pMainConfig;
    CPlayerManager* pPlayerManager = CASE::GetInstance ()->m_pPlayerManager;
    CRemoteAdmin* pRemoteAdmin = CASE::GetInstance ()->m_pRemoteAdmin;
    if ( pMainConfig && pPlayerManager )
    {
        int iPassword = 0;
        int iPlayers = 0;
        int iMaxPlayers = 0;
        char szVersion [256] = "";
        char szName [256] = "";
        if ( pMainConfig->m_bHasPassword )
        {
            iPassword = 1;
        }
        sprintf ( szVersion, "1.1" );
        sprintf ( szName, "%s", pMainConfig->m_szServerName );

        iPlayers = pPlayerManager->CountJoined ();
        if ( pRemoteAdmin )
        {
            iMaxPlayers = pRemoteAdmin->GetMaxPlayers ();
        }
        else
        {
            iMaxPlayers = pMainConfig->m_uiMaxPlayers;
        }
        ASEQuery_status ( szName, "MTA:SA", "Race Mod", szVersion, iPassword, iPlayers, iMaxPlayers );
    }
}

void ASEQuery_wantplayers ( void )
{
    CPlayerManager* pPlayerManager = CASE::GetInstance ()->m_pPlayerManager;
    if ( pPlayerManager )
    {
        list < CPlayer* > ::iterator iter = pPlayerManager->IterBegin ();
        for ( ; iter != pPlayerManager->IterEnd (); iter++ )
        {
            if ( (*iter)->IsJoined () )
            {
                const char* szNick = (*iter)->GetNick ();
                char szPing [256] = "";
                sprintf ( szPing, "%u", (*iter)->GetPing () );
                if ( szNick )
                {
                    ASEQuery_addplayer ( szNick, "", "", "0", szPing, "" );
                }
            }
        }
    }
}
