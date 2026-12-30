/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMainConfig.h
*  PURPOSE:     Server settings from the config file
*
*****************************************************************************/

#ifndef __CMAINCONFIG_H
#define __CMAINCONFIG_H

#include "CConfigFile.h"

class CConsoleCommands;

class CMainConfig
{
public:
                            CMainConfig                 ( const char* szFilename );
                            ~CMainConfig                ( void )                                                    { delete m_pFile; };

    bool                    Load                        ( void );
    bool                    LoadCommands                ( CConsoleCommands* pCommands );

    bool                    IsAdminShutdownAllowed      ( void )                                                    { return m_bAllowAdminShutdown; };
    float                   GetInstantVoteMapPercentage ( void )                                                    { return m_fInstantVoteMapPercentage; };
    unsigned long           GetInstantVoteMapTimeDelay  ( void )                                                    { return m_ulInstantVoteMapTimeDelay; };
    unsigned long           GetInstantVoteMapGlobalTimeDelay( void )                                                    { return m_ulInstantVoteMapGlobalTimeDelay; };
    const char*             GetServerName               ( void )                                                    { return m_szServerName; };
    unsigned short          GetServerPort               ( void )                                                    { return m_usServerPort; };
    unsigned int            GetMaxPlayers               ( void )                                                    { return m_uiMaxPlayers; };
    bool                    HasPassword                 ( void )                                                    { return m_bHasPassword; };
    const char*             GetLogFile                  ( void )                                                    { return m_szLogFile; };
    bool                    HasLogFile                  ( void )                                                    { return m_bHasLogFile; };
    unsigned long           GetMaxMapDuration           ( void )                                                    { return m_ulMaxMapDuration; };

    CConfigFile*            m_pFile;
    char                    m_szFilename [256];
    char                    m_szServerName [256];
    unsigned short          m_usServerPort;
    unsigned int            m_uiMaxPlayers;
    bool                    m_bHasPassword;
    char                    m_szPassword [256];
    bool                    m_bASE;
    bool                    m_bAdminServer;
    unsigned short          m_usAdminPort;
    char                    m_szAdminPassword [256];
    bool                    m_bAllowAdminShutdown;
    bool                    m_bHasLogFile;
    char                    m_szLogFile [256];
    bool                    m_bAntiCheatEnabled;
    bool                    m_bAutoUpdateAntiCheat;
    bool                    m_bInstantVoteMapEnabled;
    float                   m_fInstantVoteMapPercentage;
    unsigned long           m_ulInstantVoteMapTimeDelay;
    unsigned long           m_ulInstantVoteMapGlobalTimeDelay;
    unsigned long           m_ulDefaultRespawnTime;
    unsigned long           m_ulDefaultMapDuration;
    unsigned long           m_ulMaxMapDuration;
    bool                    m_bMapNominationEnabled;
    unsigned int            m_uiMaxNominationMaps;
    bool                    m_bIncludeLastMapInNomination;
};

#endif
