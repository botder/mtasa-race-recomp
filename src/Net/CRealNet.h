/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/net.dll
*  FILE:        CRealNet.h
*  PURPOSE:     Net module implementation on top of RakNet
*
*****************************************************************************/

#ifndef __CREALNET_H
#define __CREALNET_H

#include "sdk/net/CNet.h"
#include "CNetBitStream.h"
#include "raknet/RakClientInterface.h"
#include "raknet/RakNetworkFactory.h"
#include "raknet/PacketEnumerations.h"

// The first packet ID that RakNet leaves to the application
#define NET_FIRST_USER_PACKET   48

class CRealNet : public CNet
{
public:
                                    CRealNet                    ( void );
                                    ~CRealNet                   ( void );

    virtual void                    ResetNetwork                ( void );
    virtual bool                    StartNetwork                ( const char* szServerHost, unsigned short usServerPort, const char* szServerPassword = 0 );
    virtual void                    StopNetwork                 ( void );
    virtual bool                    IsConnected                 ( void );
    virtual void                    DoPulse                     ( void );
    virtual void                    RegisterPacketHandler       ( PPACKETHANDLER pfnPacketHandler, bool bIsPrimaryPacketHandler = true );
    virtual NetBitStreamInterface*  AllocateNetBitStream        ( void );
    virtual void                    DeallocateNetBitStream      ( NetBitStreamInterface* bitStream );
    virtual bool                    SendPacket                  ( unsigned char ucPacketID, NetBitStreamInterface* bitStream, NetPacketPriority packetPriority = PACKET_PRIORITY_LOW, NetPacketReliability packetReliability = PACKET_RELIABILITY_RELIABLE );
    virtual void                    SetClientPort               ( unsigned short usClientPort ) { m_usClientPort = usClientPort; };
    virtual unsigned int            GetBitsSent                 ( void );
    virtual unsigned int            GetBitsReceived             ( void );
    virtual int                     GetMTUSize                  ( void );
    virtual bool                    SetMTUSize                  ( int iSize );
    virtual void                    SetStaticData               ( const char* szData, unsigned int uiLength );
    virtual unsigned char           GetConnectionError          ( void );
    virtual void                    SetConnectionError          ( unsigned char ucConnectionError );
    virtual void                    Reset                       ( void );

private:
    void                            HandlePacket                ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );
    int                             HandleRakNetPacket          ( unsigned char ucPacketID, Packet* pPacket );

    int                             Packet_ConnectionAccepted   ( Packet* pPacket );
    int                             Packet_ReceivedStaticData   ( Packet* pPacket );

    RakClientInterface*             m_pClient;
    PPACKETHANDLER                  m_pfnPrimaryPacketHandler;
    PPACKETHANDLER                  m_pfnPacketHandler;
    unsigned short                  m_usClientPort;
    char*                           m_szStaticData;
    unsigned int                    m_uiStaticDataLength;
    unsigned char                   m_ucConnectionError;
};

#endif
