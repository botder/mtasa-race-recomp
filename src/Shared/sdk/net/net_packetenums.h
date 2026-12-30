/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/net.dll
*  FILE:        sdk/net/net_packetenums.h
*  PURPOSE:     Net packet enumerations
*
*****************************************************************************/

#ifndef __NET_PACKETENUMS_H
#define __NET_PACKETENUMS_H

enum
{
    PACKET_ID_SERVER_JOIN = 0,
    PACKET_ID_SERVER_JOIN_DATA,
    PACKET_ID_SERVER_JOIN_COMPLETE,

    PACKET_ID_PLAYER_JOIN,
    PACKET_ID_PLAYER_JOINDATA,
    PACKET_ID_PLAYER_QUIT
};

#endif
