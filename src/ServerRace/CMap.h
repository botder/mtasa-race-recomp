/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CMap.h
*  PURPOSE:     The loaded map
*
*****************************************************************************/

#ifndef __CMAP_H
#define __CMAP_H

#include "CCheckpointManager.h"
#include "CMainConfig.h"
#include "CObjectManager.h"
#include "CPickupManager.h"
#include "CSpawnpointManager.h"

class CMap
{
public:
    enum eRespawnMode
    {
        RESPAWN_NONE,
        RESPAWN_TIMELIMIT,
        RESPAWN_WAVES,
    };

                            CMap                        ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager, CMainConfig* pMainConfig, const char* szName );
                            ~CMap                       ( void );

    bool                    Load                        ( void );
    void                    Unload                      ( void );

    const char*             GetName                     ( void )                                                    { return m_szName; };
    bool                    IsLoaded                    ( void )                                                    { return m_bLoaded; };
    CCheckpointManager*     GetCheckpointManager        ( void )                                                    { return m_pCheckpointManager; };
    CObjectManager*         GetObjectManager            ( void )                                                    { return m_pObjectManager; };
    CPickupManager*         GetPickupManager            ( void )                                                    { return m_pPickupManager; };
    CSpawnpointManager*     GetSpawnpointManager        ( void )                                                    { return m_pSpawnpointManager; };
    unsigned char           GetHour                     ( void )                                                    { return m_ucHour; };
    unsigned char           GetMinute                   ( void )                                                    { return m_ucMinute; };
    unsigned char           GetWeather                  ( void )                                                    { return m_ucWeather; };
    unsigned int            GetRespawnMode              ( void )                                                    { return m_uiRespawnMode; };
    unsigned long           GetRespawnTime              ( void )                                                    { return m_ulRespawnTime; };
    unsigned long           GetDuration                 ( void )                                                    { return m_ulDuration; };

private:
    bool                    LoadNodes                   ( CXMLNode* pRootNode );
    bool                    LoadNode                    ( CXMLNode* pNode );
    bool                    LoadOptions                 ( CXMLNode* pNode );

    CPlayerManager*         m_pPlayerManager;
    CVehicleManager*        m_pVehicleManager;
    CMainConfig*            m_pMainConfig;
    char*                   m_szName;
    bool                    m_bLoaded;
    CCheckpointManager*     m_pCheckpointManager;
    CObjectManager*         m_pObjectManager;
    CPickupManager*         m_pPickupManager;
    CSpawnpointManager*     m_pSpawnpointManager;
    unsigned char           m_ucHour;
    unsigned char           m_ucMinute;
    unsigned char           m_ucWeather;
    unsigned int            m_uiRespawnMode;
    unsigned long           m_ulRespawnTime;
    unsigned long           m_ulDuration;
};

#endif
