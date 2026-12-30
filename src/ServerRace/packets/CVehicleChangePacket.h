/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CVehicleChangePacket.h
*  PURPOSE:     Packet 37
*
*****************************************************************************/

#ifndef __CVEHICLECHANGEPACKET_H
#define __CVEHICLECHANGEPACKET_H

#include "CPacket.h"

class CVehicleChangePacket : public CPacket
{
public:
                                    CVehicleChangePacket ( void );
                                    CVehicleChangePacket ( unsigned char ucPlayerID, unsigned short usModel, unsigned long ulColor );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Read                        ( NetServerBitStreamInterface& BitStream )                  { return true; };
    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char m_ucPlayerID;
    unsigned short m_usModel;
    unsigned long m_ulColor;
};

#endif
