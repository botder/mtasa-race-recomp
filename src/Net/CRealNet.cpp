/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/net.dll
*  FILE:        CRealNet.cpp
*  PURPOSE:     Net module implementation on top of RakNet
*
*****************************************************************************/

#include "CRealNet.h"
#include "raknet/RakNetStatistics.h"
#include <string.h>

static inline unsigned char GetPacketIdentifier ( Packet* pPacket )
{
    if ( pPacket == 0 )
        return NET_INVALID_PACKET_ID;

    if ( pPacket->data[0] == ID_TIMESTAMP )
        return pPacket->data[ sizeof ( unsigned char ) + sizeof ( unsigned int ) ];

    return pPacket->data[0];
}


CRealNet::CRealNet ( void )
{
    m_pClient = RakNetworkFactory::GetRakClientInterface ();
    m_pfnPrimaryPacketHandler = m_pfnPacketHandler = 0;
    m_usClientPort = 0;
    m_szStaticData = 0;
    m_uiStaticDataLength = 0;
    m_ucConnectionError = 0;
}


CRealNet::~CRealNet ( void )
{
    StopNetwork ();

    RakNetworkFactory::DestroyRakClientInterface ( m_pClient );
    m_pClient = 0;

    if ( m_szStaticData )
    {
        delete [] m_szStaticData;
        m_szStaticData = 0;
    }
}


void CRealNet::ResetNetwork ( void )
{
}


bool CRealNet::StartNetwork ( const char* szServerHost, unsigned short usServerPort, const char* szServerPassword )
{
    StopNetwork ();

    if ( m_szStaticData )
        m_pClient->SetStaticClientData ( UNASSIGNED_PLAYER_ID, m_szStaticData, m_uiStaticDataLength );

    // The password is not used
    if ( !m_pClient->Connect ( ( char* ) szServerHost, usServerPort, m_usClientPort, 0, 1 ) )
    {
        StopNetwork ();
        return false;
    }

    m_pClient->StopOccasionalPing ();
    return true;
}


void CRealNet::StopNetwork ( void )
{
    ResetNetwork ();

    if ( m_pClient )
    {
        m_pClient->StopOccasionalPing ();
        m_pClient->Disconnect ( NET_DISCONNECT_DELAY );
    }
}


bool CRealNet::IsConnected ( void )
{
    return m_pClient->IsConnected ();
}


void CRealNet::DoPulse ( void )
{
    Packet* pPacket = m_pClient->Receive ();

    while ( pPacket )
    {
        unsigned char ucPacketID = GetPacketIdentifier ( pPacket );

        if ( ucPacketID != NET_INVALID_PACKET_ID )
        {
            if ( ucPacketID < NET_FIRST_USER_PACKET )
            {
                HandleRakNetPacket ( ucPacketID, pPacket );
            }
            else
            {
                unsigned char ucUserPacketID = ucPacketID - NET_FIRST_USER_PACKET;

                if ( ucUserPacketID != NET_INVALID_PACKET_ID )
                {
                    CNetBitStream bitStream ( ( const char* ) pPacket->data + 1, pPacket->length - 1, false );

                    HandlePacket ( ucUserPacketID, bitStream );
                }
            }
        }

        m_pClient->DeallocatePacket ( pPacket );
        pPacket = m_pClient->Receive ();
    }
}


void CRealNet::HandlePacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    if ( m_pfnPrimaryPacketHandler )
    {
        if ( !m_pfnPrimaryPacketHandler ( ucPacketID, bitStream ) )
        {
            if ( m_pfnPacketHandler )
                m_pfnPacketHandler ( ucPacketID, bitStream );
        }
    }
}


void CRealNet::RegisterPacketHandler ( PPACKETHANDLER pfnPacketHandler, bool bIsPrimaryPacketHandler )
{
    if ( bIsPrimaryPacketHandler )
    {
        m_pfnPrimaryPacketHandler = pfnPacketHandler;
    }
    else
    {
        if ( m_pfnPrimaryPacketHandler == 0 )
            m_pfnPrimaryPacketHandler = pfnPacketHandler;
        else
            m_pfnPacketHandler = pfnPacketHandler;
    }
}


NetBitStreamInterface* CRealNet::AllocateNetBitStream ( void )
{
    return new CNetBitStream;
}


void CRealNet::DeallocateNetBitStream ( NetBitStreamInterface* bitStream )
{
    delete bitStream;
}


bool CRealNet::SendPacket ( unsigned char ucPacketID, NetBitStreamInterface* bitStream, NetPacketPriority packetPriority, NetPacketReliability packetReliability )
{
    RakNet::BitStream rakBitStream;
    rakBitStream.Write ( ( unsigned char ) ( ucPacketID + NET_FIRST_USER_PACKET ) );

    if ( bitStream && bitStream->GetNumberOfBytesUsed () > 0 )
    {
        const char* szData = ( const char* ) ( ( CNetBitStream* ) bitStream )->m_pBitStream->GetData ();
        rakBitStream.Write ( szData, bitStream->GetNumberOfBytesUsed () );
    }

    // RakNet has the system priority before the high priority
    return m_pClient->Send ( &rakBitStream, ( PacketPriority ) ( packetPriority + 1 ), ( PacketReliability ) packetReliability, 0 );
}


unsigned int CRealNet::GetBitsSent ( void )
{
    return m_pClient->GetStatistics ()->totalBitsSent;
}


unsigned int CRealNet::GetBitsReceived ( void )
{
    return m_pClient->GetStatistics ()->bitsReceived;
}


int CRealNet::GetMTUSize ( void )
{
    return m_pClient->GetMTUSize ();
}


bool CRealNet::SetMTUSize ( int iSize )
{
    return m_pClient->SetMTUSize ( iSize );
}


void CRealNet::SetStaticData ( const char* szData, unsigned int uiLength )
{
    if ( m_szStaticData )
    {
        delete [] m_szStaticData;
        m_szStaticData = 0;
    }

    m_uiStaticDataLength = uiLength;
    m_szStaticData = new char [ uiLength ];
    memcpy ( m_szStaticData, szData, m_uiStaticDataLength );
}


unsigned char CRealNet::GetConnectionError ( void )
{
    return m_ucConnectionError;
}


void CRealNet::SetConnectionError ( unsigned char ucConnectionError )
{
    m_ucConnectionError = ucConnectionError;
}


void CRealNet::Reset ( void )
{
    RegisterPacketHandler ( 0, true );
    StopNetwork ();
    SetConnectionError ( 0 );
}
