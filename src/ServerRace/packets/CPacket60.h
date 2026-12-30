/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket60.h
*  PURPOSE:     Packet 60
*
*****************************************************************************/

#ifndef __CPACKET60_H
#define __CPACKET60_H

#include "CPacket.h"

class CPacket60 : public CPacket
{
public:
                                    CPacket60 ( const char* szText );
                                    CPacket60 ( const char* szText, unsigned long ulType );
                                    ~CPacket60 ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    char* m_szText;
    unsigned long m_ulType;
};

#endif
