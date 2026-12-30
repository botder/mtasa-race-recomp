/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CTextListPacket.h
*  PURPOSE:     Packet 47
*
*****************************************************************************/

#ifndef __CTEXTLISTPACKET_H
#define __CTEXTLISTPACKET_H

#include "CPacket.h"

class CTextListPacket : public CPacket
{
public:
                                    ~CTextListPacket ( void )                                               { DeleteAll (); };

    void                    Add                         ( const char* szText );
    void                    DeleteAll                   ( void );

    unsigned long           GetPacketID                 ( void ) const                                              { return 47; };
    unsigned long           GetFlags                    ( void ) const                                              { return 1; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    list < char* > m_List;
};

#endif
