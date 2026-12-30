/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CConsoleTextPacket.h
*  PURPOSE:     Packet 24
*
*****************************************************************************/

#ifndef __CCONSOLETEXTPACKET_H
#define __CCONSOLETEXTPACKET_H

#include "CPacket.h"

class CConsoleTextPacket : public CPacket
{
public:
                                    CConsoleTextPacket ( void );
                                    ~CConsoleTextPacket ( void );
    unsigned char           GetPlayerID                 ( void ) const                                              { return t; };
    void                    SetPlayerID                 ( unsigned char ucPlayerID )                                { t = ucPlayerID; };
    const char*             GetText                     ( void ) const                                              { return m_szText; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 24; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char t;
    char* m_szText;
};

#endif
