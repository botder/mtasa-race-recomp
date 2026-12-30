/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CClientGame.cpp
*  PURPOSE:     Main game class
*
*****************************************************************************/

#include "StdInc.h"

#define MB_BUTTON_NONE 0

#define NET_VERSION_MAJOR 2
#define NET_VERSION_MINOR 0

#define COLOR_RGBA(r,g,b,a) ( ( ( ( ( ( ( (a) & 0xff ) << 8 ) | ( (b) & 0xff ) ) << 8 ) | ( (g) & 0xff ) ) << 8 ) | ( (r) & 0xff ) )

struct SJoinData
{
    char szNick [ 26 ];
    MD5 md5Password;
    char cUnknown42;
    unsigned char ucGameVersion;
    unsigned short usVersion;
};


bool CClientGame::StartGame ( const char* szNick, const char* szHost, unsigned int uiPort, const char* szPassword )
{
    char szTempNick [ 32 ];
    szTempNick [ 31 ] = 0;
    strncpy ( szTempNick, szNick, 31 );

    unsigned int uiLength = strlen ( szTempNick );
    if ( uiLength > 0 && uiLength <= 16 )
    {
        for ( unsigned int i = 0; i < uiLength; i++ )
        {
            if ( szTempNick [ i ] < '!' || szTempNick [ i ] > '~' )
            {
                g_pCore->ShowMessageBox ( "Invalid nickname! Please go to Settings and change it!", "Error", MB_BUTTON_OK );
                return false;
            }
        }

        // These would look like a server message or a tag
        if ( szTempNick [ 0 ] == '*' || szTempNick [ 0 ] == '<' )
        {
            szTempNick [ 0 ] = '_';
        }
        StripUnprintable ( szTempNick, '_' );

        g_pCore->ShowMessageBox ( "Connecting...", "Information", MB_BUTTON_NONE );
        g_pCore->ChatEcho ( "* Connecting..." );

        strncpy ( m_szNick, szTempNick, 32 );

        SJoinData JoinData;
        memset ( &JoinData, 0, sizeof ( JoinData ) );
        JoinData.ucGameVersion = g_pGame->GetGameVersion ();
        JoinData.usVersion = 0x0100;
        strncpy ( JoinData.szNick, szTempNick, 25 );

        if ( szPassword )
        {
            CMD5Hasher Hasher;
            Hasher.Calculate ( szPassword, strlen ( szPassword ), JoinData.md5Password );
        }

        g_pNet->SetStaticData ( reinterpret_cast < const char* > ( &JoinData ), sizeof ( JoinData ) );
        g_pNet->SetMTUSize ( 450 );

        m_bConnected = false;
        m_ulConnectTime = CClientTime::GetTime ();

        if ( !g_pNet->StartNetwork ( szHost, static_cast < unsigned short > ( uiPort ), NULL ) )
        {
            char szBuffer [ 512 ];
            sprintf ( szBuffer, "Connecting to %s at port %u failed!", szHost, uiPort );
            g_pCore->ShowMessageBox ( szBuffer, "Error", MB_BUTTON_OK );
            return false;
        }

        m_bGameStarted = true;
        if ( m_szHost )
        {
            delete [] m_szHost;
        }
        m_szHost = new char [ strlen ( szHost ) + 1 ];
        strcpy ( m_szHost, szHost );
        m_usPort = static_cast < unsigned short > ( uiPort );
        return true;
    }

    return false;
}


void CClientGame::HideSpawnDisplay ( void )
{
    m_pSpawnDisplay->SetVisible ( false );
    m_ulSpawnTime = 0;
}


void CClientGame::InitializeGame ( void )
{
    g_pGame->Pause ( false );

    CHud* pHud = g_pGame->GetHud ();
    pHud->DisableAmmo ( true );
    pHud->DisableArmour ( true );
    pHud->DisableBreath ( true );
    pHud->DisableHealth ( true );
    pHud->DisableHelpText ( true );
    pHud->DisableMoney ( true );
    pHud->DisableVitalStats ( true );
    pHud->DisableWeaponIcon ( true );

    g_pGame->GetPathFind ()->SwitchRoadsOffInArea ( &CVector ( -100000.0f, -100000.0f, -100000.0f ), &CVector ( 100000.0f, 100000.0f, 100000.0f ), false );
    g_pGame->GetPathFind ()->SwitchPedRoadsOffInArea ( &CVector ( -100000.0f, -100000.0f, -100000.0f ), &CVector ( 100000.0f, 100000.0f, 100000.0f ), false );
    g_pGame->GetPathFind ()->SetPedDensity ( 0.0f );
    g_pGame->GetPathFind ()->SetVehicleDensity ( 0.0f );

    g_pGame->Get3DMarkers ()->CreateMarker ( 87654, 5, &CVector ( 0.0f, 0.0f, 0.0f ), 1.0f, 0.2f );

    g_pGame->GetPlayerInfo ()->GetWanted ()->SetMaximumWantedLevel ( 0 );
    g_pGame->GetPlayerInfo ()->GetWanted ()->SetWantedLevel ( 0 );

    m_pManager->SetModelNames ( g_pCore->GetModelManager () );
    m_pManager->SetModelObjects ( g_pCore->GetModelObjectManager () );

    const char* szModRoot = g_pClientGame->m_szModRoot;
    char szPath [ MAX_PATH ] = { 0 };
    char szFile [ MAX_PATH ] = { 0 };
    _snprintf ( szPath, MAX_PATH, "%s\\models", szModRoot );

    _snprintf ( szFile, MAX_PATH, "%s\\carchange.x", szPath );
    m_pManager->GetModelNames ()->Load ( szFile, "carchange" );

    _snprintf ( szFile, MAX_PATH, "%s\\nitro.x", szPath );
    m_pManager->GetModelNames ()->Load ( szFile, "nitro" );

    _snprintf ( szFile, MAX_PATH, "%s\\repair.x", szPath );
    m_pManager->GetModelNames ()->Load ( szFile, "repair" );

    CClientPlayer* pLocalPlayer = new CClientNetPlayer ( m_pManager, m_ucLocalID, true );
    if ( pLocalPlayer )
    {
        pLocalPlayer->SetNick ( m_szNick );

        CClientPlayerModel* pModel = pLocalPlayer->GetModel ();
        if ( pModel )
        {
            pModel->GetGamePlayer ()->SetCantBeKnockedOffBike ( true );
            pModel->SetHealth ( 100.0f );
            pModel->SetPosition ( CVector ( -2457.0f, -1636.0f, 700.0f ) );
            pModel->SetFrozen ( true );
        }
    }

    m_pSpectator->Start ();
}


