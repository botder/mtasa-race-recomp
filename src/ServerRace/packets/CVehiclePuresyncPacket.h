/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVehiclePuresyncPacket.h
*  PURPOSE:     Packet 26
*
*****************************************************************************/

#ifndef __CVEHICLEPURESYNCPACKET_H
#define __CVEHICLEPURESYNCPACKET_H

#include "CPacket.h"

class CVehiclePuresyncPacket : public CPacket
{
public:
                                    CVehiclePuresyncPacket ( void ) {};
    unsigned long           GetPacketID                 ( void ) const                                              { return 26; };
    unsigned long           GetFlags                    ( void ) const                                              { return 0; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    void ReadSpecific ( NetServerBitStreamInterface& BitStream, CVehicle* pVehicle );
    void WriteSpecific ( NetServerBitStreamInterface& BitStream, CVehicle* pVehicle ) const;
};

#endif
