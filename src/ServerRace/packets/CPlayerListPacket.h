/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerListPacket.h
*  PURPOSE:     Packet 23, the players on the server
*
*****************************************************************************/

#ifndef __CPLAYERLISTPACKET_H
#define __CPLAYERLISTPACKET_H

#include "CPacket.h"

#include <list>

class CPlayerListPacket : public CPacket
{
public:
                                    CPlayerListPacket ( void )                                              { m_b = false; };

    void                    Add                         ( CPlayer* pPlayer )                                        { m_List.push_back ( pPlayer ); };

    unsigned long           GetPacketID                 ( void ) const                                              { return 23; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    list < CPlayer* >       m_List;
    bool                    m_b;
};

#endif