void CClientGame::SendJoin ( void )
{
    g_pCore->ShowMessageBox ( "Verifying client...", "Information", MB_BUTTON_NONE );

    NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
    if ( pBitStream )
    {
        g_pNet->SendPacket ( PACKET_ID_PLAYER_ADD, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
        g_pNet->DeallocateNetBitStream ( pBitStream );
    }

    m_ulVerifyTime = CClientTime::GetTime ();
}


void CClientGame::Packet_ServerJoinReply ( NetBitStreamInterface& bitStream )
{
    unsigned char ucReply = 0;
    unsigned short usVersionMajor = 0;
    unsigned char ucVersionMinor = 0;

    bitStream.Read ( usVersionMajor );
    bitStream.Read ( ucVersionMinor );
    bitStream.Read ( ucReply );

    if ( usVersionMajor == NET_VERSION_MAJOR && ucVersionMinor == NET_VERSION_MINOR )
    {
        switch ( ucReply )
        {
            case 0:
            {
                g_pCore->ChatEcho ( "* Connected!" );
                g_pCore->SetConnected ( true );
                g_pCore->RemoveMessageBox ();
                g_pCore->HideMainMenu ();

                if ( g_pGame->GetSystemState () == 7 )
                {
                    g_pGame->StartGame ();
                }

                m_ulConnectTime = 0;
                m_bConnected = true;
                break;
            }

            case 1:
            {
                g_pCore->ShowMessageBox ( "Disconnected: Incorrect password", "Information", MB_BUTTON_OK );
                g_pCore->GetModManager ()->RequestUnload ();
                break;
            }

            case 2:
            {
                g_pCore->ShowMessageBox ( "Disconnected: Join flood. Please wait a minute, then reconnect.", "Information", MB_BUTTON_OK );
                g_pCore->GetModManager ()->RequestUnload ();
                break;
            }

            case 3:
            {
                g_pCore->ShowMessageBox ( "Disconnected: Nick already in use.", "Information", MB_BUTTON_OK );
                g_pCore->GetModManager ()->RequestUnload ();
                break;
            }
        }
    }
    else
    {
        char szBuffer [ 256 ];
        sprintf ( szBuffer, "Disconnected: net protocol version mismatch (client: v%u.%u, server: v%u.%u)", NET_VERSION_MAJOR, NET_VERSION_MINOR, usVersionMajor, ucVersionMinor );
        g_pCore->ShowMessageBox ( szBuffer, "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        g_pNet->StopNetwork ();
    }
}


void CClientGame::Packet_ServerJoinComplete ( NetBitStreamInterface& bitStream )
{
    g_pCore->RemoveMessageBox ();

    if ( !m_bGameInitialized )
    {
        g_pCore->ShowMessageBox ( "Protocol error (1). If the problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    bitStream.Read ( m_ucLocalID );

    unsigned char ucPlayers = 0;
    bitStream.Read ( ucPlayers );

    CClientPlayer* pLocalPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
    if ( !pLocalPlayer )
    {
        g_pCore->ShowMessageBox ( "Protocol error (2). If the problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }
    pLocalPlayer->SetID ( m_ucLocalID );

    if ( ucPlayers == 1 )
    {
        g_pCore->ChatPrintf ( "* You are the only person in the server!" );
    }
    else if ( ucPlayers == 2 )
    {
        g_pCore->ChatPrintf ( "* There is one player playing in this server!" );
    }
    else
    {
        g_pCore->ChatPrintf ( "* There are %u players playing in this server!", ucPlayers - 1 );
    }

    m_ulVerifyTime = 0;
    m_bJoined = true;
}


void CClientGame::Packet_PlayerList ( NetBitStreamInterface& bitStream )
{
    if ( !m_bGameInitialized )
    {
        g_pCore->ShowMessageBox ( "Protocol error (5). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    bool bEchoJoin = false;
    bitStream.Read ( bEchoJoin );

    while ( bitStream.GetReadOffset () < bitStream.GetNumberOfBitsUsed () - 8 )
    {
        unsigned char ucID;
        bitStream.Read ( ucID );

        unsigned char ucNickLength = 0;
        bitStream.Read ( ucNickLength );

        char szNick [ 256 ];
        if ( ucNickLength > 0 )
        {
            bitStream.Read ( szNick, ucNickLength );
        }
        szNick [ ucNickLength ] = 0;
        StripUnprintable ( szNick, '_' );

        bool bHasVehicle = false;
        bitStream.Read ( bHasVehicle );

        bool bDead = false;
        bitStream.Read ( bDead );

        CVector vecPosition;
        unsigned short usModelID = 0;
        unsigned char ucColor1 = 0;
        unsigned char ucColor2 = 0;
        unsigned char ucColor3 = 0;
        unsigned char ucColor4 = 0;
        if ( bHasVehicle )
        {
            bitStream.Read ( vecPosition.fX );
            bitStream.Read ( vecPosition.fY );
            bitStream.Read ( vecPosition.fZ );

            unsigned char ucModelID = 0;
            bitStream.Read ( ucModelID );
            usModelID = ucModelID + 400;

            bitStream.Read ( ucColor1 );
            bitStream.Read ( ucColor2 );
            bitStream.Read ( ucColor3 );
            bitStream.Read ( ucColor4 );

            if ( !CClientVehicleManager::IsValidModel ( usModelID ) )
            {
                g_pCore->ShowMessageBox ( "Protocol error (4). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
                g_pCore->GetModManager ()->RequestUnload ();
                return;
            }
        }

        CClientPlayer* pPlayer = new CClientNetPlayer ( m_pManager, ucID, false );
        if ( pPlayer )
        {
            pPlayer->SetNick ( szNick );
            pPlayer->SetDead ( bDead );

            if ( bHasVehicle && CClientVehicleManager::IsValidModel ( usModelID ) )
            {
                pPlayer->LoadModel ( 0 );

                CClientPlayerModel* pModel = pPlayer->GetModel ();
                if ( pModel )
                {
                    pModel->SetHealth ( 100.0f );

                    CClientRadarMarker* pMarker = m_pRadarMarkerManager->Create ( 0xFFFFFFFF );
                    pMarker->SetColor ( 115, 236, 250, 255 );
                    pMarker->AttachTo ( pModel );

                    CClientVehicle* pVehicle = m_pVehicleManager->Create ( usModelID, 0xFFFFFFFF );
                    if ( pVehicle )
                    {
                        pVehicle->SetStreamable ( false );
                        pVehicle->SetCanShootPetrolTank ( false );
                        pVehicle->SetCanBeTargettedByHeatSeekingMissiles ( false );
                        pVehicle->SetPosition ( vecPosition );
                        pVehicle->SetColor ( ucColor1, ucColor2, ucColor3, ucColor4 );
                        pModel->WarpIntoVehicle ( pVehicle, 0 );
                    }
                }
            }

            if ( bEchoJoin )
            {
                g_pCore->ChatPrintf ( "* %s has joined the game", szNick );
            }
        }
    }
}


void CClientGame::Packet_PlayerQuit ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (13). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID = 0xFF;
    bitStream.Read ( ucID );

    if ( m_bGameInitialized )
    {
        CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
        if ( pPlayer )
        {
            const char* szNick = pPlayer->GetNick ();
            if ( szNick )
            {
                g_pCore->ChatPrintf ( "* %s has quit the game", szNick );
            }
            else
            {
                g_pCore->ChatPrintf ( "* %u has quit the game", ucID );
            }

            if ( m_pSpectator->GetTarget () == pPlayer )
            {
                m_pSpectator->SpectateNext ( pPlayer );
            }

            CClientPlayerModel* pModel = pPlayer->GetModel ();
            if ( pModel )
            {
                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                if ( pVehicle )
                {
                    delete pVehicle;
                }

                m_pRadarMarkerManager->DeleteByEntity ( pModel );
            }

            m_pRanking->Remove ( pPlayer );
            delete pPlayer;
        }
    }
}


void CClientGame::Packet_PlayerSay ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (12). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID = 0;
    bitStream.Read ( ucID );

    unsigned short usLength = 0;
    bitStream.Read ( usLength );

    CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
    if ( pPlayer && !m_pIgnoreList->Exists ( pPlayer ) )
    {
        if ( usLength > 0 && usLength < 128 )
        {
            char* szMessage = new char [ usLength + 1 ];
            memset ( szMessage, 0, usLength + 1 );
            bitStream.Read ( szMessage, usLength );
            StripUnprintable ( szMessage, ' ' );

            const char* szNick = pPlayer->GetNick ();
            if ( strnicmp ( szMessage, "/me ", 4 ) == 0 )
            {
                g_pCore->ChatPrintfColor ( "* %s %s", 255, 0, 255, szNick, szMessage + 4 );
            }
            else
            {
                g_pCore->ChatPrintf ( "%s: %s", szNick, szMessage );
            }

            delete [] szMessage;
        }
    }
}


void CClientGame::Packet_PrivateMessage ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (23). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID = 0;
    bitStream.Read ( ucID );

    unsigned char ucLength = 0;
    bitStream.Read ( ucLength );

    char szMessage [ 256 ];
    szMessage [ ucLength ] = 0;
    if ( ucLength > 0 )
    {
        bitStream.Read ( szMessage, ucLength );
    }
    StripUnprintable ( szMessage, ' ' );

    CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
    if ( pPlayer && !m_pIgnoreList->Exists ( pPlayer ) )
    {
        const char* szNick = pPlayer->GetNick ();
        if ( szNick )
        {
            g_pCore->ChatPrintf ( "* PM from %s: %s", szNick, szMessage );
        }
    }
}


void CClientGame::Packet_PlayerSpawn ( NetBitStreamInterface& bitStream )
{
    if ( !m_bGameInitialized )
    {
        g_pCore->ShowMessageBox ( "Protocol error (6). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID = 0;
    bitStream.Read ( ucID );

    CVector vecPosition;
    bitStream.Read ( vecPosition.fX );
    bitStream.Read ( vecPosition.fY );
    bitStream.Read ( vecPosition.fZ );

    unsigned short usRotation = 0;
    bitStream.Read ( usRotation );

    unsigned char ucModelID = 0;
    bitStream.Read ( ucModelID );
    unsigned short usModelID = ucModelID + 400;

    unsigned char ucColor1 = 0;
    bitStream.Read ( ucColor1 );
    unsigned char ucColor2 = 0;
    bitStream.Read ( ucColor2 );
    unsigned char ucColor3 = 0;
    bitStream.Read ( ucColor3 );
    unsigned char ucColor4 = 0;
    bitStream.Read ( ucColor4 );

    if ( CClientVehicleManager::IsValidModel ( usModelID ) )
    {
        CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
        if ( pPlayer )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            pPlayer->SetDead ( false );
            if ( !pModel )
            {
                pModel = pPlayer->LoadModel ( 0 );
            }

            if ( pModel )
            {
                if ( pPlayer->IsLocalPlayer () )
                {
                    m_pRace->SetFinished ( false );
                    g_pGame->GetPad ()->Disable ( false );
                    m_pPickups->ResetCurrent ();
                    m_pObjectManager->LoadInRange ( vecPosition, 200.0f );
                    g_pGame->GetHud ()->Disable ( false );
                    m_pRace->SetDead ( false );
                    m_pRace->ResetSpectateTime ();
                    m_pSpectator->Stop ();
                    HideSpawnDisplay ();
                }
                else
                {
                    CClientRadarMarker* pMarker = m_pRadarMarkerManager->Get ( pModel );
                    if ( !pMarker )
                    {
                        pMarker = m_pRadarMarkerManager->Create ( 0xFFFFFFFF );
                        pMarker->AttachTo ( pModel );
                    }
                    pMarker->SetColor ( 115, 236, 250, 255 );

                    pModel->SetHealth ( 100.0f );
                }

                CClientVehicle* pOldVehicle = pModel->GetOccupiedVehicle ();
                if ( pOldVehicle )
                {
                    delete pOldVehicle;
                }
                pModel->SetHealth ( 100.0f, true );

                CClientVehicle* pVehicle = m_pVehicleManager->Create ( usModelID, 0xFFFFFFFF );
                if ( pVehicle )
                {
                    pVehicle->SetStreamable ( false );
                    pVehicle->SetCanShootPetrolTank ( false );
                    pVehicle->SetCanBeTargettedByHeatSeekingMissiles ( false );
                    pVehicle->SetPosition ( vecPosition );
                    pVehicle->SetRotationDegrees ( CVector ( 0.0f, 0.0f, usRotation ) );
                    pVehicle->SetColor ( ucColor1, ucColor2, ucColor3, ucColor4 );
                    pVehicle->GetPosition ( vecPosition );

                    bool bWaiting = m_pRace->IsWaiting ();
                    pVehicle->SetCollisionEnabled ( !bWaiting );
                    pModel->SetFrozen ( bWaiting );
                    pModel->WarpIntoVehicle ( pVehicle, 0 );

                    if ( pPlayer->IsLocalPlayer () )
                    {
                        CClientCamera* pCamera = m_pManager->GetCamera ();
                        pCamera->SetFocus ( pVehicle, 3, false );
                        pCamera->SetFocusToLocalPlayer ();
                    }
                }
                else
                {
                    g_pCore->ShowMessageBox ( "Protocol error (90). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
                    g_pCore->GetModManager ()->RequestUnload ();
                }
            }
            else
            {
                g_pCore->ShowMessageBox ( "Protocol error (91). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
                g_pCore->GetModManager ()->RequestUnload ();
            }
        }
        else
        {
            g_pCore->ShowMessageBox ( "Protocol error (92). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
            g_pCore->GetModManager ()->RequestUnload ();
        }
    }
    else
    {
        g_pCore->ShowMessageBox ( "Protocol error (3). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
    }
}


void CClientGame::Packet_PlayerRespawn ( NetBitStreamInterface& bitStream )
{
    if ( !m_bGameInitialized )
    {
        g_pCore->ShowMessageBox ( "Protocol error (93). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucCheckpoint;
    unsigned char ucID = 0;
    bitStream.Read ( ucID );

    CMatrix Matrix;
    bitStream.Read ( Matrix.vPos.fX );
    bitStream.Read ( Matrix.vPos.fY );
    bitStream.Read ( Matrix.vPos.fZ );
    bitStream.Read ( Matrix.vDirection.fX );
    bitStream.Read ( Matrix.vDirection.fY );
    bitStream.Read ( Matrix.vDirection.fZ );
    bitStream.Read ( Matrix.vWas.fX );
    bitStream.Read ( Matrix.vWas.fY );
    bitStream.Read ( Matrix.vWas.fZ );
    bitStream.Read ( Matrix.vRoll.fX );
    bitStream.Read ( Matrix.vRoll.fY );
    bitStream.Read ( Matrix.vRoll.fZ );

    unsigned char ucModelID = 0;
    bitStream.Read ( ucModelID );
    unsigned short usModelID = ucModelID + 400;

    unsigned char ucColor1 = 0;
    bitStream.Read ( ucColor1 );
    unsigned char ucColor2 = 0;
    bitStream.Read ( ucColor2 );
    unsigned char ucColor3 = 0;
    bitStream.Read ( ucColor3 );
    unsigned char ucColor4 = 0;
    bitStream.Read ( ucColor4 );

    if ( CClientVehicleManager::IsValidModel ( usModelID ) )
    {
        bool bLandingGearDown = true;
        if ( CClientVehicleManager::HasLandingGear ( usModelID ) )
        {
            bitStream.Read ( bLandingGearDown );
        }

        unsigned short usAdjustableProperty = 0;
        if ( CClientVehicleManager::HasAdjustableProperty ( usModelID ) )
        {
            bitStream.Read ( usAdjustableProperty );
        }

        CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
        if ( pPlayer )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            pPlayer->SetDead ( false );
            if ( !pModel )
            {
                pModel = pPlayer->LoadModel ( 0 );
            }

            if ( pModel )
            {
                if ( pPlayer->IsLocalPlayer () )
                {
                    m_pPickups->ResetCurrent ();
                    m_pObjectManager->LoadInRange ( Matrix.vPos, 50.0f );
                    m_pRace->SetFinished ( false );
                    g_pGame->GetHud ()->Disable ( false );
                    g_pGame->GetPad ()->Disable ( false );
                    m_pRace->SetDead ( false );
                    m_pRace->ResetSpectateTime ();
                    m_pSpectator->Stop ();

                    m_pSpawnDisplay->SetVisible ( true );
                    m_pSpawnDisplay->SetCaption ( "Get ready to respawn" );
                    m_ulSpawnTime = 0;

                    unsigned char ucCheckpoint;
                    if ( bitStream.Read ( ucCheckpoint ) )
                    {
                        m_pRace->SetCheckpoint ( ucCheckpoint );
                    }
                }
                else
                {
                    CClientRadarMarker* pMarker = m_pRadarMarkerManager->Get ( pModel );
                    if ( !pMarker )
                    {
                        pMarker = m_pRadarMarkerManager->Create ( 0xFFFFFFFF );
                        pMarker->AttachTo ( pModel );
                    }
                    pMarker->SetColor ( 115, 236, 250, 255 );

                    pModel->SetHealth ( 100.0f );
                }

                CClientVehicle* pOldVehicle = pModel->GetOccupiedVehicle ();
                if ( pOldVehicle )
                {
                    delete pOldVehicle;
                }
                pModel->SetHealth ( 100.0f, true );

                CClientVehicle* pVehicle = m_pVehicleManager->Create ( usModelID, 0xFFFFFFFF );
                if ( pVehicle )
                {
                    pVehicle->SetStreamable ( false );
                    pVehicle->SetCanShootPetrolTank ( false );
                    pVehicle->SetCanBeTargettedByHeatSeekingMissiles ( false );
                    pVehicle->SetMatrix ( Matrix );
                    pVehicle->SetColor ( ucColor1, ucColor2, ucColor3, ucColor4 );
                    pVehicle->SetLandingGearDown ( bLandingGearDown );
                    pVehicle->SetAdjustablePropertyValue ( usAdjustableProperty );
                    pVehicle->SetHelicopterRotorSpeed ( 0.22f );
                    pModel->WarpIntoVehicle ( pVehicle, 0 );
                    pModel->SetFrozen ( true );
                    pVehicle->SetCollisionEnabled ( false );

                    if ( pPlayer->IsLocalPlayer () )
                    {
                        CClientCamera* pCamera = m_pManager->GetCamera ();
                        pCamera->SetFocus ( pVehicle, 3, false );
                        pCamera->SetFocusToLocalPlayer ();
                    }
                }
                else
                {
                    g_pCore->ShowMessageBox ( "Protocol error (94). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
                    g_pCore->GetModManager ()->RequestUnload ();
                }
            }
            else
            {
                g_pCore->ShowMessageBox ( "Protocol error (95). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
                g_pCore->GetModManager ()->RequestUnload ();
            }
        }
        else
        {
            g_pCore->ShowMessageBox ( "Protocol error (96). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
            g_pCore->GetModManager ()->RequestUnload ();
        }
    }
    else
    {
        g_pCore->ShowMessageBox ( "Protocol error (97). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
    }
}


void CClientGame::Packet_PlayerUnfreeze ( NetBitStreamInterface& bitStream )
{
    unsigned char ucID = 0;
    bitStream.Read ( ucID );

    CVector vecMoveSpeed;
    bitStream.Read ( vecMoveSpeed.fX );
    bitStream.Read ( vecMoveSpeed.fY );
    bitStream.Read ( vecMoveSpeed.fZ );

    CVector vecTurnSpeed;
    bitStream.Read ( vecTurnSpeed.fX );
    bitStream.Read ( vecTurnSpeed.fY );
    bitStream.Read ( vecTurnSpeed.fZ );

    CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
    if ( pPlayer )
    {
        if ( pPlayer->IsLocalPlayer () && !m_pRace->IsDead () )
        {
            m_pSpawnDisplay->SetVisible ( false );
        }

        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                pVehicle->SetCollisionEnabled ( true );
                pModel->SetFrozen ( false );
                pVehicle->SetMoveSpeed ( vecMoveSpeed );
                pVehicle->SetTurnSpeed ( vecTurnSpeed );
            }
        }
    }
    else
    {
        g_pCore->ShowMessageBox ( "Protocol error (197). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
    }
}


void CClientGame::Packet_PlayerDied ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (24). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID = 0;
    bitStream.Read ( ucID );

    unsigned char ucReason = 0;
    bitStream.Read ( ucReason );

    CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
    if ( pPlayer )
    {
        pPlayer->SetDead ( true );
        if ( pPlayer->IsLocalPlayer () )
        {
            m_pRace->SetDead ( true );
        }

        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            m_pManager->GetRadarMarkerManager ()->DeleteByEntity ( pModel );
        }

        const char* szNick = pPlayer->GetNick ();
        char szUnknown [] = "?";
        if ( !szNick )
        {
            szNick = szUnknown;
        }

        char szBuffer [ 256 ];
        switch ( ucReason )
        {
            case 0:
                sprintf ( szBuffer, "* %s died!", szNick );
                break;
            case 1:
                sprintf ( szBuffer, "* %s drowned!", szNick );
                break;
            case 2:
                sprintf ( szBuffer, "* %s thought he was a good driver. He was wrong. (died)", szNick );
                break;
            case 3:
                sprintf ( szBuffer, "* %s died in a horribly painful manner. (died)", szNick );
                break;
            case 4:
                sprintf ( szBuffer, "* %s has found the stairway to heaven. (died)", szNick );
                break;
            default:
                sprintf ( szBuffer, "* %s died!", szNick );
                break;
        }

        g_pCore->ChatPrintf ( "%s", szBuffer );
    }
}


void CClientGame::Packet_PlayerChangeNick ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (9). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID = 0;
    unsigned char ucLength = 0;
    char szNick [ 256 ] = { 0 };
    bitStream.Read ( ucID );
    bitStream.Read ( ucLength );
    if ( ucLength > 0 )
    {
        bitStream.Read ( szNick, ucLength );
    }
    StripUnprintable ( szNick, '_' );

    CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
    if ( pPlayer )
    {
        if ( pPlayer->IsLocalPlayer () )
        {
            strncpy ( m_szNick, szNick, 32 );
        }

        const char* szOldNick = pPlayer->GetNick ();
        if ( szOldNick )
        {
            g_pCore->ChatPrintf ( "* %s is now known as %s", szOldNick, szNick );
        }

        pPlayer->SetNick ( szNick );
    }
}


void CClientGame::Packet_PlayerSpawnTime ( NetBitStreamInterface& bitStream )
{
    unsigned char ucSeconds = 0;
    if ( bitStream.Read ( ucSeconds ) )
    {
        m_ulSpawnTime = CClientTime::GetTime () + ucSeconds * 1000;
        m_pSpawnDisplay->SetVisible ( true );
    }
}


void CClientGame::Packet_PlayerPings ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (22). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    while ( bitStream.GetReadOffset () < bitStream.GetNumberOfBitsUsed () )
    {
        unsigned char ucID = 0;
        bitStream.Read ( ucID );

        unsigned char ucPing = 0;
        bitStream.Read ( ucPing );

        CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
        if ( pPlayer )
        {
            unsigned short usPing = ucPing * 4;
            if ( usPing > 999 )
            {
                usPing = 999;
            }
            static_cast < CClientNetPlayer* > ( pPlayer )->SetPing ( usPing );
        }
    }
}


void CClientGame::Packet_VoteStart ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (7). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    char szTitle [ 256 ];
    memset ( szTitle, 0, 256 );

    unsigned char ucID = 0;
    bitStream.Read ( ucID );

    unsigned char ucSeconds = 0;
    bitStream.Read ( ucSeconds );

    bool bAllowed = false;
    bitStream.Read ( bAllowed );

    unsigned char ucLength = 0;
    bitStream.Read ( ucLength );
    if ( ucLength > 0 )
    {
        bitStream.Read ( szTitle, ucLength );
    }
    StripUnprintable ( szTitle, ' ' );

    m_pVote->Clear ();

    char szOption [ 256 ];
    while ( bitStream.GetNumberOfUnreadBits () > 10 )
    {
        ucLength = 0;
        bitStream.Read ( ucLength );
        bitStream.Read ( szOption, ucLength );
        szOption [ ucLength ] = 0;
        StripUnprintable ( szOption, ' ' );
        m_pVote->AddOption ( szOption );
    }

    m_pVote->SetAllowedToVote ( bAllowed );
    m_pVote->Start ( szTitle, ucSeconds * 1000 );

    CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
    if ( pPlayer )
    {
        g_pCore->ChatPrintf ( "* %s initiated a vote [%s]", pPlayer->GetNick (), szTitle );
    }
    else
    {
        g_pCore->ChatPrintf ( "* Server initiated a vote [%s]", szTitle );
    }
}


void CClientGame::Packet_VoteStop ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (8). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    m_pVote->Stop ();
}


void CClientGame::Packet_VoteResult ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (8). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucPassed = 0;
    bitStream.Read ( ucPassed );

    unsigned char ucVotes = 0;
    unsigned char ucNeeded = 0;
    bitStream.Read ( ucVotes );
    bitStream.Read ( ucNeeded );

    if ( ucPassed )
    {
        g_pCore->ChatPrintf ( "* Vote passed [%u/%u]", ucVotes, ucNeeded );
        m_pVote->Stop ();
    }
    else
    {
        g_pCore->ChatPrintf ( "* Vote cancelled [%u/%u]", ucVotes, ucNeeded );
        m_pVote->Stop ();
    }
}


void CClientGame::Packet_ModuleData ( NetBitStreamInterface& bitStream )
{
    unsigned char ucType = 0;
    unsigned short usLength = 0;

    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (25). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    if ( m_pModule )
    {
        bitStream.Read ( ucType );
        bitStream.Read ( usLength );
        if ( usLength > 0 )
        {
            if ( usLength < m_pModule->GetMaximumLength () )
            {
                char* pData = new char [ usLength ];
                if ( pData )
                {
                    bitStream.Read ( pData, usLength );
                    m_pModule->Process ( pData, usLength );
                }
                delete [] pData;
            }
        }
    }
}


void CClientGame::Packet_ServerText ( NetBitStreamInterface& bitStream )
{
    if ( !m_bJoined )
    {
        g_pCore->ShowMessageBox ( "Protocol error (10). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucType = 0;
    bitStream.Read ( ucType );

    unsigned char ucLength = 0;
    bitStream.Read ( ucLength );

    char szMessage [ 256 ] = { 0 };
    char szTemp [ 256 ] = { 0 };
    if ( ucLength > 0 )
    {
        bitStream.Read ( szMessage, ucLength );
    }
    szMessage [ ucLength ] = 0;
    StripUnprintable ( szMessage, ' ' );

    strcpy ( szTemp, szMessage );
    char* szCommand = strtok ( szTemp, " " );
    char* szArguments = strtok ( NULL, "\r" );

    switch ( ucType )
    {
        case 0:
        {
            g_pCore->ChatPrintf ( "%s", szMessage );
            break;
        }

        case 1:
        {
            if ( stricmp ( szCommand, "/me" ) == 0 )
            {
                g_pCore->ChatPrintfColor ( "* Server %s", 255, 0, 255, szArguments );
            }
            else
            {
                g_pCore->ChatPrintf ( "<Server> %s", szMessage );
            }
            break;
        }

        case 2:
        {
            if ( stricmp ( szCommand, "/me" ) == 0 )
            {
                g_pCore->ChatPrintfColor ( "* Console %s", 255, 0, 255, szArguments );
            }
            else
            {
                g_pCore->ChatPrintf ( "<Console> %s", szMessage );
            }
            break;
        }

        case 3:
        {
            if ( stricmp ( szCommand, "/me" ) == 0 )
            {
                g_pCore->ChatPrintfColor ( "* Admin %s", 255, 0, 255, szArguments );
            }
            else
            {
                g_pCore->ChatPrintf ( "<Admin> %s", szMessage );
            }
            break;
        }
    }
}


void CClientGame::Packet_ServerDisconnected ( NetBitStreamInterface& bitStream )
{
    unsigned char ucReason = 0;
    bitStream.Read ( ucReason );

    char szBuffer [ 256 ] = { 0 };
    sprintf ( szBuffer, "Disconnected: The server has shutdown" );
    if ( g_pCore )
    {
        g_pCore->ShowMessageBox ( szBuffer, "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
    }
}


bool CClientGame::Static_ProcessMessage ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    return g_pClientGame->ProcessMessage ( hWnd, uMsg, wParam, lParam );
}


bool CClientGame::ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    if ( m_bGameInitialized )
    {
        if ( m_pNetAPI->ProcessPacket ( ucPacketID, bitStream ) )
        {
            return true;
        }
    }

    switch ( ucPacketID )
    {
        case PACKET_ID_SERVER_JOIN_COMPLETE:
            Packet_ServerJoinReply ( bitStream );
            return true;

        case PACKET_ID_SERVER_JOINEDGAME:
            Packet_ServerJoinComplete ( bitStream );
            return true;

        case PACKET_ID_PLAYER_LIST:
            Packet_PlayerList ( bitStream );
            return true;

        case PACKET_ID_PLAYER_QUIT:
            Packet_PlayerQuit ( bitStream );
            return true;

        case PACKET_ID_PLAYER_SAY:
            Packet_PlayerSay ( bitStream );
            return true;

        case PACKET_ID_PRIVATE_MESSAGE:
            Packet_PrivateMessage ( bitStream );
            return true;

        case PACKET_ID_PLAYER_DIED:
            Packet_PlayerDied ( bitStream );
            return true;

        case PACKET_ID_PLAYER_CHANGE_NICK:
            Packet_PlayerChangeNick ( bitStream );
            return true;

        case PACKET_ID_PLAYER_SPAWN_TIME:
            Packet_PlayerSpawnTime ( bitStream );
            return true;

        case PACKET_ID_VOTE_START:
            Packet_VoteStart ( bitStream );
            return true;

        case PACKET_ID_VOTE_STOP:
            Packet_VoteStop ( bitStream );
            return true;

        case PACKET_ID_VOTE_RESULT:
            Packet_VoteResult ( bitStream );
            return true;

        case PACKET_ID_PLAYER_SPAWN:
            Packet_PlayerSpawn ( bitStream );
            return true;

        case PACKET_ID_PLAYER_RESPAWN:
            Packet_PlayerRespawn ( bitStream );
            return true;

        case PACKET_ID_PLAYER_UNFREEZE:
            Packet_PlayerUnfreeze ( bitStream );
            return true;

        case PACKET_ID_UNKNOWN_57:
            m_pPacketHandler57->ProcessPacket ( bitStream );
            return true;

        case PACKET_ID_ADMIN_MESSAGE:
        case PACKET_ID_ADMIN_LOGIN:
        case PACKET_ID_ADMIN_KICK:
        case PACKET_ID_ADMIN_BAN:
        case PACKET_ID_ADMIN_MUTE:
        case PACKET_ID_ADMIN_FREEZE:
            m_pAdmin->ProcessPacket ( ucPacketID, bitStream );
            return true;

        case PACKET_ID_MODULE_DATA:
            Packet_ModuleData ( bitStream );
            return true;

        case PACKET_ID_SERVER_TEXT:
            Packet_ServerText ( bitStream );
            return true;

        case PACKET_ID_PLAYER_PINGS:
            Packet_PlayerPings ( bitStream );
            return true;

        case PACKET_ID_SERVER_DISCONNECTED:
            Packet_ServerDisconnected ( bitStream );
            return true;

        case PACKET_ID_UNKNOWN_65:
            m_pPacketHandler65->ProcessPacket ( ucPacketID, bitStream );
            return true;
    }

    if ( m_pRace->ProcessPacket ( ucPacketID, bitStream ) )
    {
        return true;
    }
    if ( m_pPickups->ProcessPacket ( ucPacketID, bitStream ) )
    {
        return true;
    }
    if ( m_pRaceList->ProcessPacket ( ucPacketID, bitStream ) )
    {
        return true;
    }

    return false;
}


bool CClientGame::Static_ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream )
{
    if ( g_pClientGame )
    {
        return g_pClientGame->ProcessPacket ( ucPacketID, bitStream );
    }

    return false;
}


void CClientGame::DrawNametags ( void )
{
    static float fResWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    static float fResHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );
    static int iUnknown = static_cast < int > ( fResWidth / ( fResWidth * ( 1.0f / 110.0f ) + 28.0f ) * 2.0f );

    if ( m_pPlayerManager->Count () > 1 )
    {
        long lCurrentTime = timeGetTime ();

        CMatrix matCamera;
        g_pGame->GetCamera ()->GetMatrix ( &matCamera );

        list < CClientPlayer* > ::const_iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CClientPlayer* pPlayer = *iter;
            if ( !pPlayer->IsLocalPlayer () && !pPlayer->IsDead () )
            {
                CClientPlayerModel* pModel = pPlayer->GetModel ();
                if ( pModel && pModel->GetGamePlayer ()->IsVisible () )
                {
                    CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                    if ( pVehicle )
                    {
                        CVector vecPosition;
                        pVehicle->GetPosition ( vecPosition );
                        if ( IsPointNearPoint3D ( matCamera.vPos, vecPosition, 60.0f ) )
                        {
                            const char* szNick = pPlayer->GetNick ();
                            if ( szNick )
                            {
                                CVector vecScreen;
                                float fWidth, fHeight;
                                g_pGame->GetHud ()->CalcScreenCoors ( &vecPosition, &vecScreen, &fWidth, &fHeight, true, true );
                                if ( vecScreen.fX >= 0.0f && vecScreen.fX <= fResWidth && vecScreen.fY >= 10.0f && vecScreen.fY <= fResHeight && fWidth >= 0.0f && fHeight >= 0.0f )
                                {
                                    // Is something in the way?
                                    pVehicle->SetIgnored ( true );
                                    bool bClear = g_pGame->GetWorld ()->IsLineOfSightClear ( &matCamera.vPos, &vecPosition, true, true, true, true, true, false, false );
                                    pVehicle->SetIgnored ( false );

                                    long lLastSeenTime;
                                    if ( bClear )
                                    {
                                        pModel->SetLastSeenTime ( timeGetTime () );
                                        lLastSeenTime = lCurrentTime;
                                    }
                                    else
                                    {
                                        lLastSeenTime = pModel->GetLastSeenTime ();
                                    }

                                    if ( lLastSeenTime <= lCurrentTime && lLastSeenTime > lCurrentTime - 1000 )
                                    {
                                        float fFade = 1.0f - ( lCurrentTime - lLastSeenTime ) * 0.001f;

                                        float fHealth = pVehicle->GetHealth () - 250.0f;
                                        if ( fHealth > 0.0f )
                                        {
                                            if ( fHealth > 750.0f )
                                                fHealth = 750.0f;
                                            fHealth *= 0.68f;

                                            int iRed = 0;
                                            int iGreen = 0;
                                            if ( fHealth > 255.0f )
                                            {
                                                iRed = static_cast < int > ( 512.0f - fHealth );
                                                iGreen = 255;
                                            }
                                            else if ( fHealth <= 255.0f )
                                            {
                                                iRed = 255;
                                                iGreen = static_cast < int > ( fHealth );
                                            }
                                            int iDarkRed = static_cast < int > ( iRed * 0.33f );
                                            int iDarkGreen = static_cast < int > ( iGreen * 0.33f );

                                            char cAlpha;
                                            if ( vecScreen.fZ <= 60.0f )
                                                cAlpha = static_cast < char > ( ( 60.0f - vecScreen.fZ ) * 3.0f );
                                            else
                                                cAlpha = 0;
                                            cAlpha = static_cast < char > ( cAlpha * fFade );

                                            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( vecScreen.fX ) - 250, static_cast < int > ( vecScreen.fY ), static_cast < int > ( vecScreen.fX ) + 250, static_cast < int > ( vecScreen.fY ) + 100, COLOR_RGBA ( 255, 255, 255, cAlpha ), szNick, 1.5f, 1 );

                                            float fBarHeight = fResHeight * 0.01f;
                                            float fBarWidth = fResWidth * 0.125f;
                                            float fOffset = fResHeight * 0.05f;
                                            float fBorder = fResWidth * 0.005f;
                                            float fRemaining = fBarWidth * fHealth * ( 1.0f / 512.0f );
                                            float fRemoved = fBarWidth - fRemaining;

                                            // Background, remaining health, lost health
                                            CHud* pHud = g_pGame->GetHud ();
                                            pHud->Draw2DPolygon ( vecScreen.fX - fBarWidth * 0.5f - fBorder, fOffset + vecScreen.fY - fBorder, fBarWidth * 0.5f + fBorder + vecScreen.fX, fOffset + vecScreen.fY - fBorder, vecScreen.fX - fBarWidth * 0.5f - fBorder, fBorder + fOffset + fBarHeight + vecScreen.fY, fBarWidth * 0.5f + fBorder + vecScreen.fX, fBorder + fOffset + fBarHeight + vecScreen.fY, COLOR_RGBA ( 0, 0, 0, cAlpha ) );

                                            pHud = g_pGame->GetHud ();
                                            pHud->Draw2DPolygon ( vecScreen.fX - fBarWidth * 0.5f, fOffset + vecScreen.fY, fBarWidth * 0.5f + vecScreen.fX - fRemoved, fOffset + vecScreen.fY, vecScreen.fX - fBarWidth * 0.5f, fOffset + fBarHeight + vecScreen.fY, fBarWidth * 0.5f + vecScreen.fX - fRemoved, fOffset + fBarHeight + vecScreen.fY, COLOR_RGBA ( iRed, iGreen, 0, cAlpha ) );

                                            pHud = g_pGame->GetHud ();
                                            pHud->Draw2DPolygon ( vecScreen.fX - fBarWidth * 0.5f + ( fBarWidth - fRemoved ), fOffset + vecScreen.fY, fBarWidth * 0.5f + vecScreen.fX, fOffset + vecScreen.fY, vecScreen.fX - fBarWidth * 0.5f + ( fBarWidth - fRemoved ), fOffset + fBarHeight + vecScreen.fY, fBarWidth * 0.5f + vecScreen.fX, fOffset + fBarHeight + vecScreen.fY, COLOR_RGBA ( iDarkRed, iDarkGreen, 0, cAlpha ) );
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}


void CClientGame::DoPulse ( void )
{
    g_pNet->DoPulse ();
    m_pManager->DoPulse ();
    m_pNetAPI->DoPulse ();
    m_pMapInfo->DoPulse ();

    if ( m_bGameInitialized )
    {
        if ( m_ulSpawnTime != 0 )
        {
            unsigned long ulCurrentTime = CClientTime::GetTime ();
            if ( m_ulSpawnTime >= ulCurrentTime )
            {
                unsigned long ulSeconds = ( m_ulSpawnTime - ulCurrentTime ) / 1000 + 1;
                char szBuffer [ 128 ];
                if ( ulSeconds == 1 )
                {
                    _snprintf ( szBuffer, 128, "You will spawn in %u second", ulSeconds );
                }
                else
                {
                    _snprintf ( szBuffer, 128, "You will spawn in %u seconds", ulSeconds );
                }
                m_pSpawnDisplay->SetCaption ( szBuffer );
            }
            else
            {
                m_ulSpawnTime = 0;
            }
        }

        CUnknown6C* pUnknown = g_pGame->GetUnknown6C ();
        if ( !pUnknown->IsEnabled () )
        {
            pUnknown->SetEnabled ( true );
        }

        DrawNametags ();
        m_pScoreboard->DoPulse ();
        m_pRace->DoPulse ();
        m_pPickupManager->Draw ();
        m_pPickups->DoPulse ();
        m_pSpectator->DoPulse ();

        // The first frames after the join are not shown
        static int iFrames = 0;
        if ( iFrames < 100 && m_bJoined )
        {
            iFrames++;
            if ( iFrames == 10 )
            {
                g_pGame->GetCamera ()->Fade ( 1.0f, 1 );
            }
        }

        if ( m_bDebugPools )
        {
            float fResWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
            float fResHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

            CPools* pPools = g_pGame->GetPools ();
            int iEntryInfoNodes = pPools->GetEntryInfoNodePool ()->GetNumberOfUsedSpaces ();
            int iSingleLinks = pPools->GetPtrNodeSingleLinkPool ()->GetNumberOfUsedSpaces ();
            int iDoubleLinks = pPools->GetPtrNodeDoubleLinkPool ()->GetNumberOfUsedSpaces ();

            char szBuffer [ 255 ] = { 0 };
            unsigned long ulColor;
            if ( iEntryInfoNodes >= 2300 || iSingleLinks >= 70000 || iDoubleLinks >= 3200 )
            {
                ulColor = 0xFFFF0000;
            }
            else if ( iEntryInfoNodes > 2300 * 0.9 || iSingleLinks > 70000 * 0.9 || iDoubleLinks > 70000 * 0.9 )
            {
                ulColor = 0xFFFF8040;
            }
            else
            {
                ulColor = 0xFFFFFFFF;
            }

            sprintf ( szBuffer, "Entry Info Nodes: %d/%d\nPointer node single links: %d/%d\nPointer node double links: %d/%d", iEntryInfoNodes, 2300, iSingleLinks, 70000, iDoubleLinks, 3200 );
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fResWidth * 0.8 ), static_cast < int > ( fResHeight * 0.2 ), static_cast < int > ( fResWidth * 0.98 ), static_cast < int > ( fResHeight * 0.7 ), ulColor, szBuffer, 1.0f, 2 );
        }
    }
    else
    {
        if ( g_pGame->GetSystemState () == 9 )
        {
            InitializeGame ();
            m_bGameInitialized = true;
        }
    }

    if ( m_bConnected )
    {
        if ( !m_bUnknown60 && !g_pNet->IsConnected () )
        {
            g_pCore->ShowMessageBox ( "Connection with server lost!", "Information", MB_BUTTON_OK );
            g_pCore->GetModManager ()->RequestUnload ();
        }

        if ( !m_bJoinSent && g_pGame->GetSystemState () == 9 )
        {
            SendJoin ();
            m_bJoinSent = true;
        }
    }
    else
    {
        if ( m_ulConnectTime != 0 && CClientTime::GetTime () > m_ulConnectTime + 4000 )
        {
            g_pCore->ShowMessageBox ( "Connection timed out!", "Information", MB_BUTTON_OK );
            g_pCore->GetModManager ()->RequestUnload ();
        }
        else if ( !g_pNet->IsConnected () )
        {
            unsigned char ucError = g_pNet->GetConnectionError ();
            if ( ucError != 0 )
            {
                char szBuffer [ 256 ] = { 0 };
                switch ( ucError )
                {
                    case 11:
                        sprintf ( szBuffer, "Disconnected: unknown protocol error" );
                        break;
                    case 12:
                        sprintf ( szBuffer, "Disconnected: disconnected remotely" );
                        break;
                    case 13:
                        sprintf ( szBuffer, "Disconnected: connection lost remotely" );
                        break;
                    case 17:
                        sprintf ( szBuffer, "Disconnected: you are banned from this server" );
                        break;
                    case 20:
                        sprintf ( szBuffer, "Disconnected: server is full" );
                        break;
                    case 21:
                        sprintf ( szBuffer, "Disconnected: disconnected" );
                        break;
                    case 22:
                        sprintf ( szBuffer, "Disconnected: connection lost" );
                        break;
                    case 25:
                        sprintf ( szBuffer, "Disconnected: invalid password" );
                        break;
                    default:
                        sprintf ( szBuffer, "Disconnected: connection refused" );
                        break;
                }

                g_pCore->ShowMessageBox ( szBuffer, "Information", MB_BUTTON_OK );
                g_pNet->SetConnectionError ( 0 );
                g_pCore->GetModManager ()->RequestUnload ();
            }
        }
    }

    if ( m_ulVerifyTime != 0 && CClientTime::GetTime () > m_ulVerifyTime + 15000 )
    {
        g_pCore->ShowMessageBox ( "Client verification failed!", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
    }

    if ( m_pVote->IsActive () && m_pVote->HasVoted () )
    {
        NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
        if ( pBitStream )
        {
            pBitStream->Write ( static_cast < unsigned char > ( m_pVote->GetVote () ) );
            g_pNet->SendPacket ( PACKET_ID_VOTE_RESULT, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
            g_pNet->DeallocateNetBitStream ( pBitStream );
        }
    }

    m_pScreenshot->DoPulse ();
}


CClientGame::CClientGame ( void )
{
    m_ulConnectTime = 0;
    m_bConnected = false;
    m_bGameInitialized = false;
    m_bJoined = false;
    m_bUnknown60 = false;
    m_bUnknown61 = false;
    m_bJoinSent = false;
    m_ulVerifyTime = 0;
    m_ulSpawnTime = 0;

    if ( !g_pCore->GetModInstallRoot ( "race", m_szModRoot, MAX_PATH ) )
    {
        g_pCore->GetConsole ()->Echo ( "Could not find mod install path, cannot startup. To fix this problem, please reinstall." );
        g_pCore->GetConsole ()->Show ();
        g_pCore->GetModManager ()->RequestUnload ();
    }

    m_bGameStarted = false;
    m_szHost = NULL;
    m_usPort = 0;
    memset ( m_szNick, 0, sizeof ( m_szNick ) );

    g_pMultiplayer->DisableEnterExitVehicleKey ( true );
    g_pNet->RegisterPacketHandler ( Static_ProcessPacket, true );

    m_pManager = new CClientManager;
    m_pCheckpointManager = m_pManager->GetCheckpointManager ();
    m_pObjectManager = m_pManager->GetObjectManager ();
    m_pPlayerManager = m_pManager->GetPlayerManager ();
    m_pRadarMarkerManager = m_pManager->GetRadarMarkerManager ();
    m_pTextDisplayManager = m_pManager->GetTextDisplayManager ();
    m_pVehicleManager = m_pManager->GetVehicleManager ();
    m_pVote = m_pManager->GetVote ();
    m_pCheckpointManager->SetStreamed ( false );

    m_pNetAPI = new CNetAPI ( m_pManager );
    m_pPacketHandler57 = new CPacketHandler57;
    m_pMapInfo = new CMapInfo ( m_pManager );
    m_pPickupManager = new CPickupManager ( m_pManager );
    m_pPickups = new CClientPickups ( m_pManager, m_pPickupManager );
    m_pAdmin = new CAdmin;
    m_pRanking = new CRanking;
    m_pScoreboard = new CScoreboard ( m_pManager, m_pRanking );
    m_pRaceList = new CRaceList;
    m_pSpectator = new CSpectator ( m_pManager, m_pRanking );
    m_pPacketHandler65 = new CPacketHandler65 ( m_pManager );
    m_pRace = new CRace ( this, m_pManager );
    m_pModule = NULL;

    char szPath [ MAX_PATH ];
    _snprintf ( szPath, MAX_PATH, "%s\\screenshots", m_szModRoot );
    m_pScreenshot = new CClientScreenshot ( szPath, true, m_pTextDisplayManager );
    m_pIgnoreList = new CIgnoreList;

    g_pCore->SetMessageProcessor ( Static_ProcessMessage );
    m_bDebugPools = false;

    m_pSpawnDisplay = m_pTextDisplayManager->Create ();
    m_pSpawnDisplay->SetPosition ( CVector ( 0.5f, 0.87f, 0.0f ) );
    m_pSpawnDisplay->SetFormat ( 1 );
    m_pSpawnDisplay->SetScale ( 2.0f );
    m_pSpawnDisplay->SetColor ( 0x00FF0000 );
    m_pSpawnDisplay->ApplyEffect ( new CClientTextDisplayBlinkEffect ( 1500, 128, 255 ) );
    m_pSpawnDisplay->SetVisible ( false );
}


CClientGame::~CClientGame ( void )
{
    if ( m_szHost )
    {
        delete [] m_szHost;
    }

    g_pCore->SetMessageProcessor ( NULL );

    if ( g_pNet )
    {
        g_pNet->RegisterPacketHandler ( NULL, true );
        g_pNet->StopNetwork ();
    }

    if ( m_pModule )
    {
        m_pModule->Unknown20 ();
        m_pModule->Unknown34 ( true );
        m_pModule->Unknown04 ();
        CVerifyModule::Cleanup ();
    }

    delete m_pSpawnDisplay;
    delete m_pRace;
    delete m_pSpectator;
    delete m_pRaceList;
    delete m_pScoreboard;
    delete m_pRanking;
    delete m_pAdmin;
    delete m_pPickups;
    delete m_pPickupManager;
    delete m_pNetAPI;
    delete m_pPacketHandler57;
    delete m_pManager;
    delete m_pMapInfo;
    delete m_pScreenshot;
    delete m_pIgnoreList;
    delete m_pPacketHandler65;
}
