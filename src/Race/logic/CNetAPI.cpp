/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CNetAPI.cpp
*  PURPOSE:     Player synchronization
*
*****************************************************************************/

#include "StdInc.h"

#define SYNC_INTERVAL 100
#define MIN_HEALTH 250.0f


CNetAPI::CNetAPI ( CClientManager* pManager )
{
    m_pManager = pManager;
    m_pPlayerManager = pManager->GetPlayerManager ();
    m_pVehicleManager = pManager->GetVehicleManager ();
    m_ulLastSyncTime = 0;
}


bool CNetAPI::HasControllerStateChanged ( CClientPlayerModel* pModel )
{
    CControllerState ControllerState;
    CControllerState LastControllerState;
    pModel->GetControllerState ( ControllerState );
    pModel->GetLastControllerState ( LastControllerState );

    return memcmp ( &ControllerState, &LastControllerState, sizeof ( CControllerState ) ) != 0;
}


bool CNetAPI::IsFullSyncNeeded ( void )
{
    unsigned long ulCurrentTime = CClientTime::GetTime ();
    if ( ulCurrentTime >= m_ulLastSyncTime + SYNC_INTERVAL )
    {
        m_ulLastSyncTime = ulCurrentTime;
        return true;
    }

    return false;
}


void CNetAPI::ReadFullKeySync ( CClientPlayer* pPlayer, NetBitStreamInterface& bitStream )
{
    bool bTemp = false;
    CControllerState ControllerState;

    bitStream.Read ( bTemp );
    ControllerState.LeftShoulder1 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.LeftShoulder2 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.RightShoulder1 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.RightShoulder2 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadUp = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadDown = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadLeft = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadRight = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.Start = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.Select = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonSquare = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonTriangle = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonCross = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonCircle = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ShockButtonL = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ShockButtonR = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.m_bPedWalk = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.m_bVehicleMouseLook = 255 * static_cast < short > ( bTemp );

    bitStream.Read ( ControllerState.LeftStickX );
    bitStream.Read ( ControllerState.LeftStickY );
    bitStream.Read ( ControllerState.RightStickX );
    bitStream.Read ( ControllerState.RightStickY );

    if ( pPlayer )
    {
        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            pModel->SetControllerState ( ControllerState );
        }
    }
}


void CNetAPI::WriteFullKeySync ( NetBitStreamInterface& bitStream )
{
    CControllerState ControllerState;

    CPad* pPad = g_pGame->GetPad ();
    pPad->GetCurrentControllerState ( &ControllerState );

    bitStream.Write ( ControllerState.LeftShoulder1 != 0 );
    bitStream.Write ( ControllerState.LeftShoulder2 != 0 );
    bitStream.Write ( ControllerState.RightShoulder1 != 0 );
    bitStream.Write ( ControllerState.RightShoulder2 != 0 );
    bitStream.Write ( ControllerState.DPadUp != 0 );
    bitStream.Write ( ControllerState.DPadDown != 0 );
    bitStream.Write ( ControllerState.DPadLeft != 0 );
    bitStream.Write ( ControllerState.DPadRight != 0 );
    bitStream.Write ( ControllerState.Start != 0 );
    bitStream.Write ( ControllerState.Select != 0 );
    bitStream.Write ( ControllerState.ButtonSquare != 0 );
    bitStream.Write ( ControllerState.ButtonTriangle != 0 );
    bitStream.Write ( ControllerState.ButtonCross != 0 );
    bitStream.Write ( ControllerState.ButtonCircle != 0 );
    bitStream.Write ( ControllerState.ShockButtonL != 0 );
    bitStream.Write ( ControllerState.ShockButtonR != 0 );
    bitStream.Write ( ControllerState.m_bPedWalk != 0 );
    bitStream.Write ( ControllerState.m_bVehicleMouseLook != 0 );

    bitStream.Write ( ControllerState.LeftStickX );
    bitStream.Write ( ControllerState.LeftStickY );
    bitStream.Write ( ControllerState.RightStickX );
    bitStream.Write ( ControllerState.RightStickY );

    pPad->SetLastControllerState ( &ControllerState );
}


