/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CAdmin.cpp
*  PURPOSE:     Admin commands and messages
*
*****************************************************************************/

#include "StdInc.h"

// Player IDs that stand for something else
#define ADMIN_CONSOLE 0xFF
#define ADMIN_REMOTE 0xFE


CAdmin::CAdmin ( void )
{
    m_ulUnknown00 = 0;
}


void CAdmin::SendCommand ( const char* szCommand )
{
    unsigned short usLength = static_cast < unsigned short > ( strlen ( szCommand ) );
    if ( usLength > 0 )
    {
        NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
        if ( pBitStream )
        {
            pBitStream->Write ( usLength );
            pBitStream->Write ( szCommand, usLength );

            g_pNet->SendPacket ( PACKET_ID_ADMIN_MESSAGE, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
            g_pNet->DeallocateNetBitStream ( pBitStream );
        }
    }
}


void CAdmin::SendLogin ( const char* szPassword )
{
    CClientPlayer* pLocalPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
    if ( pLocalPlayer )
    {
        if ( pLocalPlayer->GetAdminLevel () == 0 )
        {
            unsigned short usLength = static_cast < unsigned short > ( strlen ( szPassword ) );
            if ( usLength > 0 )
            {
                NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                if ( pBitStream )
                {
                    pBitStream->Write ( usLength );
                    pBitStream->Write ( szPassword, usLength );

                    g_pNet->SendPacket ( PACKET_ID_ADMIN_LOGIN, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                    g_pNet->DeallocateNetBitStream ( pBitStream );
                }
            }
        }
        else
        {
            g_pCore->GetConsole ()->Printf ( "You are already logged into admin. (AdminLevel: %u)", pLocalPlayer->GetAdminLevel () );
        }
    }
}


void CAdmin::Packet_Message ( NetBitStreamInterface& bitStream )
{
    unsigned short usLength = 0;
    unsigned char ucType = 0;
    bitStream.Read ( usLength );
    bitStream.Read ( ucType );
    if ( usLength > 0 )
    {
        char* szMessage = new char [ usLength + 1 ];
        memset ( szMessage, 0, usLength + 1 );
        if ( usLength > 0 )
        {
            bitStream.Read ( szMessage, usLength );
        }

        if ( ucType == 1 )
        {
            g_pCore->ChatPrintf ( "%s", szMessage );
        }
        else
        {
            g_pCore->GetConsole ()->Printf ( "%s", szMessage );
        }

        delete [] szMessage;
    }
}


void CAdmin::Packet_Login ( NetBitStreamInterface& bitStream )
{
    unsigned char ucID = 0xFF;
    unsigned char ucResult = 0xFF;
    unsigned char ucLevel = 0;
    bitStream.Read ( ucID );
    bitStream.Read ( ucResult );
    bitStream.Read ( ucLevel );

    if ( g_pClientGame->IsGameInitialized () )
    {
        CClientPlayer* pPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucID );
        CClientPlayer* pLocalPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
        if ( pPlayer )
        {
            if ( ucResult == 0 )
            {
                const char* szNick = pPlayer->GetNick ();
                if ( szNick && ucLevel > 0 )
                {
                    g_pCore->ChatPrintf ( "* %s logged in as an admin. (Admin Level: %u)", szNick, ucLevel );
                }

                pPlayer->SetAdminLevel ( ucLevel );
            }
            else if ( ucResult == 1 )
            {
                if ( pPlayer == pLocalPlayer )
                {
                    g_pCore->GetConsole ()->Printf ( "Failed to login to admin" );
                }
            }
            else if ( ucResult == 2 )
            {
                if ( pPlayer == pLocalPlayer )
                {
                    g_pCore->GetConsole ()->Printf ( "You are already logged into admin. (AdminLevel: %u)", pPlayer->GetAdminLevel () );
                }
            }
        }
    }
}


void CAdmin::Packet_Kick ( NetBitStreamInterface& bitStream )
{
    unsigned char ucID = 0;
    unsigned char ucAdminID = 0;
    unsigned short usReasonLength = 0;
    char* szReason = NULL;
    bitStream.Read ( ucID );
    bitStream.Read ( ucAdminID );
    bitStream.Read ( usReasonLength );
    if ( usReasonLength != 0 )
    {
        szReason = new char [ usReasonLength + 1 ];
        szReason [ usReasonLength ] = 0;
        bitStream.Read ( szReason, usReasonLength );
    }

    CClientPlayer* pPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucID );
    if ( pPlayer )
    {
        if ( !pPlayer->IsLocalPlayer () )
        {
            if ( g_pClientGame->IsGameInitialized () )
            {
                const char* szNick = pPlayer->GetNick ();
                if ( ucAdminID == ADMIN_CONSOLE )
                {
                    if ( szNick )
                    {
                        if ( szReason )
                        {
                            g_pCore->ChatPrintf ( "* %s has been kicked from the game by Console. (%s)", szNick, szReason );
                        }
                        else
                        {
                            g_pCore->ChatPrintf ( "* %s has been kicked from the game by Console", szNick );
                        }
                    }
                    else
                    {
                        if ( szReason )
                        {
                            g_pCore->ChatPrintf ( "* Player ID %u has been kicked from the game by Console. (%s)", ucID, szReason );
                        }
                        else
                        {
                            g_pCore->ChatPrintf ( "* Player ID %u has been kicked from the game by Console", ucID );
                        }
                    }
                }
                else if ( ucAdminID == ADMIN_REMOTE )
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s has been kicked from the game by Remote Admin", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %u has been kicked from the game by Remote Admin", ucID );
                    }
                }
                else
                {
                    CClientPlayer* pAdmin = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucAdminID );
                    if ( pAdmin )
                    {
                        const char* szAdminNick = pAdmin->GetNick ();
                        if ( szAdminNick )
                        {
                            if ( szNick )
                            {
                                g_pCore->ChatPrintf ( "* %s has been kicked from the game by %s", szNick, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* Player ID %u has been kicked from the game by %s", ucID, szAdminNick );
                            }
                        }
                        else
                        {
                            g_pCore->ChatPrintf ( "* Player ID %u has been kicked from the game by Player ID %u", ucID, ucAdminID );
                        }
                    }
                    else
                    {
                        if ( szNick )
                        {
                            g_pCore->ChatPrintf ( "* %s has been kicked from the game", szNick );
                        }
                        else
                        {
                            g_pCore->ChatPrintf ( "* Player ID %u has been kicked from the game", ucID );
                        }
                    }
                }

                if ( g_pClientGame->GetSpectator ()->GetTarget () == pPlayer )
                {
                    g_pClientGame->GetSpectator ()->SpectateNext ( pPlayer );
                }

                CClientPlayerModel* pModel = pPlayer->GetModel ();
                if ( pModel )
                {
                    CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                    if ( pVehicle )
                    {
                        delete pVehicle;
                    }

                    g_pClientGame->GetManager ()->GetRadarMarkerManager ()->DeleteByEntity ( pModel );
                }

                delete pPlayer;
            }
        }
        else
        {
            char szMessage [ 256 ] = { 0 };
            if ( ucAdminID == ADMIN_CONSOLE )
            {
                if ( szReason )
                {
                    sprintf ( szMessage, "You have been kicked from the game by Console. (%s)", szReason );
                    g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                    g_pCore->ChatPrintf ( "* %s", szMessage );
                }
                else
                {
                    strcpy ( szMessage, "You have been kicked from the game by Console" );
                    g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                    g_pCore->ChatPrintf ( "* %s", szMessage );
                }
            }
            else if ( ucAdminID == ADMIN_REMOTE )
            {
                strcpy ( szMessage, "You have been kicked from the game by Remote Admin" );
                g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                g_pCore->ChatPrintf ( "* %s", szMessage );
            }
            else
            {
                CClientPlayer* pAdmin = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucAdminID );
                if ( pAdmin )
                {
                    const char* szAdminNick = pAdmin->GetNick ();
                    if ( szAdminNick )
                    {
                        sprintf ( szMessage, "You have been kicked from the game by %s", szAdminNick );
                        g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                        g_pCore->ChatPrintf ( "* %s", szMessage );
                    }
                    else
                    {
                        sprintf ( szMessage, "You have been kicked from the game by Player ID %u", ucAdminID );
                        g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                        g_pCore->ChatPrintf ( "* %s", szMessage );
                    }
                }
                else
                {
                    strcpy ( szMessage, "You have been kicked from the game" );
                    g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                    g_pCore->ChatPrintf ( "* %s", szMessage );
                }
            }

            g_pCore->GetModManager ()->RequestUnload ();
        }
    }

    if ( szReason )
    {
        delete [] szReason;
    }
}


