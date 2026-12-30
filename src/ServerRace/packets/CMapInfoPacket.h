/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CMapInfoPacket.h
*  PURPOSE:     Packet 69
*
*****************************************************************************/

#ifndef __CMAPINFOPACKET_H
#define __CMAPINFOPACKET_H

#include "CPacket.h"

class CMapInfoPacket : public CPacket
{
public:
                                    CMapInfoPacket ( const char* szText, unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned long ulTime, unsigned char ucE );
    unsigned long           GetPacketID                 ( void ) const                                              { return 69; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    char m_szText [256];
    unsigned char r,g,b;
    unsigned long ul;
    unsigned char e;
};

#endif
