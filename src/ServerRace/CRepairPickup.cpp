/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRepairPickup.cpp
*  PURPOSE:     Pickup that repairs the vehicle
*
*****************************************************************************/

#include "StdInc.h"

CRepairPickup::CRepairPickup ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager )
{
    m_pPlayerManager = pPlayerManager;
    m_pVehicleManager = pVehicleManager;
}


void CRepairPickup::Use ( CPlayer* pPlayer )
{
    unsigned long ulRespawnTime = GetRespawnTime ();
    m_pPlayerManager->BroadcastOnlyJoined ( CPickupHitPacket ( pPlayer->GetID (), m_usID, ulRespawnTime > 0, static_cast < unsigned char > ( m_uiHitType ) ), NULL );

    if ( ulRespawnTime > 0 )
    {
        SetNextSpawnTime ( GetTime () + ulRespawnTime );
    }
}
