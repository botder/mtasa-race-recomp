/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMap.cpp
*  PURPOSE:     The loaded map
*
*****************************************************************************/

#include "StdInc.h"

void CMap::Unload ( void )
{
    if ( m_bLoaded )
    {
        m_pCheckpointManager->DeleteAll ();
        m_pObjectManager->Clear ();
        m_pPickupManager->Clear ();
        m_pSpawnpointManager->DeleteAll ();

        m_ucHour = 12;
        m_ucMinute = 0;
        m_ucWeather = 0;
        m_bLoaded = false;
    }
}


bool CMap::LoadOptions ( CXMLNode* pNode )
{
    char szBuffer [256];

    CXMLNode* pSubNode = pNode->FindSubNode ( "time", 0 );
    if ( pSubNode )
    {
        pSubNode->GetTagContent ( szBuffer, 256 );

        char* szHour = strtok ( szBuffer, ":" );
        char* szMinute = strtok ( NULL, ":" );
        if ( szHour && szMinute )
        {
            unsigned long ulHour = atol ( szHour );
            unsigned long ulMinute = atol ( szMinute );
            if ( ulHour <= 23 && ulMinute <= 59 )
            {
                m_ucHour = static_cast < unsigned char > ( ulHour );
                m_ucMinute = static_cast < unsigned char > ( ulMinute );
            }
            else
            {
                CLogger::ErrorPrintf ( "invalid hour specified (range 0-23)\n" );
                return false;
            }
        }
        else
        {
            CLogger::ErrorPrintf ( "invalid time syntax (HH:SS)\n" );
            return false;
        }
    }
    else
    {
        m_ucHour = 12;
        m_ucMinute = 0;
    }

    pSubNode = pNode->FindSubNode ( "weather", 0 );
    if ( pSubNode )
    {
        unsigned int uiWeather;
        if ( pSubNode->GetTagContent ( uiWeather ) && uiWeather <= 9 )
        {
            m_ucWeather = static_cast < unsigned char > ( uiWeather );
        }
        else
        {
            CLogger::ErrorPrintf ( "invalid weather id specified (range 0-9)\n" );
            return false;
        }
    }
    else
    {
        m_ucWeather = 0;
    }

    pSubNode = pNode->FindSubNode ( "respawn", 0 );
    if ( pSubNode )
    {
        pSubNode->GetTagContent ( szBuffer, 256 );

        m_uiRespawnMode = RESPAWN_TIMELIMIT;
        if ( stricmp ( szBuffer, "none" ) == 0 )
        {
            m_uiRespawnMode = RESPAWN_NONE;
        }
        else if ( stricmp ( szBuffer, "timelimit" ) == 0 )
        {
            m_uiRespawnMode = RESPAWN_TIMELIMIT;
        }
        else if ( stricmp ( szBuffer, "waves" ) == 0 )
        {
            m_uiRespawnMode = RESPAWN_WAVES;
        }
        else
        {
            CLogger::LogPrintf ( "WARNING: unknown respawn mode set (defaults to 'waves')\n" );
        }
    }

    pSubNode = pNode->FindSubNode ( "respawntime", 0 );
    if ( pSubNode )
    {
        unsigned int uiRespawnTime = 10;
        if ( !pSubNode->GetTagContent ( uiRespawnTime ) )
        {
            CLogger::LogPrintf ( "WARNING: invalid respawn time set (defaults to '10')\n" );
        }

        if ( uiRespawnTime > 255 )
        {
            CLogger::LogPrintf ( "WARNING: max respawn time is 255 seconds\n" );
            uiRespawnTime = 255;
        }

        m_ulRespawnTime = uiRespawnTime * 1000;
    }

    pSubNode = pNode->FindSubNode ( "duration", 0 );
    if ( pSubNode )
    {
        unsigned int uiDuration = 0;
        unsigned long ulDefault = m_pMainConfig->m_ulDefaultMapDuration;
        if ( !pSubNode->GetTagContent ( uiDuration ) )
        {
            CLogger::LogPrintf ( "WARNING: invalid duration time set (defaults to %u)\n", ulDefault / 1000 );
        }

        if ( uiDuration != 0 && uiDuration < 10 )
        {
            CLogger::LogPrintf ( "WARNING: minimum duration time is 10 seconds (defaults to %u)\n", ulDefault / 1000 );
            uiDuration = ulDefault;
        }

        m_ulDuration = uiDuration * 1000;
    }

    return true;
}


