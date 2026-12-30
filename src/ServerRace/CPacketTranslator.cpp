/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPacketTranslator.cpp
*  PURPOSE:     Creates a packet from the data of a client
*
*****************************************************************************/

#include "StdInc.h"
#include "CPacketTranslator.h"
#include "packets/CPacket3.h"
#include "packets/CPlayerJoinDataPacket.h"
#include "packets/CPacket21.h"
#include "packets/CPacket22.h"
#include "packets/CPacket29.h"
#include "packets/CPlayerChangeNickPacket.h"
#include "packets/CPacket5.h"
#include "packets/CConsoleTextPacket.h"
#include "packets/CPlayerTextPacket.h"
#include "packets/CVehiclePuresyncPacket.h"
#include "packets/CKeysyncPacket.h"
#include "packets/CVoteStartPacket.h"
#include "packets/CPacket51.h"
#include "packets/CPacket48.h"
#include "packets/CVehicleChangePacket.h"
#include "packets/CPickupHitPacket.h"
#include "packets/CAdminChatPacket.h"
#include "packets/CPacket53.h"
#include "packets/CRelayPacket.h"
#include "packets/CPacket66.h"
#include "packets/CPacket67.h"
#include "packets/CPacket68.h"

CPacketTranslator::CPacketTranslator ( CPlayerManager* pPlayerManager )
{
    m_pPlayerManager = pPlayerManager;
}

CPacketTranslator::~CPacketTranslator ( void )
{
}

CPacket* CPacketTranslator::Translate ( const NetServerPlayerID& Socket, unsigned long ulPacketID, NetServerBitStreamInterface& BitStream )
{
    CPacket* pPacket = NULL;

    switch ( ulPacketID )
    {
        case 3:
            pPacket = new CPacket3;
            break;

        case 4:
            pPacket = new CPlayerJoinDataPacket;
            break;

        case 2:
            pPacket = new CPacket21;
            break;

        case 22:
            pPacket = new CPacket22;
            break;

        case 29:
            pPacket = new CPacket29;
            break;

        case 30:
            pPacket = new CPlayerChangeNickPacket;
            break;

        case 5:
            pPacket = new CPacket5;
            break;

        case 24:
            pPacket = new CConsoleTextPacket;
            break;

        case 62:
            pPacket = new CPlayerTextPacket;
            break;

        case 26:
            pPacket = new CVehiclePuresyncPacket;
            break;

        case 25:
            pPacket = new CKeysyncPacket;
            break;

        case 49:
            pPacket = new CVoteStartPacket;
            break;

        case 51:
            pPacket = new CPacket51;
            break;

        case 48:
            pPacket = new CPacket48;
            break;

        case 37:
            pPacket = new CVehicleChangePacket;
            break;

        case 40:
            pPacket = new CPickupHitPacket;
            break;

        case 52:
            pPacket = new CAdminChatPacket;
            break;

        case 53:
            pPacket = new CPacket53;
            break;

        case 59:
            pPacket = new CRelayPacket;
            break;

        case 66:
            pPacket = new CPacket66;
            break;

        case 67:
            pPacket = new CPacket67;
            break;

        case 68:
            pPacket = new CPacket68;
            break;

        default:
            break;
    }

    if ( pPacket )
    {
        pPacket->SetSource ( Socket );
        pPacket->SetSourcePlayer ( m_pPlayerManager->Get ( Socket ) );

        if ( !pPacket->Read ( BitStream ) )
        {
            delete pPacket;
            pPacket = NULL;
        }
    }

    return pPacket;
}
