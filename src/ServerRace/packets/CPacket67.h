/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket67.h
*  PURPOSE:     Packet 67, answers of a client to the anti-cheat checks
*
*****************************************************************************/

#ifndef __CPACKET67_H
#define __CPACKET67_H

#include "CPacket.h"

struct SPacket67Item
{
    unsigned long   ulValue;
    bool            bUnreadable;
};

class CPacket67 : public CPacket
{
public:
    unsigned long           GetPacketID                 ( void ) const                                              { return 67; };
    unsigned long           GetFlags                    ( void ) const                                              { return 1; };

    bool                    Read                        ( NetServerBitStreamInterface& BitStream );

    vector < SPacket67Item > ::iterator IterBegin       ( void )                                                    { return m_List.begin (); };
    vector < SPacket67Item > ::iterator IterEnd         ( void )                                                    { return m_List.end (); };

private:
    vector < SPacket67Item > m_List;
};

#endif
