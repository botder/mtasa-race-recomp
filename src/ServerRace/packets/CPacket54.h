/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket54.h
*  PURPOSE:     Packet 54
*
*****************************************************************************/

#ifndef __CPACKET54_H
#define __CPACKET54_H

#include "CPacket.h"

class CPacket54 : public CPacket
{
public:
                                    CPacket54 ( unsigned char ucA, unsigned char ucB );
                                    CPacket54 ( unsigned char ucA, unsigned char ucB, const char* szText );
                                    ~CPacket54 ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b;
    char* m_szText;
};

#endif
