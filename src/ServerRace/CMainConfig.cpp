/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMainConfig.cpp
*  PURPOSE:     Server settings from the config file
*
*****************************************************************************/

#include "StdInc.h"

CMainConfig::CMainConfig ( const char* szFilename )
{
    m_pFile = new CConfigFile ( szFilename );
    strcpy ( m_szFilename, szFilename );

    m_szServerName [0] = 0;
    m_usServerPort = 0;
    m_uiMaxPlayers = 0;
    m_bHasPassword = false;
    m_szPassword [0] = 0;
    m_bASE = false;
    m_bAdminServer = false;
    m_usAdminPort = 0;
    m_szAdminPassword [0] = 0;
    m_bAllowAdminShutdown = false;
    m_bHasLogFile = false;
    m_szLogFile [0] = 0;
    m_bAntiCheatEnabled = true;
    m_bAutoUpdateAntiCheat = true;
    m_bInstantVoteMapEnabled = false;
    m_fInstantVoteMapPercentage = 0.8f;
    m_ulInstantVoteMapTimeDelay = 90000;
    m_ulInstantVoteMapGlobalTimeDelay = 60000;
    m_ulDefaultRespawnTime = 10000;
    m_ulDefaultMapDuration = 600000;
    m_ulMaxMapDuration = 1200000;
    m_bMapNominationEnabled = true;
    m_uiMaxNominationMaps = 4;
    m_bIncludeLastMapInNomination = true;
}