void CAdmin::Packet_Ban ( NetBitStreamInterface& bitStream )
{
    unsigned char ucID;
    unsigned char ucAdminID;
    bitStream.Read ( ucID );
    bitStream.Read ( ucAdminID );

    if ( g_pClientGame->IsGameInitialized () )
    {
        CClientPlayer* pPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucID );
        if ( pPlayer )
        {
            if ( g_pClientGame->GetManager ()->GetPlayerManager ()->GetLocalPlayer () != pPlayer )
            {
                const char* szNick = pPlayer->GetNick ();
                if ( ucAdminID == ADMIN_CONSOLE )
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s has been banned from the game by Console", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %u has been banned from the game by Console", ucID );
                    }
                }
                else if ( ucAdminID == ADMIN_REMOTE )
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s has been banned from the game by Remote Admin", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %u has been banned from the game by Remote Admin", ucID );
                    }
                }
                else
                {
                    CClientPlayer* pAdmin = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucAdminID );
                    if ( pAdmin )
                    {
                        const char* szAdminNick = pAdmin->GetNick ();
                        if ( szAdminNick )
                        {
                            if ( szNick )
                            {
                                g_pCore->ChatPrintf ( "* %s has been banned from the game by %s", szNick, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* Player ID %u has been banned from the game by %s", ucID, szAdminNick );
                            }
                        }
                        else
                        {
                            g_pCore->ChatPrintf ( "* Player ID %u has been banned from the game by Player ID %u", ucID, ucAdminID );
                        }
                    }
                    else
                    {
                        if ( szNick )
                        {
                            g_pCore->ChatPrintf ( "* %s has been banned from the game", szNick );
                        }
                        else
                        {
                            g_pCore->ChatPrintf ( "* Player ID %u has been banned from the game", ucID );
                        }
                    }
                }

                if ( g_pClientGame->GetSpectator ()->GetTarget () == pPlayer )
                {
                    g_pClientGame->GetSpectator ()->SpectateNext ( pPlayer );
                }

                CClientPlayerModel* pModel = pPlayer->GetModel ();
                if ( pModel )
                {
                    CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                    if ( pVehicle )
                    {
                        delete pVehicle;
                    }

                    g_pClientGame->GetManager ()->GetRadarMarkerManager ()->DeleteByEntity ( pModel );
                }

                delete pPlayer;
            }
            else
            {
                char szMessage [ 256 ] = { 0 };
                if ( ucAdminID == ADMIN_CONSOLE )
                {
                    strcpy ( szMessage, "You have been banned from the game by Console" );
                    g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                    g_pCore->ChatPrintf ( "* %s", szMessage );
                }
                else if ( ucAdminID == ADMIN_REMOTE )
                {
                    strcpy ( szMessage, "You have been banned from the game by Remote Admin" );
                    g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                    g_pCore->ChatPrintf ( "* %s", szMessage );
                }
                else
                {
                    CClientPlayer* pAdmin = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucAdminID );
                    if ( pAdmin )
                    {
                        const char* szAdminNick = pAdmin->GetNick ();
                        if ( szAdminNick )
                        {
                            sprintf ( szMessage, "You have been banned from the game by %s", szAdminNick );
                            g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                            g_pCore->ChatPrintf ( "* %s", szMessage );
                        }
                        else
                        {
                            sprintf ( szMessage, "You have been banned from the game by Player ID %u", ucAdminID );
                            g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                            g_pCore->ChatPrintf ( "* %s", szMessage );
                        }
                    }
                    else
                    {
                        strcpy ( szMessage, "You have been banned from the game" );
                        g_pCore->ShowMessageBox ( szMessage, "Information", MB_BUTTON_OK );
                        g_pCore->ChatPrintf ( "* %s", szMessage );
                    }
                }

                if ( g_pClientGame )
                {
                    g_pCore->GetModManager ()->RequestUnload ();
                }
            }
        }
    }
}


