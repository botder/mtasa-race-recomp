/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CAdminChatPacket.h
*  PURPOSE:     Packet 52
*
*****************************************************************************/

#ifndef __CADMINCHATPACKET_H
#define __CADMINCHATPACKET_H

#include "CPacket.h"

class CAdminChatPacket : public CPacket
{
public:
                                    CAdminChatPacket ( void );
                                    CAdminChatPacket ( unsigned char ucA, const char* szText );
                                    ~CAdminChatPacket ( void );
    char*                   GetText                     ( void );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a;
    char* m_szText;
};

#endif
