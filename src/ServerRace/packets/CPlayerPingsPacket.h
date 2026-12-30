/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerPingsPacket.h
*  PURPOSE:     Packet 61
*
*****************************************************************************/

#ifndef __CPLAYERPINGSPACKET_H
#define __CPLAYERPINGSPACKET_H

#include "CPacket.h"

class CPlayerPingsPacket : public CPacket
{
public:
    void                    Add                         ( CPlayer* pPlayer )                                        { m_List.push_back ( pPlayer ); };

    unsigned long           GetPacketID                 ( void ) const                                              { return 61; };
    unsigned long           GetFlags                    ( void ) const                                              { return 0; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    vector < CPlayer* > m_List;
};

#endif
