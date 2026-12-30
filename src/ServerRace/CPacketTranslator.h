/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPacketTranslator.h
*  PURPOSE:     Creates a packet from the data of a client
*
*****************************************************************************/

#ifndef __CPACKETTRANSLATOR_H
#define __CPACKETTRANSLATOR_H

#include "packets/CPacket.h"

class CPacketTranslator
{
public:
                            CPacketTranslator           ( CPlayerManager* pPlayerManager );
                            ~CPacketTranslator          ( void );

    CPacket*                Translate                   ( const NetServerPlayerID& Socket, unsigned long ulPacketID, NetServerBitStreamInterface& BitStream );

private:
    CPlayerManager*         m_pPlayerManager;
};

#endif
