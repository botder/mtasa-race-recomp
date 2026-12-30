/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/net.dll
*  FILE:        sdk/net/net_common.h
*  PURPOSE:     Net common defines
*
*****************************************************************************/

#ifndef __NET_COMMON_H
#define __NET_COMMON_H

#include "net_bitstream.h"
#include "net_packetenums.h"

#define NET_DISCONNECT_DELAY    30
#define NET_INVALID_PACKET_ID   255

typedef bool (*PPACKETHANDLER) ( unsigned char, NetBitStreamInterface& );

enum NetPacketPriority
{
    PACKET_PRIORITY_HIGH = 0,
    PACKET_PRIORITY_MEDIUM,
    PACKET_PRIORITY_LOW
};

enum NetPacketReliability
{
    PACKET_RELIABILITY_UNRELIABLE = 0,
    PACKET_RELIABILITY_UNRELIABLE_SEQUENCED,
    PACKET_RELIABILITY_RELIABLE,
    PACKET_RELIABILITY_RELIABLE_ORDERED,
    PACKET_RELIABILITY_RELIABLE_SEQUENCED
};

#endif
