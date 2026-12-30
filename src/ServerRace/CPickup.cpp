/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPickup.cpp
*  PURPOSE:     Base class of pickups
*
*****************************************************************************/

#include "StdInc.h"

CPickup::~CPickup ( void )
{
}


unsigned short CPickup::GetID ( void )
{
    return m_usID;
}


void CPickup::SetID ( unsigned short usID )
{
    m_usID = usID;
}


const CVector& CPickup::GetPosition ( void )
{
    return m_vecPosition;
}


void CPickup::SetPosition ( const CVector& vecPosition )
{
    m_vecPosition = vecPosition;
}


void CPickup::SetRespawnTime ( unsigned long ulRespawnTime )
{
    m_ulRespawnTime = ulRespawnTime;
}


unsigned long CPickup::GetNextSpawnTime ( void )
{
    return m_ulNextSpawnTime;
}


void CPickup::SetNextSpawnTime ( unsigned long ulTime )
{
    m_ulNextSpawnTime = ulTime;
}


CPickup::CPickup ( void )
{
    m_pPlayerManager = NULL;
    m_pVehicleManager = NULL;
    m_uiHitType = 18;
    m_usID = 0;
    m_bUnknown20 = false;
    m_ulRespawnTime = 0;
    m_ulNextSpawnTime = 0;
}


unsigned long CPickup::GetRespawnTime ( void )
{
    return m_ulRespawnTime;
}
