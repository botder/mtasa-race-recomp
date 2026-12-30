/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVehiclePickup.cpp
*  PURPOSE:     Pickup that changes the vehicle
*
*****************************************************************************/

#include "StdInc.h"

CVehiclePickup::CVehiclePickup ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager, unsigned short usVehicle )
{
    m_pPlayerManager = pPlayerManager;
    m_pVehicleManager = pVehicleManager;
    m_usVehicle = usVehicle;
}


unsigned short CVehiclePickup::GetVehicleModel ( void )
{
    return m_usVehicle;
}


bool CVehiclePickup::ReadVehicle ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "vehicle", 0 );
    if ( pSubNode )
    {
        unsigned int uiModel = 0;
        if ( pSubNode->GetTagContent ( uiModel ) )
        {
            if ( CVehicleManager::IsValidModel ( uiModel ) )
            {
                m_usVehicle = static_cast < unsigned short > ( uiModel );
                return true;
            }

            CLogger::ErrorPrintf ( "invalid vehicle id specified in vehicle change pickup (range 400-611 excluding trains and trailers)\n" );
            return false;
        }

        CLogger::ErrorPrintf ( "invalid value specified in vehicle change's 'vehicle' tag\n" );
        return false;
    }

    CLogger::ErrorPrintf ( "no vehicle specified vehicle change pickup tag\n" );
    return false;
}


bool CVehiclePickup::LoadFromXML ( CXMLNode* pNode )
{
    if ( !ReadVehicle ( pNode ) )
        return false;

    return true;
}


void CVehiclePickup::Use ( CPlayer* pPlayer )
{
    if ( CVehicleManager::IsValidModel ( m_usVehicle ) )
    {
        pPlayer->DestroyVehicle ();
        CVehicle* pVehicle = pPlayer->SetVehicle ( new CVehicle ( m_pVehicleManager, m_usVehicle ) );
        if ( pVehicle )
        {
            unsigned long ulRespawnTime = GetRespawnTime ();
            m_pPlayerManager->BroadcastOnlyJoined ( CPickupHitExPacket ( pPlayer->GetID (), m_usID, ulRespawnTime > 0, m_usVehicle, pVehicle->GetColor ().GetColor () ), NULL );

            if ( ulRespawnTime > 0 )
            {
                SetNextSpawnTime ( GetTime () + ulRespawnTime );
            }
        }
    }
}
