/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CMapStartPacket.h
*  PURPOSE:     Packet 41
*
*****************************************************************************/

#ifndef __CMAPSTARTPACKET_H
#define __CMAPSTARTPACKET_H

#include "CPacket.h"

class CMapStartPacket : public CPacket
{
public:
                                    CMapStartPacket ( unsigned char ucA, unsigned char ucB, unsigned char ucC, unsigned char ucD, unsigned char ucE, const char* szText );
                                    ~CMapStartPacket ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b, c, d, e;
    char* m_szText;
};

#endif
