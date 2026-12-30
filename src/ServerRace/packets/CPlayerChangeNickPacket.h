/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerChangeNickPacket.h
*  PURPOSE:     Packet 30
*
*****************************************************************************/

#ifndef __CPLAYERCHANGENICKPACKET_H
#define __CPLAYERCHANGENICKPACKET_H

#include "CPacket.h"

class CPlayerChangeNickPacket : public CPacket
{
public:
                                    CPlayerChangeNickPacket ( void ) { m_szNick = NULL; };
                                    ~CPlayerChangeNickPacket ( void );
    const char*             GetNick                     ( void ) const                                              { return m_szNick; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 30; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    char* m_szNick;
};

#endif
