/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket65.h
*  PURPOSE:     Packet 65, anti-cheat checks for a client
*
*****************************************************************************/

#ifndef __CPACKET65_H
#define __CPACKET65_H

#include "CPacket.h"

class CAntiCheatCheck;

struct SPacket65Item
{
    CAntiCheatCheck*        pCheck;
    unsigned char           ucID;
};

class CPacket65 : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 65; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

    void                    Add                         ( CAntiCheatCheck* pCheck, unsigned char ucID );
    unsigned int            Count                       ( void )                                                    { return m_Items.size (); };

private:
    vector < SPacket65Item > m_Items;
};

#endif
