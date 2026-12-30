/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        CRealNetServer.Packets.cpp
*  PURPOSE:     Handling of the packets that RakNet itself produces
*
*****************************************************************************/

#include "CRealNetServer.h"


int CRealNetServer::Packet_NewIncomingConnection ( Packet* pPacket )
{
    CNetServerPlayerID playerID ( pPacket->playerId );
    CNetServerBitStream bitStream;
    bitStream.Write ( ( const char* ) pPacket->data + 1, pPacket->length - 1 );

    HandlePacket ( PACKET_ID_PLAYER_JOIN, playerID, bitStream );
    return 1;
}


int CRealNetServer::Packet_Disconnection ( Packet* pPacket )
{
    CNetServerPlayerID playerID ( pPacket->playerId );
    CNetServerBitStream bitStream;
    bitStream.Write ( ( const char* ) pPacket->data + 1, pPacket->length - 1 );

    HandlePacket ( PACKET_ID_PLAYER_QUIT, playerID, bitStream );
    return 1;
}


int CRealNetServer::Packet_ConnectionLost ( Packet* pPacket )
{
    CNetServerPlayerID playerID ( pPacket->playerId );
    CNetServerBitStream bitStream;
    bitStream.Write ( ( const char* ) pPacket->data + 1, pPacket->length - 1 );

    HandlePacket ( PACKET_ID_PLAYER_QUIT, playerID, bitStream );
    return 1;
}


int CRealNetServer::Packet_ReceivedStaticData ( Packet* pPacket )
{
    CNetServerPlayerID playerID ( pPacket->playerId );
    CNetServerBitStream bitStream;
    bitStream.Write ( ( const char* ) pPacket->data + 1, pPacket->length - 1 );

    HandlePacket ( PACKET_ID_PLAYER_JOINDATA, playerID, bitStream );
    return 1;
}


int CRealNetServer::HandleRakNetPacket ( unsigned char ucPacketID, Packet* pPacket )
{
    int iResult = 0;

    switch ( ucPacketID )
    {
        case ID_NEW_INCOMING_CONNECTION:
            iResult = Packet_NewIncomingConnection ( pPacket );
            break;

        case ID_DISCONNECTION_NOTIFICATION:
            iResult = Packet_Disconnection ( pPacket );
            break;

        case ID_CONNECTION_LOST:
            iResult = Packet_ConnectionLost ( pPacket );
            break;

        case ID_RECEIVED_STATIC_DATA:
            iResult = Packet_ReceivedStaticData ( pPacket );
            break;
    }

    return iResult;
}


// The linker drops this function and UnusedLeaf in raknet/StringCompressor.cpp, so neither is in the DLL. They stand in for unknown
// functions that the original must have had: /OPT:ICF keeps the same copies of most identical functions only with two such functions.
int UnusedLeaf ( int a );

int UnusedCaller ( int a )
{
    a += 3;
    a = UnusedLeaf ( a );
    a = UnusedLeaf ( a );
    return a;
}
