/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket53.h
*  PURPOSE:     Packet 53
*
*****************************************************************************/

#ifndef __CPACKET53_H
#define __CPACKET53_H

#include "CPacket.h"

class CPacket53 : public CPacket
{
public:
                                    CPacket53 ( void );
                                    CPacket53 ( unsigned char ucA, unsigned char ucB, unsigned char ucC );
                                    ~CPacket53 ( void );
    char*                   GetText                     ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a;
    char* m_szText;
    unsigned char b, c;
};

#endif
