/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket48.h
*  PURPOSE:     Packet 48
*
*****************************************************************************/

#ifndef __CPACKET48_H
#define __CPACKET48_H

#include "CPacket.h"

class CPacket48 : public CPacket
{
public:
                                    CPacket48 ( void ) { m_sz [0] = 0; };
    const char*             GetText                     ( void ) const                                              { return m_sz; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 48; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );

private:
    char m_sz [129];
};

#endif