void CNetAPI::WriteVehicleSync ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream )
{
    CMatrix Matrix;
    CVector vecMoveSpeed;
    CVector vecTurnSpeed;
    float fHealth;
    if ( pVehicle )
    {
        pVehicle->GetMatrix ( Matrix );
        pVehicle->GetMoveSpeed ( vecMoveSpeed );
        pVehicle->GetTurnSpeed ( vecTurnSpeed );
        fHealth = pVehicle->GetHealth ();
    }
    else
    {
        memset ( &Matrix, 0, sizeof ( CMatrix ) );
        memset ( &vecMoveSpeed, 0, sizeof ( CVector ) );
        memset ( &vecTurnSpeed, 0, sizeof ( CVector ) );
        fHealth = 0.0f;
    }

    bitStream.Write ( Matrix.vRoll.fX );
    bitStream.Write ( Matrix.vRoll.fY );
    bitStream.Write ( Matrix.vRoll.fZ );
    bitStream.Write ( Matrix.vDirection.fX );
    bitStream.Write ( Matrix.vDirection.fY );
    bitStream.Write ( Matrix.vDirection.fZ );
    bitStream.Write ( Matrix.vWas.fX );
    bitStream.Write ( Matrix.vWas.fY );
    bitStream.Write ( Matrix.vWas.fZ );
    bitStream.Write ( Matrix.vPos.fX );
    bitStream.Write ( Matrix.vPos.fY );
    bitStream.Write ( Matrix.vPos.fZ );
    bitStream.Write ( vecMoveSpeed.fX );
    bitStream.Write ( vecMoveSpeed.fY );
    bitStream.Write ( vecMoveSpeed.fZ );
    bitStream.Write ( vecTurnSpeed.fX );
    bitStream.Write ( vecTurnSpeed.fY );
    bitStream.Write ( vecTurnSpeed.fZ );
    bitStream.Write ( fHealth );
}


void CNetAPI::ReadSmallKeySync ( CClientPlayer* pPlayer, NetBitStreamInterface& bitStream )
{
    bool bTemp = false;
    CControllerState LastControllerState;
    CControllerState ControllerState;

    bitStream.Read ( bTemp );
    ControllerState.LeftShoulder1 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.LeftShoulder2 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.RightShoulder1 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.RightShoulder2 = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadUp = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadDown = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadLeft = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.DPadRight = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.Start = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.Select = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonSquare = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonTriangle = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonCross = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ButtonCircle = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ShockButtonL = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.ShockButtonR = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.m_bPedWalk = 255 * static_cast < short > ( bTemp );
    bitStream.Read ( bTemp );
    ControllerState.m_bVehicleMouseLook = 255 * static_cast < short > ( bTemp );

    CClientPlayerModel* pModel = NULL;
    if ( pPlayer )
    {
        pModel = pPlayer->GetModel ();
    }
    if ( pModel )
    {
        pModel->GetControllerState ( LastControllerState );
    }
    else
    {
        LastControllerState.Clear ();
    }

    bitStream.Read ( bTemp );
    if ( bTemp )
    {
        bitStream.Read ( ControllerState.LeftStickX );
    }
    else
    {
        ControllerState.LeftStickX = LastControllerState.LeftStickX;
    }

    bitStream.Read ( bTemp );
    if ( bTemp )
    {
        bitStream.Read ( ControllerState.LeftStickY );
    }
    else
    {
        ControllerState.LeftStickY = LastControllerState.LeftStickY;
    }

    bitStream.Read ( bTemp );
    if ( bTemp )
    {
        bitStream.Read ( ControllerState.RightStickX );
    }
    else
    {
        ControllerState.RightStickX = LastControllerState.RightStickX;
    }

    bitStream.Read ( bTemp );
    if ( bTemp )
    {
        bitStream.Read ( ControllerState.RightStickY );
    }
    else
    {
        ControllerState.RightStickY = LastControllerState.RightStickY;
    }

    if ( pModel )
    {
        pModel->SetControllerState ( ControllerState );
    }
}


