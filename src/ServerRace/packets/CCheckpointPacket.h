/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        packets/CCheckpointPacket.h
*  PURPOSE:     Packet 34
*
*****************************************************************************/

#ifndef __CCHECKPOINTPACKET_H
#define __CCHECKPOINTPACKET_H

#include "CPacket.h"

class CCheckpointPacket : public CPacket
{
public:
                                    CCheckpointPacket ( unsigned char ucID, const CVector& vecPosition, unsigned char ucType, float fSize, unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue );
    unsigned long           GetPacketID                 ( void ) const;
    unsigned long           GetFlags                    ( void ) const;

    bool                    Write                       ( NetServerBitStreamInterface& BitStream ) const;

private:
    unsigned char m_ucID;
    CVector m_vecPosition;
    unsigned char m_ucType;
    float m_fSize;
    unsigned char m_ucRed, m_ucGreen, m_ucBlue;
};

#endif
