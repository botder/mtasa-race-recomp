/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerTextPacket.h
*  PURPOSE:     Packet 62
*
*****************************************************************************/

#ifndef __CPLAYERTEXTPACKET_H
#define __CPLAYERTEXTPACKET_H

#include "CPacket.h"

class CPlayerTextPacket : public CPacket
{
public:
                                    CPlayerTextPacket ( void );
                                    ~CPlayerTextPacket ( void );
    unsigned char           GetPlayerID                 ( void ) const                                              { return t; };
    void                    SetPlayerID                 ( unsigned char ucPlayerID )                                { t = ucPlayerID; };
    const char*             GetText                     ( void ) const                                              { return m_szText; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 62; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char t;
    char* m_szText;
};

#endif
