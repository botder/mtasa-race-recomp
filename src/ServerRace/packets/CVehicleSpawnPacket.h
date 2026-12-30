/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVehicleSpawnPacket.h
*  PURPOSE:     Packet 28
*
*****************************************************************************/

#ifndef __CVEHICLESPAWNPACKET_H
#define __CVEHICLESPAWNPACKET_H

#include "CPacket.h"

class CVehicleSpawnPacket : public CPacket
{
public:
    void                    SetCheckpointID             ( unsigned char ucCheckpointID )                            { m_ucCheckpointID = ucCheckpointID; };

                                    CVehicleSpawnPacket ( unsigned char ucPlayerID, const CMatrix& Matrix, unsigned short usModel, unsigned long ulColor, bool bLandingGearDown, unsigned short usAdjustableProperty, unsigned char ucCheckpointID );
    unsigned long           GetPacketID                 ( void ) const                                              { return 28; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char m_ucPlayerID;
    CMatrix m_Matrix;
    unsigned short m_usModel;
    unsigned long m_ulColor;
    bool m_bLandingGearDown;
    unsigned short m_usAdjustableProperty;
    unsigned char m_ucCheckpointID;
};

#endif