void CAdmin::Packet_Mute ( NetBitStreamInterface& bitStream )
{
    unsigned char ucID = 0xFF;
    unsigned char ucAdminID = 0xFF;
    unsigned char ucState = 0;
    bitStream.Read ( ucID );
    bitStream.Read ( ucAdminID );
    bitStream.Read ( ucState );

    if ( g_pClientGame->IsGameInitialized () )
    {
        CClientPlayer* pPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucID );
        if ( pPlayer )
        {
            const char* szNick = pPlayer->GetNick ();
            bool bMuted = false;
            if ( ucState == 1 )
            {
                bMuted = true;
            }

            if ( ucAdminID == ADMIN_CONSOLE )
            {
                if ( bMuted )
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s muted by Console", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d muted by Console", ucID );
                    }
                }
                else
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s unmuted by Console", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d unmuted by Console", ucID );
                    }
                }
            }
            else if ( ucAdminID == ADMIN_REMOTE )
            {
                if ( bMuted )
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s muted by Remote Admin", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d muted by Remote Admin", ucID );
                    }
                }
                else
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s unmuted by Remote Admin", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d unmuted by Remote Admin", ucID );
                    }
                }
            }
            else
            {
                CClientPlayer* pAdmin = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucAdminID );
                if ( pAdmin )
                {
                    const char* szAdminNick = pAdmin->GetNick ();
                    if ( bMuted )
                    {
                        if ( szNick )
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* %s muted by %s", szNick, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* %s muted by Player ID %d", szNick, ucAdminID );
                            }
                        }
                        else
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d muted by %s", ucID, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d muted by Player ID %d", ucID, ucAdminID );
                            }
                        }
                    }
                    else
                    {
                        if ( szNick )
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* %s unmuted by %s", szNick, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* %s unmuted by Player ID %d", szNick, ucAdminID );
                            }
                        }
                        else
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d unmuted by %s", ucID, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d unmuted by Player ID %d", ucID, ucAdminID );
                            }
                        }
                    }
                }
            }

            pPlayer->SetMuted ( bMuted );
        }
    }
}


