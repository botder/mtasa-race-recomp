/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CObjectListPacket.h
*  PURPOSE:     Packet 32
*
*****************************************************************************/

#ifndef __COBJECTLISTPACKET_H
#define __COBJECTLISTPACKET_H

#include "CPacket.h"

class CObjectListPacket : public CPacket
{
public:
    void                    Add                         ( CObject* pObject )                                                            { m_List.push_back ( pObject ); };

    unsigned long           GetPacketID                 ( void ) const                                              { return 32; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    list < CObject* > m_List;
};

#endif