void CNetAPI::WriteSmallKeySync ( NetBitStreamInterface& bitStream )
{
    CControllerState ControllerState;
    CControllerState LastControllerState;

    CClientPlayerModel* pModel = NULL;
    CClientPlayer* pLocalPlayer = m_pPlayerManager->GetLocalPlayer ();
    if ( pLocalPlayer )
    {
        pModel = pLocalPlayer->GetModel ();
    }
    if ( pModel )
    {
        // The original asks for the current state twice, so the sticks never differ
        pModel->GetControllerState ( ControllerState );
        pModel->GetControllerState ( LastControllerState );
    }
    else
    {
        ControllerState.Clear ();
        LastControllerState.Clear ();
    }

    // The original writes LeftShoulder2 twice and leaves out RightShoulder1
    bitStream.Write ( ControllerState.LeftShoulder1 != 0 );
    bool bLeftShoulder2 = ControllerState.LeftShoulder2 != 0;
    bitStream.Write ( bLeftShoulder2 );
    bitStream.Write ( bLeftShoulder2 );
    bitStream.Write ( ControllerState.RightShoulder2 != 0 );
    bitStream.Write ( ControllerState.DPadUp != 0 );
    bitStream.Write ( ControllerState.DPadDown != 0 );
    bitStream.Write ( ControllerState.DPadLeft != 0 );
    bitStream.Write ( ControllerState.DPadRight != 0 );
    bitStream.Write ( ControllerState.Start != 0 );
    bitStream.Write ( ControllerState.Select != 0 );
    bitStream.Write ( ControllerState.ButtonSquare != 0 );
    bitStream.Write ( ControllerState.ButtonTriangle != 0 );
    bitStream.Write ( ControllerState.ButtonCross != 0 );
    bitStream.Write ( ControllerState.ButtonCircle != 0 );
    bitStream.Write ( ControllerState.ShockButtonL != 0 );
    bitStream.Write ( ControllerState.ShockButtonR != 0 );
    bitStream.Write ( ControllerState.m_bPedWalk != 0 );
    bitStream.Write ( ControllerState.m_bVehicleMouseLook != 0 );

    if ( ControllerState.LeftStickX != LastControllerState.LeftStickX )
    {
        bitStream.Write ( true );
        bitStream.Write ( ControllerState.LeftStickX );
    }
    else
    {
        bitStream.Write ( false );
    }

    if ( ControllerState.LeftStickY != LastControllerState.LeftStickY )
    {
        bitStream.Write ( true );
        bitStream.Write ( ControllerState.LeftStickY );
    }
    else
    {
        bitStream.Write ( false );
    }

    if ( ControllerState.RightStickX != LastControllerState.RightStickX )
    {
        bitStream.Write ( true );
        bitStream.Write ( ControllerState.RightStickX );
    }
    else
    {
        bitStream.Write ( false );
    }

    if ( ControllerState.RightStickY != LastControllerState.RightStickY )
    {
        bitStream.Write ( true );
        bitStream.Write ( ControllerState.RightStickY );
    }
    else
    {
        bitStream.Write ( false );
    }
}


void CNetAPI::ReadFullVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream )
{
    unsigned short usModelID = pVehicle->GetModel ();

    // Vehicles with a turret
    if ( usModelID == 432 || usModelID == 407 || usModelID == 601 )
    {
        float fHorizontal = 0.0f;
        float fVertical = 0.0f;
        bitStream.Read ( fHorizontal );
        bitStream.Read ( fVertical );
        pVehicle->SetTurretRotation ( fHorizontal, fVertical );
    }

    // Vehicles with a siren
    if ( usModelID == 523 || usModelID == 407 || usModelID == 544 || usModelID == 416 || usModelID == 427 || usModelID == 490 || usModelID == 528 || usModelID == 596 || usModelID == 597 || usModelID == 598 || usModelID == 599 || usModelID == 601 || usModelID == 423 )
    {
        bool bSirenActive = false;
        bitStream.Read ( bSirenActive );
        pVehicle->SetSirenOrAlarmActive ( bSirenActive );
    }

    if ( pVehicle->HasLandingGear () )
    {
        bool bLandingGearDown = false;
        bitStream.Read ( bLandingGearDown );
        pVehicle->SetLandingGearDown ( bLandingGearDown );
    }

    if ( pVehicle->HasAdjustableProperty () )
    {
        unsigned short usAdjustableProperty = 0;
        bitStream.Read ( usAdjustableProperty );
        pVehicle->SetAdjustablePropertyValue ( usAdjustableProperty );
    }
}


void CNetAPI::ReadSmallVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream )
{
    unsigned short usModelID = pVehicle->GetModel ();
    if ( usModelID == 432 || usModelID == 407 || usModelID == 601 )
    {
        float fHorizontal = 0.0f;
        float fVertical = 0.0f;
        bitStream.Read ( fHorizontal );
        bitStream.Read ( fVertical );
        pVehicle->SetTurretRotation ( fHorizontal, fVertical );
    }
}