bool CMainConfig::Load ( void )
{
    char szBuffer [256];

    if ( !m_pFile->IsOpen () )
    {
        CLogger::ErrorPrintf ( "Server config file not found\n" );
        return false;
    }

    if ( !m_pFile->GetValue ( "ServerName", m_szServerName ) )
    {
        CLogger::ErrorPrintf ( "Server name not specified in config file\n" );
        return false;
    }

    if ( m_pFile->GetValue ( "ServerPort", szBuffer ) )
    {
        if ( IsNumericString ( szBuffer ) )
        {
            int iPort = atoi ( szBuffer );
            if ( iPort > 0 && iPort < 65536 )
            {
                m_usServerPort = iPort;
            }
            else
            {
                CLogger::ErrorPrintf ( "Server port must be between 1 and 65535. (Port specified: %d)\n", atoi ( szBuffer ) );
                return false;
            }
        }
        else
        {
            CLogger::ErrorPrintf ( "Server port must be a numerical value. (Port specified: %s)\n", szBuffer );
            return false;
        }
    }
    else
    {
        CLogger::ErrorPrintf ( "Server port not specified in config file\n" );
        return false;
    }

    if ( m_pFile->GetValue ( "MaxPlayers", szBuffer ) )
    {
        if ( IsNumericString ( szBuffer ) )
        {
            int iMaxPlayers = atoi ( szBuffer );
            if ( iMaxPlayers > 0 )
            {
                if ( iMaxPlayers <= 40 )
                {
                    m_uiMaxPlayers = iMaxPlayers;
                }
                else
                {
                    CLogger::ErrorPrintf ( "Max players must not exceed 32. (Max players specified: %i)\n", iMaxPlayers );
                    return false;
                }
            }
            else
            {
                CLogger::ErrorPrintf ( "Max players must be above 0. (Max players specified: %i)\n", iMaxPlayers );
                return false;
            }
        }
        else
        {
            CLogger::ErrorPrintf ( "Max players must be a numerical value. (Max players specified: %s)\n", szBuffer );
            return false;
        }
    }
    else
    {
        CLogger::ErrorPrintf ( "Max players not specified in config file\n " );
        return false;
    }

    if ( m_pFile->GetValue ( "AdminServer", szBuffer ) )
    {
        if ( atoi ( szBuffer ) == 1 )
        {
            m_bAdminServer = true;

            if ( m_pFile->GetValue ( "AdminPort", szBuffer ) )
            {
                if ( IsNumericString ( szBuffer ) )
                {
                    int iPort = atoi ( szBuffer );
                    if ( iPort > 0 && iPort < 65536 )
                    {
                        m_usAdminPort = iPort;
                    }
                    else
                    {
                        CLogger::ErrorPrintf ( "Admin port must be between 1 and 65535. (Port specified: %i)\n", iPort );
                        return false;
                    }
                }
                else
                {
                    CLogger::ErrorPrintf ( "Admin port must be a numerical value. (Port specified: %s)\n", szBuffer );
                    return false;
                }
            }
            else
            {
                CLogger::ErrorPrintf ( "Admin port not specified in config file\n" );
                return false;
            }

            if ( !m_pFile->GetValue ( "AdminPass", m_szAdminPassword ) )
            {
                CLogger::ErrorPrintf ( "Admin password not specified in config file\n" );
                return false;
            }

            if ( m_pFile->GetValue ( "AllowAdminShutdown", szBuffer ) )
            {
                m_bAllowAdminShutdown = ( atoi ( szBuffer ) == 1 );
            }
        }
    }

    if ( m_pFile->GetValue ( "ASE", szBuffer ) )
    {
        m_bASE = ( atoi ( szBuffer ) == 1 );
    }

    if ( m_pFile->GetValue ( "AntiCheatEnabled", szBuffer ) )
    {
        m_bAntiCheatEnabled = ( atoi ( szBuffer ) == 1 );
    }

    if ( m_pFile->GetValue ( "AutoUpdateAntiCheat", szBuffer ) )
    {
        m_bAutoUpdateAntiCheat = ( atoi ( szBuffer ) == 1 );
    }

    if ( m_pFile->GetValue ( "ServerPassword", m_szPassword ) )
    {
        m_bHasPassword = strlen ( m_szPassword ) > 0;
    }

    m_bHasLogFile = m_pFile->GetValue ( "LogFile", m_szLogFile );

    if ( m_pFile->GetValue ( "InstantVoteMapEnabled", szBuffer ) )
    {
        m_bInstantVoteMapEnabled = ( atoi ( szBuffer ) == 1 );
    }

    if ( m_pFile->GetValue ( "InstantVoteMapPercentage", szBuffer ) )
    {
        m_fInstantVoteMapPercentage = static_cast < float > ( atof ( szBuffer ) * 0.01 );
    }

    if ( m_pFile->GetValue ( "InstantVoteMapTimeDelay", szBuffer ) )
    {
        m_ulInstantVoteMapTimeDelay = atol ( szBuffer ) * 1000;
    }

    if ( m_pFile->GetValue ( "InstantVoteMapGlobalTimeDelay", szBuffer ) )
    {
        m_ulInstantVoteMapGlobalTimeDelay = atol ( szBuffer ) * 1000;
    }

    if ( m_pFile->GetValue ( "DefaultRespawnTime", szBuffer ) )
    {
        m_ulDefaultRespawnTime = atol ( szBuffer ) * 1000;
    }

    if ( m_pFile->GetValue ( "DefaultMapDuration", szBuffer ) )
    {
        m_ulDefaultMapDuration = atol ( szBuffer ) * 1000;
    }

    if ( m_pFile->GetValue ( "MaxMapDuration", szBuffer ) )
    {
        m_ulMaxMapDuration = atol ( szBuffer ) * 1000;
    }

    if ( m_pFile->GetValue ( "MapNominationEnabled", szBuffer ) )
    {
        m_bMapNominationEnabled = ( atoi ( szBuffer ) == 1 );
    }

    if ( m_pFile->GetValue ( "MaxNominationMaps", szBuffer ) )
    {
        m_uiMaxNominationMaps = atoi ( szBuffer );
        if ( m_uiMaxNominationMaps < 2 || m_uiMaxNominationMaps > 8 )
        {
            CLogger::ErrorPrintf ( "MaxNominationMaps must be in the range 2-8.\n" );
            return false;
        }
    }

    if ( m_pFile->GetValue ( "IncludeLastMapInNomination", szBuffer ) )
    {
        m_bIncludeLastMapInNomination = ( atoi ( szBuffer ) == 1 );
    }

    int iAdmins = m_pFile->GetCount ( "Admin" );
    if ( iAdmins > 0 )
    {
        for ( int i = 1; i <= iAdmins; i++ )
        {
            char szAdmin [256];
            if ( m_pFile->GetValue ( "Admin", szAdmin, i ) )
            {
                strtok ( szAdmin, " " );
                strtok ( NULL, " " );
                char* szLevel = strtok ( NULL, " " );
                if ( !szLevel )
                {
                    CLogger::ErrorPrintf ( "Admin %d is an invalid format\n", i );
                    return false;
                }

                if ( atoi ( szLevel ) < 0 || atoi ( szLevel ) > 5 || strlen ( szLevel ) != 1 )
                {
                    CLogger::ErrorPrintf ( "Admin %d has an invalid admin-level\n", i );
                    return false;
                }
            }
            else
            {
                CLogger::ErrorPrintf ( "Admin %d has no values specified\n", i );
                return false;
            }
        }
    }

    return true;
}