bool CMap::LoadNode ( CXMLNode* pNode )
{
    char szName [256];
    pNode->GetTagName ( szName, 256 );

    if ( stricmp ( szName, "options" ) == 0 )
    {
        return LoadOptions ( pNode );
    }
    else if ( stricmp ( szName, "checkpoint" ) == 0 )
    {
        return m_pCheckpointManager->Load ( pNode );
    }
    else if ( stricmp ( szName, "spawnpoint" ) == 0 )
    {
        return m_pSpawnpointManager->Load ( pNode );
    }
    else if ( stricmp ( szName, "object" ) == 0 )
    {
        return m_pObjectManager->Create ( pNode );
    }
    else if ( stricmp ( szName, "pickup" ) == 0 )
    {
        return m_pPickupManager->Load ( pNode );
    }

    return true;
}


bool CMap::LoadNodes ( CXMLNode* pRootNode )
{
    unsigned int uiCount = pRootNode->GetSubNodeCount ();
    for ( unsigned int i = 0; i < uiCount; i++ )
    {
        CXMLNode* pNode = pRootNode->GetSubNode ( i );
        if ( pNode )
        {
            if ( !LoadNode ( pNode ) )
            {
                return false;
            }
        }
    }

    return true;
}


bool CMap::Load ( void )
{
    Unload ();

    bool bReturn = false;

    if ( m_szName )
    {
        char szFilename [MAX_PATH];
        sprintf ( szFilename, "maps/%s.map", m_szName );

        CXMLFile* pFile = g_pServerInterface->GetXML ()->CreateXML ( szFilename );
        if ( pFile->Parse () )
        {
            CXMLNode* pRootNode = pFile->GetRootNode ();
            if ( pRootNode )
            {
                bReturn = LoadNodes ( pRootNode );
            }
        }

        delete pFile;

        CCheckpoint* pLast = m_pCheckpointManager->GetLast ();
        if ( pLast && !pLast->GetType () )
        {
            pLast->SetType ( 99 );
        }
    }

    m_bLoaded = bReturn;
    return bReturn;
}


CMap::CMap ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager, CMainConfig* pMainConfig, const char* szName )
{
    if ( szName )
    {
        m_szName = new char [ strlen ( szName ) + 1 ];
        strcpy ( m_szName, szName );
    }
    else
    {
        m_szName = NULL;
    }

    m_pPlayerManager = pPlayerManager;
    m_pVehicleManager = pVehicleManager;
    m_pMainConfig = pMainConfig;
    m_bLoaded = false;
    m_ucHour = 12;
    m_ucMinute = 0;
    m_ucWeather = 0;
    m_uiRespawnMode = RESPAWN_TIMELIMIT;
    m_ulRespawnTime = m_pMainConfig->m_ulDefaultRespawnTime;
    m_ulDuration = m_pMainConfig->m_ulDefaultMapDuration;

    m_pCheckpointManager = new CCheckpointManager;
    m_pObjectManager = new CObjectManager;
    m_pPickupManager = new CPickupManager ( pPlayerManager, m_pVehicleManager );
    m_pSpawnpointManager = new CSpawnpointManager;
}


CMap::~CMap ( void )
{
    Unload ();

    delete m_pCheckpointManager;
    delete m_pObjectManager;
    delete m_pPickupManager;
    delete m_pSpawnpointManager;

    if ( m_szName )
    {
        delete [] m_szName;
    }
}
