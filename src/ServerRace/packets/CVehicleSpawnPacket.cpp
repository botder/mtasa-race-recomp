/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVehicleSpawnPacket.cpp
*  PURPOSE:     Packet 28
*
*****************************************************************************/

#include "StdInc.h"
#include "CVehicleSpawnPacket.h"

bool CVehicleSpawnPacket::Write ( NetServerBitStreamInterface& BitStream ) const
{
    BitStream.Write ( m_ucPlayerID );
    BitStream.Write ( m_Matrix.vPos.fX );
    BitStream.Write ( m_Matrix.vPos.fY );
    BitStream.Write ( m_Matrix.vPos.fZ );
    BitStream.Write ( m_Matrix.vFront.fX );
    BitStream.Write ( m_Matrix.vFront.fY );
    BitStream.Write ( m_Matrix.vFront.fZ );
    BitStream.Write ( m_Matrix.vUp.fX );
    BitStream.Write ( m_Matrix.vUp.fY );
    BitStream.Write ( m_Matrix.vUp.fZ );
    BitStream.Write ( m_Matrix.vRight.fX );
    BitStream.Write ( m_Matrix.vRight.fY );
    BitStream.Write ( m_Matrix.vRight.fZ );
    BitStream.Write ( static_cast < unsigned char > ( m_usModel - 400 ) );
    BitStream.Write ( m_ulColor );
    if ( CVehicleManager::HasLandingGear ( m_usModel ) )
        BitStream.Write ( m_bLandingGearDown );
    if ( CVehicleManager::HasAdjustableProperty ( m_usModel ) )
        BitStream.Write ( m_usAdjustableProperty );
    if ( m_ucCheckpointID != 0xFF )
        BitStream.Write ( m_ucCheckpointID );
    return true;
}


CVehicleSpawnPacket::CVehicleSpawnPacket ( unsigned char ucPlayerID, const CMatrix& Matrix, unsigned short usModel, unsigned long ulColor, bool bLandingGearDown, unsigned short usAdjustableProperty, unsigned char ucCheckpointID )
{
    m_ucPlayerID = ucPlayerID;
    m_Matrix = Matrix;
    m_usModel = usModel;
    m_ulColor = ulColor;
    m_bLandingGearDown = bLandingGearDown;
    m_usAdjustableProperty = usAdjustableProperty;
    m_ucCheckpointID = ucCheckpointID;
}