void CNetAPI::WriteFullVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream )
{
    unsigned short usModelID = pVehicle->GetModel ();

    // Vehicles with a turret
    if ( usModelID == 432 || usModelID == 407 || usModelID == 601 )
    {
        float fHorizontal = 0.0f;
        float fVertical = 0.0f;
        pVehicle->GetTurretRotation ( fHorizontal, fVertical );
        bitStream.Write ( fHorizontal );
        bitStream.Write ( fVertical );
    }

    // Vehicles with a siren
    if ( usModelID == 523 || usModelID == 407 || usModelID == 544 || usModelID == 416 || usModelID == 427 || usModelID == 490 || usModelID == 528 || usModelID == 596 || usModelID == 597 || usModelID == 598 || usModelID == 599 || usModelID == 601 || usModelID == 423 )
    {
        bitStream.Write ( pVehicle->IsSirenOrAlarmActive () );
    }

    if ( pVehicle->HasLandingGear () )
    {
        bitStream.Write ( pVehicle->IsLandingGearDown () );
    }

    if ( pVehicle->HasAdjustableProperty () )
    {
        bitStream.Write ( pVehicle->GetAdjustablePropertyValue () );
    }
}


void CNetAPI::WriteSmallVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream )
{
    unsigned short usModelID = pVehicle->GetModel ();
    if ( usModelID == 432 || usModelID == 407 || usModelID == 601 )
    {
        float fHorizontal = 0.0f;
        float fVertical = 0.0f;
        pVehicle->GetTurretRotation ( fHorizontal, fVertical );
        bitStream.Write ( fHorizontal );
        bitStream.Write ( fVertical );
    }
}


void CNetAPI::DoPulse ( void )
{
    if ( g_pGame->GetSystemState () == 9 )
    {
        CClientPlayer* pLocalPlayer = m_pPlayerManager->GetLocalPlayer ();
        if ( pLocalPlayer )
        {
            CClientPlayerModel* pModel = pLocalPlayer->GetModel ();
            if ( pModel )
            {
                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                if ( pVehicle )
                {
                    if ( IsFullSyncNeeded () )
                    {
                        NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                        if ( pBitStream )
                        {
                            WriteVehicleSync ( pVehicle, *pBitStream );
                            WriteFullKeySync ( *pBitStream );
                            WriteFullVehicleSpecific ( pVehicle, *pBitStream );

                            g_pNet->SendPacket ( PACKET_ID_PLAYER_SYNC, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_UNRELIABLE_SEQUENCED );
                            g_pNet->DeallocateNetBitStream ( pBitStream );
                        }
                    }
                    else if ( HasControllerStateChanged ( pModel ) )
                    {
                        NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                        if ( pBitStream )
                        {
                            WriteSmallKeySync ( *pBitStream );
                            WriteSmallVehicleSpecific ( pVehicle, *pBitStream );

                            g_pNet->SendPacket ( PACKET_ID_PLAYER_KEYSYNC, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_UNRELIABLE_SEQUENCED );
                            g_pNet->DeallocateNetBitStream ( pBitStream );
                        }
                    }
                }
            }
        }
    }
}


