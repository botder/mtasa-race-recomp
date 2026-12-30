/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CRelayPacket.h
*  PURPOSE:     Packet 59
*
*****************************************************************************/

#ifndef __CRELAYPACKET_H
#define __CRELAYPACKET_H

#include "CPacket.h"

class CRelayPacket : public CPacket
{
public:
                                    CRelayPacket ( void );
                                    ~CRelayPacket ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char m_ucType;
    char* m_pBuffer;
    unsigned short m_usBufferSize, m_usLength;
};

#endif
