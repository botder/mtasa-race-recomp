/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CPacket.h
*  PURPOSE:     Base class of all packets
*
*****************************************************************************/

#ifndef __CPACKET_H
#define __CPACKET_H

#include "sdk/net/ns_playerid.h"
#include "sdk/net/ns_bitstream.h"
#include "CPlayer.h"

enum { PACKET_RELIABLE = 1, PACKET_SEQUENCED = 2, PACKET_LOW_PRIORITY = 4 };
class CPacket
{
public:
                                    CPacket             ( void );
    virtual                         ~CPacket            ( void ) {};
    virtual unsigned long           GetPacketID         ( void ) const = 0;
    virtual unsigned long           GetFlags            ( void ) const = 0;
    virtual bool                    Read                ( NetServerBitStreamInterface& BitStream )          { return false; };
    virtual bool                    Write               ( NetServerBitStreamInterface& BitStream ) const    { return false; };
    virtual unsigned long           GetSourceIP         ( void ) const                                      { return m_Source.GetBinaryAddress (); };
    virtual void                    Send                ( CPlayer* pPlayer ) const                          { pPlayer->Send ( *this ); };

    const NetServerPlayerID&        GetSource           ( void ) const                                      { return m_Source; };
    CPlayer*                        GetSourcePlayer     ( void ) const                                      { return m_pSourcePlayer; };
    void                            SetSourcePlayer     ( CPlayer* pPlayer )                                { m_pSourcePlayer = pPlayer; };
    void                            SetSource           ( const NetServerPlayerID& Source )                 { m_Source = Source; };

protected:
    CPlayer*                        m_pSourcePlayer;
    NetServerPlayerID               m_Source;
};

#endif
