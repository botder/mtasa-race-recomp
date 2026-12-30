/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        CRealNetServer.cpp
*  PURPOSE:     Net server module implementation on top of RakNet
*
*****************************************************************************/

#include "CRealNetServer.h"
#include "raknet/RakNetStatistics.h"

static inline unsigned char GetPacketIdentifier ( Packet* pPacket )
{
    if ( pPacket == 0 )
        return NET_INVALID_PACKET_ID;

    if ( pPacket->data[0] == ID_TIMESTAMP )
        return pPacket->data[ sizeof ( unsigned char ) + sizeof ( unsigned int ) ];

    return pPacket->data[0];
}


CRealNetServer::CRealNetServer ( void )
{
    m_pServer = RakNetworkFactory::GetRakServerInterface ();
    m_pfnPrimaryPacketHandler = m_pfnPacketHandler = 0;
}


CRealNetServer::~CRealNetServer ( void )
{
    StopNetwork ();

    RakNetworkFactory::DestroyRakServerInterface ( m_pServer );
    m_pServer = 0;
}


bool CRealNetServer::StartNetwork ( unsigned short usServerPort, unsigned short usAllowedPlayers )
{
    StopNetwork ();

    m_pServer->InitializeSecurity ( 0, 0 );

    if ( !m_pServer->Start ( usAllowedPlayers, 0, 4, usServerPort ) )
        return false;

    m_pServer->StopSynchronizedRandomInteger ();
    m_pServer->StartOccasionalPing ();

    return true;
}


void CRealNetServer::StopNetwork ( void )
{
    ResetNetwork ();

    if ( m_pServer )
    {
        m_pServer->DisableSecurity ();
        m_pServer->StopOccasionalPing ();
        m_pServer->Disconnect ( NET_DISCONNECT_DELAY );
    }
}


void CRealNetServer::ResetNetwork ( void )
{
}


void CRealNetServer::DoPulse ( void )
{
    Packet* pPacket = m_pServer->Receive ();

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
                    CNetServerPlayerID playerID ( pPacket->playerId );
                    CNetServerBitStream bitStream ( ( const char* ) pPacket->data + 1, pPacket->length - 1, false );

                    HandlePacket ( ucUserPacketID, playerID, bitStream );
                }
            }
        }

        m_pServer->DeallocatePacket ( pPacket );
        pPacket = m_pServer->Receive ();
    }
}


void CRealNetServer::HandlePacket ( unsigned char ucPacketID, NetServerPlayerID& playerID, NetServerBitStreamInterface& bitStream )
{
    if ( m_pfnPrimaryPacketHandler )
    {
        if ( !m_pfnPrimaryPacketHandler ( ucPacketID, playerID, bitStream ) )
        {
            if ( m_pfnPacketHandler )
                m_pfnPacketHandler ( ucPacketID, playerID, bitStream );
        }
    }
}


void CRealNetServer::RegisterPacketHandler ( PPACKETHANDLER pfnPacketHandler, bool bIsPrimaryPacketHandler )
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


NetServerBitStreamInterface* CRealNetServer::AllocateNetServerBitStream ( void )
{
    return new CNetServerBitStream;
}


void CRealNetServer::DeallocateNetServerBitStream ( NetServerBitStreamInterface* bitStream )
{
    delete bitStream;
}


unsigned int CRealNetServer::GetBitsReceived ( NetServerPlayerID& playerID )
{
    PlayerID rakPlayerID;
    rakPlayerID.binaryAddress = playerID.GetBinaryAddress ();
    rakPlayerID.port = playerID.GetPort ();

    return m_pServer->GetStatistics ( rakPlayerID )->bitsReceived;
}


int CRealNetServer::GetPing ( NetServerPlayerID& playerID )
{
    PlayerID rakPlayerID;
    rakPlayerID.binaryAddress = playerID.GetBinaryAddress ();
    rakPlayerID.port = playerID.GetPort ();

    return m_pServer->GetAveragePing ( rakPlayerID );
}


unsigned int CRealNetServer::GetBitsSent ( NetServerPlayerID& playerID )
{
    PlayerID rakPlayerID;
    rakPlayerID.binaryAddress = playerID.GetBinaryAddress ();
    rakPlayerID.port = playerID.GetPort ();

    return m_pServer->GetStatistics ( rakPlayerID )->totalBitsSent;
}


bool CRealNetServer::SendPacket ( unsigned char ucPacketID, NetServerPlayerID& playerID, NetServerBitStreamInterface* bitStream, bool bBroadcast, NetServerPacketPriority packetPriority, NetServerPacketReliability packetReliability )
{
    PlayerID rakPlayerID;
    rakPlayerID.binaryAddress = playerID.GetBinaryAddress ();
    rakPlayerID.port = playerID.GetPort ();

    RakNet::BitStream rakBitStream;
    rakBitStream.Write ( ( unsigned char ) ( ucPacketID + NET_FIRST_USER_PACKET ) );

    if ( bitStream && bitStream->GetNumberOfBytesUsed () > 0 )
    {
        const char* szData = ( const char* ) ( ( CNetServerBitStream* ) bitStream )->m_pBitStream->GetData ();
        rakBitStream.Write ( szData, bitStream->GetNumberOfBytesUsed () );
    }

    // RakNet has the system priority before the high priority
    return m_pServer->Send ( &rakBitStream, ( PacketPriority ) ( packetPriority + 1 ), ( PacketReliability ) packetReliability, 0, rakPlayerID, bBroadcast );
}


void CRealNetServer::GetPlayerIP ( NetServerPlayerID& playerID, char strIP[22], unsigned short* usPort )
{
    PlayerID rakPlayerID;
    rakPlayerID.binaryAddress = playerID.GetBinaryAddress ();
    rakPlayerID.port = playerID.GetPort ();

    m_pServer->GetPlayerIPFromID ( rakPlayerID, strIP, usPort );
}


void CRealNetServer::AddBan ( const char* szIP )
{
    m_pServer->AddToBanList ( szIP );
}


void CRealNetServer::RemoveBan ( const char* szIP )
{
    m_pServer->RemoveFromBanList ( szIP );
}


bool CRealNetServer::IsBanned ( const char* szIP )
{
    return m_pServer->IsBanned ( szIP );
}


void CRealNetServer::Kick ( NetServerPlayerID& playerID )
{
    PlayerID rakPlayerID;
    rakPlayerID.binaryAddress = playerID.GetBinaryAddress ();
    rakPlayerID.port = playerID.GetPort ();

    m_pServer->Kick ( rakPlayerID );
}


void CRealNetServer::SetPassword ( char* szPassword )
{
    m_pServer->SetPassword ( szPassword );
}


void CRealNetServer::SetMaximumIncomingConnections ( unsigned short numberAllowed )
{
    m_pServer->SetAllowedPlayers ( numberAllowed );
}
