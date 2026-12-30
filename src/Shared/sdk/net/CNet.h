/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/net.dll
*  FILE:        sdk/net/CNet.h
*  PURPOSE:     Network subsystem interface
*
*****************************************************************************/

#ifndef __CNET_H
#define __CNET_H

#include "net_common.h"

class CNet
{
public:
    virtual void                    ResetNetwork                ( void ) = 0;
    virtual bool                    StartNetwork                ( const char* szServerHost, unsigned short usServerPort, const char* szServerPassword = 0 ) = 0;
    virtual void                    StopNetwork                 ( void ) = 0;
    virtual bool                    IsConnected                 ( void ) = 0;
    virtual void                    DoPulse                     ( void ) = 0;
    virtual void                    RegisterPacketHandler       ( PPACKETHANDLER pfnPacketHandler, bool bIsPrimaryPacketHandler = true ) = 0;
    virtual NetBitStreamInterface*  AllocateNetBitStream        ( void ) = 0;
    virtual void                    DeallocateNetBitStream      ( NetBitStreamInterface* bitStream ) = 0;
    virtual bool                    SendPacket                  ( unsigned char ucPacketID, NetBitStreamInterface* bitStream, NetPacketPriority packetPriority = PACKET_PRIORITY_LOW, NetPacketReliability packetReliability = PACKET_RELIABILITY_RELIABLE ) = 0;
    virtual void                    SetClientPort               ( unsigned short usClientPort ) = 0;
    virtual unsigned int            GetBitsSent                 ( void ) = 0;
    virtual unsigned int            GetBitsReceived             ( void ) = 0;
    virtual int                     GetMTUSize                  ( void ) = 0;
    virtual bool                    SetMTUSize                  ( int iSize ) = 0;
    virtual void                    SetStaticData               ( const char* szData, unsigned int uiLength ) = 0;
    virtual unsigned char           GetConnectionError          ( void ) = 0;
    virtual void                    SetConnectionError          ( unsigned char ucConnectionError ) = 0;
    virtual void                    Reset                       ( void ) = 0;
};

#endif