bool CMainConfig::LoadCommands ( CConsoleCommands* pCommands )
{
    bool bMute = false;
    bool bUnmute = false;
    bool bKick = false;
    bool bBan = false;
    bool bRemoteAdmins = false;
    bool bStartRace = false;
    bool bFreeze = false;
    bool bUnfreeze = false;
    bool bUnban = false;

    if ( pCommands )
    {
        int iCommands = m_pFile->GetCount ( "rcon" );
        for ( int i = 1; i <= iCommands; i++ )
        {
            char szLine [256] = "";
            m_pFile->GetValue ( "rcon", szLine, i );
            strtok ( szLine, " " );
            char* szLevel = strtok ( NULL, " " );
            if ( !szLevel )
            {
                CLogger::ErrorPrintf ( "RCON command %d has an invalid level definition\n", i );
                return false;
            }

            int iLevel = atoi ( szLevel );
            if ( iLevel >= 0 && iLevel <= 5 && strlen ( szLevel ) == 1 )
            {
                if ( strcmp ( szLine, "help" ) == 0 )
                {
                    pCommands->Add ( "help", "help : (void)\n", iLevel );
                }
                else if ( strcmp ( szLine, "mute" ) == 0 )
                {
                    bMute = true;
                    pCommands->Add ( "mute", "mute <name/ID> : (string)\n", iLevel );
                }
                else if ( strcmp ( szLine, "unmute" ) == 0 )
                {
                    bUnmute = true;
                    pCommands->Add ( "unmute", "unmute <name/ID> : (string)\n", iLevel );
                }
                else if ( strcmp ( szLine, "freeze" ) == 0 )
                {
                    bFreeze = true;
                    pCommands->Add ( "freeze", "freeze <name/ID> : (string)\n", iLevel );
                }
                else if ( strcmp ( szLine, "unfreeze" ) == 0 )
                {
                    bUnfreeze = true;
                    pCommands->Add ( "unfreeze", "unfreeze <name/ID> : (string)\n", iLevel );
                }
                else if ( strcmp ( szLine, "kick" ) == 0 )
                {
                    bKick = true;
                    pCommands->Add ( "kick", "kick <name/ID> : (string)\n", iLevel );
                }
                else if ( strcmp ( szLine, "ban" ) == 0 )
                {
                    bBan = true;
                    pCommands->Add ( "ban", "ban <name/ID> : (string)\n", iLevel );
                }
                else if ( strcmp ( szLine, "remote_admins" ) == 0 )
                {
                    bRemoteAdmins = true;
                    pCommands->Add ( "remote_admins", "remote_admins : (void)\n", iLevel );
                }
                else if ( strcmp ( szLine, "startrace" ) == 0 )
                {
                    bStartRace = true;
                    pCommands->Add ( "startrace", "startrace <race name> : (string)\n", iLevel );
                }
                else if ( strcmp ( szLine, "unban" ) == 0 )
                {
                    bUnban = true;
                    pCommands->Add ( "unban", "unban <ip> : (string)\n", iLevel );
                }
            }
            else
            {
                CLogger::ErrorPrintf ( "RCON command %d has an invalid admin-level\n", i );
                return false;
            }
        }
    }

    pCommands->Add ( "say", "say : (string)\n", 1 );
    pCommands->Add ( "help", "help : (void)\n", 1 );

    if ( !bMute && pCommands )
    {
        pCommands->Add ( "mute", "mute <name/ID> : (string)\n", 1 );
    }

    if ( !bUnmute && pCommands )
    {
        pCommands->Add ( "unmute", "unmute <name/ID> : (string)\n", 1 );
    }

    if ( !bFreeze && pCommands )
    {
        pCommands->Add ( "freeze", "freeze <name/ID> : (string)\n", 3 );
    }

    if ( !bUnfreeze && pCommands )
    {
        pCommands->Add ( "unfreeze", "unfreeze <name/ID> : (string)\n", 3 );
    }

    if ( !bKick && pCommands )
    {
        pCommands->Add ( "kick", "kick <name/ID> : (string)\n", 3 );
    }

    if ( !bBan && pCommands )
    {
        pCommands->Add ( "ban", "ban <name/ID> : (string)\n", 4 );
    }

    if ( !bRemoteAdmins && pCommands )
    {
        pCommands->Add ( "remote_admins", "remote_admins : (void)\n", 1 );
    }

    if ( !bStartRace && pCommands )
    {
        pCommands->Add ( "startrace", "startrace <race name> : (string)\n", 2 );
    }

    if ( !bUnban && pCommands )
    {
        pCommands->Add ( "unban", "unban <ip> : (string)\n", 4 );
    }

    return true;
}
