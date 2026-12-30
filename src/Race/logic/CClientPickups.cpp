/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CClientPickups.cpp
*  PURPOSE:     Race pickups
*
*****************************************************************************/

#include "StdInc.h"

CClientPickups::CClientPickups ( CClientManager* pManager, CPickupManager* pPickupManager )
{
    m_pManager = pManager;
    m_pPickupManager = pPickupManager;
    m_pCurrent = NULL;
}


CClientPickups::~CClientPickups ( void )
{
    m_pPickupManager->DeleteAll ();
}


CPickup* CClientPickups::Create ( unsigned char ucType, unsigned short usID, const CVector& vecPosition )
{
    m_pPickupManager->Delete ( usID );

    switch ( ucType )
    {
        case PICKUP_REPAIR:
            return m_pPickupManager->AddRepair ( usID, vecPosition );

        case PICKUP_NITRO:
            return m_pPickupManager->AddNitro ( usID, vecPosition );

        case 2:
            return NULL;

        case PICKUP_VEHICLECHANGE:
            return m_pPickupManager->AddVehicleChange ( usID, vecPosition );
    }

    return NULL;
}


void CClientPickups::Packet_PickupList ( NetBitStreamInterface& bitStream )
{
    unsigned short usID = 0;
    unsigned char ucType = 0xFF;
    CVector vecPosition;

    m_pCurrent = NULL;

    while ( bitStream.GetReadOffset () < bitStream.GetNumberOfBitsUsed () )
    {
        bitStream.Read ( usID );
        bitStream.Read ( ucType );
        bitStream.Read ( vecPosition.fX );
        bitStream.Read ( vecPosition.fY );
        bitStream.Read ( vecPosition.fZ );

        CPickup* pPickup = Create ( ucType, usID, vecPosition );
        if ( pPickup && ucType == PICKUP_VEHICLECHANGE )
        {
            unsigned short usModelID = 0xFFFF;
            bitStream.Read ( usModelID );
            if ( CClientVehicleManager::IsValidModel ( usModelID ) )
            {
                static_cast < CVehicleChangePickup* > ( pPickup )->SetVehicle ( usModelID );
            }
            else
            {
                delete pPickup;
            }
        }
    }
}


void CClientPickups::Packet_PickupHit ( NetBitStreamInterface& bitStream )
{
    unsigned char ucPlayerID = 0xFF;
    unsigned short usID = 0xFFFF;
    bool bRemove = false;
    unsigned char ucType = 0xFF;
    bitStream.Read ( ucPlayerID );
    bitStream.Read ( usID );
    bitStream.Read ( bRemove );
    bitStream.Read ( ucType );

    CPickup* pPickup = m_pPickupManager->Get ( usID );
    if ( !pPickup )
    {
        Create ( ucType, usID, CVector ( 0, 0, 0 ) );
        return;
    }

    bool bValid = true;
    if ( ucType == PICKUP_VEHICLECHANGE )
    {
        unsigned short usModelID = 0;
        bitStream.Read ( usModelID );

        char cColor1 = 0;
        bitStream.Read ( cColor1 );
        char cColor2 = 0;
        bitStream.Read ( cColor2 );
        char cColor3 = 0;
        bitStream.Read ( cColor3 );
        char cColor4 = 0;
        bitStream.Read ( cColor4 );

        if ( usModelID >= 400 && usModelID <= 611 )
        {
            static_cast < CVehicleChangePickup* > ( pPickup )->SetVehicle ( usModelID );
            static_cast < CVehicleChangePickup* > ( pPickup )->SetColor ( cColor1, cColor2, cColor3, cColor4 );
        }
        else
        {
            bValid = false;
        }
    }

    if ( bValid )
    {
        pPickup->Use ( ucPlayerID );

        CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->Get ( ucPlayerID );
        if ( pPlayer && pPlayer->IsLocalPlayer () )
        {
            g_pGame->GetAudio ()->PlayFrontEndSound ( 43 );
        }

        if ( bRemove )
        {
            if ( m_pCurrent == pPickup )
            {
                m_pCurrent = NULL;
            }
            delete pPickup;
        }
    }
    else
    {
        delete pPickup;
    }
}


bool CClientPickups::ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    if ( g_pGame->GetSystemState () == 9 )
    {
        switch ( ucPacketID )
        {
            case PACKET_ID_PICKUP_HIT:
                Packet_PickupHit ( bitStream );
                return true;

            case PACKET_ID_PICKUP_CLEAR:
                m_pPickupManager->DeleteAll ();
                m_pCurrent = NULL;
                return true;

            case PACKET_ID_PICKUP_LIST:
                Packet_PickupList ( bitStream );
                return true;
        }
    }

    return false;
}


void CClientPickups::DoPulse ( void )
{
    CClientPlayer* pLocalPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
    if ( pLocalPlayer )
    {
        CClientPlayerModel* pModel = pLocalPlayer->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                CVector vecPosition;
                pVehicle->GetPosition ( vecPosition );

                list < CPickup* > ::const_iterator iter;
                CPickup* pPickup = m_pPickupManager->IterFirst ( iter );
                while ( pPickup )
                {
                    if ( pPickup->IsHit ( vecPosition ) && m_pCurrent != pPickup )
                    {
                        m_pCurrent = *iter;

                        NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                        if ( pBitStream )
                        {
                            pBitStream->Write ( static_cast < unsigned short > ( m_pCurrent->GetID () ) );
                            g_pNet->SendPacket ( PACKET_ID_PICKUP_HIT, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                            g_pNet->DeallocateNetBitStream ( pBitStream );
                        }
                    }

                    pPickup = m_pPickupManager->IterNext ( iter );
                }
            }
        }
    }
}
