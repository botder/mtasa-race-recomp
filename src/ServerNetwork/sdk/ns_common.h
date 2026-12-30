/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        sdk/ns_common.h
*  PURPOSE:     Net common defines
*
*****************************************************************************/

#ifndef __NS_COMMON_H
#define __NS_COMMON_H

#include "ns_bitstream.h"
#include "ns_packetenums.h"
#include "ns_playerid.h"

const NetServerPlayerID NET_INVALID_PLAYER_ID;

typedef bool (*PPACKETHANDLER) ( unsigned char, NetServerPlayerID&, NetServerBitStreamInterface& );

enum NetServerPacketPriority
{
    PACKET_PRIORITY_HIGH = 0,
    PACKET_PRIORITY_MEDIUM,
    PACKET_PRIORITY_LOW
};

enum NetServerPacketReliability
{
    PACKET_RELIABILITY_UNRELIABLE = 0,
    PACKET_RELIABILITY_UNRELIABLE_SEQUENCED,
    PACKET_RELIABILITY_RELIABLE,
    PACKET_RELIABILITY_RELIABLE_ORDERED,
    PACKET_RELIABILITY_RELIABLE_SEQUENCED
};

#endif
