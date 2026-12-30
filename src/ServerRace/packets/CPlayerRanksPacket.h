/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPlayerRanksPacket.h
*  PURPOSE:     Packet 46
*
*****************************************************************************/

#ifndef __CPLAYERRANKSPACKET_H
#define __CPLAYERRANKSPACKET_H

#include "CPacket.h"

class CPlayerRanksPacket : public CPacket
{
public:
    void                    Add                         ( CPlayer* pPlayer )                                                            { m_List.push_back ( pPlayer ); };

    unsigned long           GetPacketID                 ( void ) const                                              { return 46; };
    unsigned long           GetFlags                    ( void ) const                                              { return 0; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    list < CPlayer* > m_List;
};

#endif
