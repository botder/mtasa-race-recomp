/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        CRealNetServer.h
*  PURPOSE:     Net server module implementation on top of RakNet
*
*****************************************************************************/

#ifndef __CREALNETSERVER_H
#define __CREALNETSERVER_H

#include "sdk/net/CNetServer.h"
#include "CNetServerBitStream.h"
#include "CNetServerPlayerID.h"
#include "raknet/RakServerInterface.h"
#include "raknet/RakNetworkFactory.h"
#include "raknet/PacketEnumerations.h"

// The first packet ID that RakNet leaves to the application
#define NET_FIRST_USER_PACKET   48
#define NET_INVALID_PACKET_ID   255
#define NET_DISCONNECT_DELAY    30

class CRealNetServer : public CNetServer
{
public:
                                            CRealNetServer                  ( void );

    virtual bool                            StartNetwork                    ( unsigned short usServerPort, unsigned short usAllowedPlayers );
    virtual void                            StopNetwork                     ( void );
    virtual void                            ResetNetwork                    ( void );
    virtual void                            DoPulse                         ( void );
    virtual void                            RegisterPacketHandler           ( PPACKETHANDLER pfnPacketHandler, bool bIsPrimaryPacketHandler = true );
    virtual unsigned int                    GetBitsSent                     ( NetServerPlayerID& playerID );
    virtual unsigned int                    GetBitsReceived                 ( NetServerPlayerID& playerID );
    virtual int                             GetPing                         ( NetServerPlayerID& playerID );
    virtual NetServerBitStreamInterface*    AllocateNetServerBitStream      ( void );
    virtual void                            DeallocateNetServerBitStream    ( NetServerBitStreamInterface* bitStream );
    virtual bool                            SendPacket                      ( unsigned char ucPacketID, NetServerPlayerID& playerID, NetServerBitStreamInterface* bitStream, bool bBroadcast = false, NetServerPacketPriority packetPriority = PACKET_PRIORITY_LOW, NetServerPacketReliability packetReliability = PACKET_RELIABILITY_RELIABLE );
    virtual void                            GetPlayerIP                     ( NetServerPlayerID& playerID, char strIP[22], unsigned short* usPort );
    virtual void                            AddBan                          ( const char* szIP );
    virtual void                            RemoveBan                       ( const char* szIP );
    virtual bool                            IsBanned                        ( const char* szIP );
    virtual void                            Kick                            ( NetServerPlayerID& playerID );
    virtual void                            SetPassword                     ( char* szPassword );
    virtual void                            SetMaximumIncomingConnections   ( unsigned short numberAllowed );

    virtual                                 ~CRealNetServer                 ( void );

private:
    void                                    HandlePacket                    ( unsigned char ucPacketID, NetServerPlayerID& playerID, NetServerBitStreamInterface& bitStream );
    int                                     HandleRakNetPacket              ( unsigned char ucPacketID, Packet* pPacket );

    int                                     Packet_NewIncomingConnection    ( Packet* pPacket );
    int                                     Packet_Disconnection            ( Packet* pPacket );
    int                                     Packet_ConnectionLost           ( Packet* pPacket );
    int                                     Packet_ReceivedStaticData       ( Packet* pPacket );

    RakServerInterface*                     m_pServer;
    PPACKETHANDLER                          m_pfnPrimaryPacketHandler;
    PPACKETHANDLER                          m_pfnPacketHandler;
};

#endif
