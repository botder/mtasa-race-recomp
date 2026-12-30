/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVehiclePuresyncPacket.cpp
*  PURPOSE:     Packet 26
*
*****************************************************************************/

#include "StdInc.h"
#include "CVehiclePuresyncPacket.h"

#define HAS_SIREN(m) ( m == 523 || m == 407 || m == 544 || m == 416 || m == 427 || m == 490 || m == 528 || m == 596 || m == 597 || m == 598 || m == 599 || m == 601 || m == 423 )
#define HAS_LANDING_GEAR(m) ( m == 592 || m == 577 || m == 553 || m == 476 || m == 519 || m == 520 || m == 513 )

void CVehiclePuresyncPacket::ReadSpecific ( NetServerBitStreamInterface& BitStream, CVehicle* pVehicle )
{
    unsigned short m = pVehicle->GetModel ();
    if ( m == 432 || m == 407 || m == 601 )
    {
        float fX = 0, fY = 0;
        BitStream.Read ( fX );
        BitStream.Read ( fY );
        pVehicle->SetTurret ( fX, fY );
    }
    if ( HAS_SIREN(m) )
    {
        bool b = false;
        BitStream.Read ( b );
        pVehicle->m_bSiren = b;
    }
    if ( HAS_LANDING_GEAR(m) )
    {
        bool b = false;
        BitStream.Read ( b );
        pVehicle->m_bGear = b;
    }
    if ( CVehicleManager::HasAdjustableProperty ( m ) )
    {
        unsigned short us = 0;
        if ( BitStream.Read ( us ) )
            pVehicle->m_usAdjust = us;
    }
}


void CVehiclePuresyncPacket::WriteSpecific ( NetServerBitStreamInterface& BitStream, CVehicle* pVehicle ) const
{
    unsigned short m = pVehicle->GetModel ();
    if ( m == 432 || m == 564 || m == 407 || m == 601 )
    {
        float fX = 0, fY = 0;
        pVehicle->GetTurret ( fX, fY );
        BitStream.Write ( fX );
        BitStream.Write ( fY );
    }
    if ( HAS_SIREN(m) )
        BitStream.Write ( pVehicle->m_bSiren );
    if ( HAS_LANDING_GEAR(m) )
        BitStream.Write ( pVehicle->m_bGear );
    if ( CVehicleManager::HasAdjustableProperty ( m ) )
        BitStream.Write ( pVehicle->m_usAdjust );
}


bool CVehiclePuresyncPacket::Read ( NetServerBitStreamInterface& BitStream )
{
    if ( m_pSourcePlayer )
    {
        CVehicle* pVehicle = m_pSourcePlayer->GetVehicle ();
        if ( pVehicle )
        {
            CMatrix M;
            BitStream.Read ( M.vRight.fX );
            BitStream.Read ( M.vRight.fY );
            BitStream.Read ( M.vRight.fZ );
            BitStream.Read ( M.vFront.fX );
            BitStream.Read ( M.vFront.fY );
            BitStream.Read ( M.vFront.fZ );
            BitStream.Read ( M.vUp.fX );
            BitStream.Read ( M.vUp.fY );
            BitStream.Read ( M.vUp.fZ );
            BitStream.Read ( M.vPos.fX );
            BitStream.Read ( M.vPos.fY );
            BitStream.Read ( M.vPos.fZ );
            pVehicle->SetMatrix ( M );
            m_pSourcePlayer->SetMatrix ( M );
            CVector vecMove;
            BitStream.Read ( vecMove.fX );
            BitStream.Read ( vecMove.fY );
            BitStream.Read ( vecMove.fZ );
            pVehicle->SetMoveSpeed ( vecMove );
            m_pSourcePlayer->SetMoveSpeed ( vecMove );
            CVector vecTurn;
            BitStream.Read ( vecTurn.fX );
            BitStream.Read ( vecTurn.fY );
            BitStream.Read ( vecTurn.fZ );
            pVehicle->SetTurnSpeed ( vecTurn );
            m_pSourcePlayer->SetTurnSpeed ( vecTurn );
            float fHealth = 1000.0f;
            BitStream.Read ( fHealth );
            pVehicle->SetHealth ( fHealth );
            CKeys K;
            BitStream.Read ( K.b0 );
            BitStream.Read ( K.b1 );
            BitStream.Read ( K.b2 );
            BitStream.Read ( K.b3 );
            BitStream.Read ( K.b4 );
            BitStream.Read ( K.b5 );
            BitStream.Read ( K.b6 );
            BitStream.Read ( K.b7 );
            BitStream.Read ( K.b8 );
            BitStream.Read ( K.b9 );
            BitStream.Read ( K.b10 );
            BitStream.Read ( K.b11 );
            BitStream.Read ( K.b12 );
            BitStream.Read ( K.b13 );
            BitStream.Read ( K.b14 );
            BitStream.Read ( K.b15 );
            BitStream.Read ( K.b16 );
            BitStream.Read ( K.b17 );
            BitStream.Read ( K.s0 );
            BitStream.Read ( K.s1 );
            BitStream.Read ( K.s2 );
            BitStream.Read ( K.s3 );
            m_pSourcePlayer->SetLastKeys ( m_pSourcePlayer->GetKeys () );
            m_pSourcePlayer->SetKeys ( K );
            ReadSpecific ( BitStream, pVehicle );
            return true;
        }
    }
    return false;
}