void CAdmin::Packet_Freeze ( NetBitStreamInterface& bitStream )
{
    unsigned char ucID = 0xFF;
    unsigned char ucAdminID = 0xFF;
    unsigned char ucState = 0;
    bitStream.Read ( ucID );
    bitStream.Read ( ucAdminID );
    bitStream.Read ( ucState );

    if ( g_pClientGame->IsGameInitialized () )
    {
        CClientPlayer* pPlayer = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucID );
        if ( pPlayer && pPlayer->GetModel () )
        {
            const char* szNick = pPlayer->GetNick ();
            bool bFrozen = false;
            if ( ucState == 1 )
            {
                bFrozen = true;
            }

            if ( ucAdminID == ADMIN_CONSOLE )
            {
                if ( bFrozen )
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s frozen by Console", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d frozen by Console", ucID );
                    }
                }
                else
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s unfrozen by Console", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d unfrozen by Console", ucID );
                    }
                }
            }
            else if ( ucAdminID == ADMIN_REMOTE )
            {
                if ( bFrozen )
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s frozen by Remote Admin", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d frozen by Remote Admin", ucID );
                    }
                }
                else
                {
                    if ( szNick )
                    {
                        g_pCore->ChatPrintf ( "* %s unfrozen by Remote Admin", szNick );
                    }
                    else
                    {
                        g_pCore->ChatPrintf ( "* Player ID %d unfrozen by Remote Admin", ucID );
                    }
                }
            }
            else
            {
                CClientPlayer* pAdmin = g_pClientGame->GetManager ()->GetPlayerManager ()->Get ( ucAdminID );
                if ( pAdmin )
                {
                    const char* szAdminNick = pAdmin->GetNick ();
                    if ( bFrozen )
                    {
                        if ( szNick )
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* %s frozen by %s", szNick, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* %s frozen by Player ID %d", szNick, ucAdminID );
                            }
                        }
                        else
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d frozen by %s", ucID, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d frozen by Player ID %d", ucID, ucAdminID );
                            }
                        }
                    }
                    else
                    {
                        if ( szNick )
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* %s unfrozen by %s", szNick, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* %s unfrozen by Player ID %d", szNick, ucAdminID );
                            }
                        }
                        else
                        {
                            if ( szAdminNick )
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d unfrozen by %s", ucID, szAdminNick );
                            }
                            else
                            {
                                g_pCore->ChatPrintf ( "* Player ID %d unfrozen by Player ID %d", ucID, ucAdminID );
                            }
                        }
                    }
                }
            }

            pPlayer->GetModel ()->SetFrozen ( bFrozen );
        }
    }
}


bool CAdmin::ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    switch ( ucPacketID )
    {
        case PACKET_ID_ADMIN_MESSAGE:
            Packet_Message ( bitStream );
            return true;

        case PACKET_ID_ADMIN_LOGIN:
            Packet_Login ( bitStream );
            return true;

        case PACKET_ID_ADMIN_KICK:
            Packet_Kick ( bitStream );
            return true;

        case PACKET_ID_ADMIN_BAN:
            Packet_Ban ( bitStream );
            return true;

        case PACKET_ID_ADMIN_MUTE:
            Packet_Mute ( bitStream );
            return true;

        case PACKET_ID_ADMIN_FREEZE:
            Packet_Freeze ( bitStream );
            return true;
    }

    return false;
}
