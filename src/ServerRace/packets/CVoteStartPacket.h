/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVoteStartPacket.h
*  PURPOSE:     Packet 49
*
*****************************************************************************/

#ifndef __CVOTESTARTPACKET_H
#define __CVOTESTARTPACKET_H

#include "CPacket.h"

class CVoteStartPacket : public CPacket
{
public:
                                    CVoteStartPacket ( void );
                                    CVoteStartPacket ( unsigned char ucA, unsigned char ucB, bool bC, const char* szTitle );
                                    ~CVoteStartPacket ( void )                                              { DeleteAll (); };

    void                    Add                         ( const char* szText );
    void                    DeleteAll                   ( void );
    unsigned int            Count                       ( void ) const                                              { return m_List.size (); };
    void                    SetC                        ( bool bC )                                                 { c = bC; };

    unsigned long           GetPacketID                 ( void ) const                                              { return 49; };
    unsigned long           GetFlags                    ( void ) const                                              { return PACKET_RELIABLE | PACKET_SEQUENCED; };

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char a, b;
    bool c;
    char m_szTitle [257];
    vector < char* > m_List;
};

#endif