void CNetAPI::ReadVehicleSync ( CClientPlayer* pPlayer, CClientVehicle* pVehicle, NetBitStreamInterface& bitStream )
{
    CMatrix Matrix;
    CVector vecMoveSpeed;
    CVector vecTurnSpeed;
    float fHealth;
    bitStream.Read ( Matrix.vRoll.fX );
    bitStream.Read ( Matrix.vRoll.fY );
    bitStream.Read ( Matrix.vRoll.fZ );
    bitStream.Read ( Matrix.vDirection.fX );
    bitStream.Read ( Matrix.vDirection.fY );
    bitStream.Read ( Matrix.vDirection.fZ );
    bitStream.Read ( Matrix.vWas.fX );
    bitStream.Read ( Matrix.vWas.fY );
    bitStream.Read ( Matrix.vWas.fZ );
    bitStream.Read ( Matrix.vPos.fX );
    bitStream.Read ( Matrix.vPos.fY );
    bitStream.Read ( Matrix.vPos.fZ );
    bitStream.Read ( vecMoveSpeed.fX );
    bitStream.Read ( vecMoveSpeed.fY );
    bitStream.Read ( vecMoveSpeed.fZ );
    bitStream.Read ( vecTurnSpeed.fX );
    bitStream.Read ( vecTurnSpeed.fY );
    bitStream.Read ( vecTurnSpeed.fZ );
    bitStream.Read ( fHealth );

    if ( pVehicle )
    {
        pVehicle->SetHealth ( fHealth, true );
        if ( fHealth >= MIN_HEALTH )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            if ( pModel )
            {
                pModel->SetHealth ( fHealth );
            }
        }

        pVehicle->SetRoll ( Matrix.vRoll );
        pVehicle->SetDirection ( Matrix.vDirection );
        pVehicle->SetMoveSpeed ( vecMoveSpeed );
        pVehicle->SetTurnSpeed ( vecTurnSpeed );

        // Standing vehicles are put in place, moving ones are pulled towards the new position
        CVector vecPosition;
        pVehicle->GetPosition ( vecPosition );
        CVector vecDifference;
        vecDifference = Matrix.vPos - vecPosition;
        if ( vecMoveSpeed.fX < 0.003f && vecMoveSpeed.fY < 0.003f && vecMoveSpeed.fZ < 0.003f &&
             vecMoveSpeed.fX > -0.003f && vecMoveSpeed.fY > -0.003f && vecMoveSpeed.fZ > -0.003f )
        {
            pVehicle->SetPosition ( Matrix.vPos );
            pVehicle->SetMoveSpeed ( vecMoveSpeed );
        }
        else
        {
            if ( vecDifference.fX * vecDifference.fX + vecDifference.fY * vecDifference.fY + vecDifference.fZ * vecDifference.fZ > 0.5f )
            {
                pVehicle->SetPosition ( Matrix.vPos );
            }

            float fFactor = 1.0f / ( g_pGame->GetUnknownB4 () * 5.0f );
            CVector vecNewSpeed;
            vecNewSpeed = vecMoveSpeed + vecDifference * fFactor;
            pVehicle->SetMoveSpeed ( vecNewSpeed );
        }

        CMatrix matCurrent;
        pVehicle->GetMatrix ( matCurrent );
        vecDifference = Matrix.vWas - matCurrent.vWas;
        if ( vecDifference.fX * vecDifference.fX + vecDifference.fY * vecDifference.fY + vecDifference.fZ * vecDifference.fZ > 0.08f )
        {
            matCurrent.vWas = vecDifference;
            pVehicle->SetWas ( vecDifference );
        }

        pVehicle->SetTurnSpeed ( vecTurnSpeed );
        if ( vecTurnSpeed.fX < 0.003f && vecTurnSpeed.fY < 0.003f && vecTurnSpeed.fZ < 0.003f &&
             vecTurnSpeed.fX > -0.003f && vecTurnSpeed.fY > -0.003f && vecTurnSpeed.fZ > -0.003f )
        {
            pVehicle->SetWas ( Matrix.vWas );
            pVehicle->SetDirection ( Matrix.vDirection );
            pVehicle->SetRoll ( Matrix.vRoll );
        }
    }
}


bool CNetAPI::ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    switch ( ucPacketID )
    {
        case PACKET_ID_PLAYER_SYNC:
        {
            unsigned char ucID;
            bitStream.Read ( ucID );

            CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
            if ( pPlayer )
            {
                CClientPlayerModel* pModel = pPlayer->GetModel ();
                if ( pModel )
                {
                    CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                    if ( pVehicle )
                    {
                        ReadVehicleSync ( pPlayer, pVehicle, bitStream );
                        ReadFullKeySync ( pPlayer, bitStream );
                        ReadFullVehicleSpecific ( pVehicle, bitStream );
                    }
                }
            }
            return true;
        }

        case PACKET_ID_PLAYER_KEYSYNC:
        {
            unsigned char ucID;
            bitStream.Read ( ucID );

            CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
            if ( pPlayer )
            {
                ReadSmallKeySync ( pPlayer, bitStream );

                CClientPlayerModel* pModel = pPlayer->GetModel ();
                if ( pModel )
                {
                    CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                    if ( pVehicle )
                    {
                        ReadSmallVehicleSpecific ( pVehicle, bitStream );
                    }
                }
            }
            return true;
        }
    }

    return false;
}
