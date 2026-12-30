/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPickupListPacket.h
*  PURPOSE:     Packet 38
*
*****************************************************************************/

#ifndef __CPICKUPLISTPACKET_H
#define __CPICKUPLISTPACKET_H

#include "CPacket.h"

class CPickupListPacket : public CPacket
{
public:
    void                    Add                         ( CPickup* pPickup )                                                            { m_List.push_back ( pPickup ); };

    unsigned long           GetPacketID                 ( void ) const                                              { return 38; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    list < CPickup* > m_List;
};

#endif
