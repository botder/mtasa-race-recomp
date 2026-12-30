/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CKeysyncPacket.h
*  PURPOSE:     Packet 25
*
*****************************************************************************/

#ifndef __CKEYSYNCPACKET_H
#define __CKEYSYNCPACKET_H

#include "CPacket.h"

class CKeysyncPacket : public CPacket
{
public:
                                    CKeysyncPacket ( void );
    unsigned char           GetPlayerID                 ( void ) const                                              { return m_ucPlayerID; };
    void                    SetPlayerID                 ( unsigned char ucPlayerID )                                { m_ucPlayerID = ucPlayerID; };
    CKeys                   GetKeys                     ( void ) const                                              { return m_Keys; };
    unsigned long           GetPacketID                 ( void ) const                                              { return 25; };
    unsigned long           GetFlags                    ( void ) const                                              { return 0; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char m_ucPlayerID;
    CKeys m_Keys;
    CKeys m_LastKeys;
};

#endif
