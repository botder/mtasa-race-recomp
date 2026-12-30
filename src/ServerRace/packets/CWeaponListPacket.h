/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CWeaponListPacket.h
*  PURPOSE:     Packet 65
*
*****************************************************************************/

#ifndef __CWEAPONLISTPACKET_H
#define __CWEAPONLISTPACKET_H

#include "CPacket.h"

struct SWeaponItem
{
    CWeaponInfo*    p;
    unsigned char   b;
};

class CWeaponListPacket : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 65; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    vector < SWeaponItem > m_List;
};

#endif
