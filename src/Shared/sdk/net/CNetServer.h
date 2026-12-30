/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/net/CNetServer.h
*  PURPOSE:     Net server module interface
*
*****************************************************************************/

#ifndef __CNETSERVER_H
#define __CNETSERVER_H

#include "ns_common.h"

class CNetServer
{
public:
    virtual bool                            StartNetwork                    ( unsigned short usServerPort, unsigned short usAllowedPlayers ) = 0;
    virtual void                            StopNetwork                     ( void ) = 0;
    virtual void                            ResetNetwork                    ( void ) = 0;
    virtual void                            DoPulse                         ( void ) = 0;
    virtual void                            RegisterPacketHandler           ( PPACKETHANDLER pfnPacketHandler, bool bIsPrimaryPacketHandler = true ) = 0;
    virtual unsigned int                    GetBitsSent                     ( NetServerPlayerID& playerID ) = 0;
    virtual unsigned int                    GetBitsReceived                 ( NetServerPlayerID& playerID ) = 0;
    virtual int                             GetPing                         ( NetServerPlayerID& playerID ) = 0;
    virtual NetServerBitStreamInterface*    AllocateNetServerBitStream      ( void ) = 0;
    virtual void                            DeallocateNetServerBitStream    ( NetServerBitStreamInterface* bitStream ) = 0;
    virtual bool                            SendPacket                      ( unsigned char ucPacketID, NetServerPlayerID& playerID, NetServerBitStreamInterface* bitStream, bool bBroadcast = false, NetServerPacketPriority packetPriority = PACKET_PRIORITY_LOW, NetServerPacketReliability packetReliability = PACKET_RELIABILITY_RELIABLE ) = 0;
    virtual void                            GetPlayerIP                     ( NetServerPlayerID& playerID, char strIP[22], unsigned short* usPort ) = 0;
    virtual void                            AddBan                          ( const char* szIP ) = 0;
    virtual void                            RemoveBan                       ( const char* szIP ) = 0;
    virtual bool                            IsBanned                        ( const char* szIP ) = 0;
    virtual void                            Kick                            ( NetServerPlayerID& playerID ) = 0;
    virtual void                            SetPassword                     ( char* szPassword ) = 0;
    virtual void                            SetMaximumIncomingConnections   ( unsigned short numberAllowed ) = 0;
};

#endif