bool CVehiclePuresyncPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    if ( m_pSourcePlayer )
    {
        CVehicle* pVehicle = m_pSourcePlayer->GetVehicle ();
        if ( pVehicle )
        {
            BitStream.Write ( m_pSourcePlayer->GetID () );
            CMatrix M = pVehicle->GetMatrix ();
            BitStream.Write ( M.vRight.fX );
            BitStream.Write ( M.vRight.fY );
            BitStream.Write ( M.vRight.fZ );
            BitStream.Write ( M.vFront.fX );
            BitStream.Write ( M.vFront.fY );
            BitStream.Write ( M.vFront.fZ );
            BitStream.Write ( M.vUp.fX );
            BitStream.Write ( M.vUp.fY );
            BitStream.Write ( M.vUp.fZ );
            BitStream.Write ( M.vPos.fX );
            BitStream.Write ( M.vPos.fY );
            BitStream.Write ( M.vPos.fZ );
            CVector vecTemp = pVehicle->GetMoveSpeed ();
            BitStream.Write ( vecTemp.fX );
            BitStream.Write ( vecTemp.fY );
            BitStream.Write ( vecTemp.fZ );
            vecTemp = pVehicle->GetTurnSpeed ();
            BitStream.Write ( vecTemp.fX );
            BitStream.Write ( vecTemp.fY );
            BitStream.Write ( vecTemp.fZ );
            BitStream.Write ( pVehicle->GetHealth () );
            CKeys K = m_pSourcePlayer->GetKeys ();
            BitStream.Write ( K.b0 );
            BitStream.Write ( K.b1 );
            BitStream.Write ( K.b2 );
            BitStream.Write ( K.b3 );
            BitStream.Write ( K.b4 );
            BitStream.Write ( K.b5 );
            BitStream.Write ( K.b6 );
            BitStream.Write ( K.b7 );
            BitStream.Write ( K.b8 );
            BitStream.Write ( K.b9 );
            BitStream.Write ( K.b10 );
            BitStream.Write ( K.b11 );
            BitStream.Write ( K.b12 );
            BitStream.Write ( K.b13 );
            BitStream.Write ( K.b14 );
            BitStream.Write ( K.b15 );
            BitStream.Write ( K.b16 );
            BitStream.Write ( K.b17 );
            BitStream.Write ( K.s0 );
            BitStream.Write ( K.s1 );
            BitStream.Write ( K.s2 );
            BitStream.Write ( K.s3 );
            WriteSpecific ( BitStream, pVehicle );
            return true;
        }
    }
    return false;
}
