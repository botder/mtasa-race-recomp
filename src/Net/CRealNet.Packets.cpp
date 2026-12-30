/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/net.dll
*  FILE:        CRealNet.Packets.cpp
*  PURPOSE:     Handling of the packets that RakNet itself produces
*
*****************************************************************************/

#include "CRealNet.h"


int CRealNet::Packet_ConnectionAccepted ( Packet* pPacket )
{
    CNetBitStream bitStream ( ( const char* ) pPacket->data + 1, pPacket->length - 1, false );

    HandlePacket ( PACKET_ID_SERVER_JOIN, bitStream );
    return 1;
}


int CRealNet::Packet_ReceivedStaticData ( Packet* pPacket )
{
    CNetBitStream bitStream ( ( const char* ) pPacket->data + 1, pPacket->length - 1, false );

    HandlePacket ( PACKET_ID_SERVER_JOIN_DATA, bitStream );
    return 1;
}


int CRealNet::HandleRakNetPacket ( unsigned char ucPacketID, Packet* pPacket )
{
    int iResult = 0;

    switch ( ucPacketID )
    {
        case ID_RSA_PUBLIC_KEY_MISMATCH:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_REMOTE_DISCONNECTION_NOTIFICATION:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_REMOTE_CONNECTION_LOST:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_REMOTE_NEW_INCOMING_CONNECTION:
            iResult = 0;
            break;

        case ID_REMOTE_EXISTING_CONNECTION:
            iResult = 0;
            break;

        case ID_REMOTE_STATIC_DATA:
            iResult = 0;
            break;

        case ID_CONNECTION_BANNED:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_CONNECTION_REQUEST_ACCEPTED:
            iResult = Packet_ConnectionAccepted ( pPacket );
            break;

        case ID_NO_FREE_INCOMING_CONNECTIONS:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_DISCONNECTION_NOTIFICATION:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_CONNECTION_LOST:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_RECEIVED_STATIC_DATA:
            iResult = Packet_ReceivedStaticData ( pPacket );
            break;

        case ID_INVALID_PASSWORD:
            iResult = 0;
            SetConnectionError ( ucPacketID );
            break;

        case ID_MODIFIED_PACKET:
            iResult = 0;
            break;

        case ID_REMOTE_PORT_REFUSED:
            iResult = 0;
            break;
    }

    return iResult;
}
