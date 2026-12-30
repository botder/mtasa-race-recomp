/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerJoinDataPacket.h
*  PURPOSE:     Packet 4
*
*****************************************************************************/

#ifndef __CPLAYERJOINDATAPACKET_H
#define __CPLAYERJOINDATAPACKET_H

#include "CPacket.h"

class CPlayerJoinDataPacket : public CPacket
{
public:
                                    CPlayerJoinDataPacket ( void );
    const char*             GetNick                     ( void ) const                                              { return m_szNick; };
    const char*             GetPassword                 ( void ) const                                              { return m_szPassword; };
    unsigned char           GetVersion                  ( void ) const                                              { return m_ucVersion; };
    unsigned short          GetBitStreamVersion         ( void ) const                                              { return m_usBitStreamVersion; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 4; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );

private:
    char m_szNick [26];
    char m_szPassword [16];
    unsigned char m_ucVersion;
    unsigned short m_usBitStreamVersion;
};

#endif
