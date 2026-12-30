/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CRace.cpp
*  PURPOSE:     Race state
*
*****************************************************************************/

#include "StdInc.h"

static bool s_bKeyThree = false;
static bool s_bKeyTwo = false;
static bool s_bKeyOne = false;
static bool s_bKeyLeft = false;
static bool s_bKeyRight = false;


CRace::CRace ( CClientGame* pClientGame, CClientManager* pManager )
{
    m_pClientGame = pClientGame;
    m_pManager = pManager;
    m_pCheckpointManager = pManager->GetCheckpointManager ();
    m_pPlayerManager = pManager->GetPlayerManager ();
    m_pRadarMarkerManager = pManager->GetRadarMarkerManager ();
    m_pTextDisplayManager = pManager->GetTextDisplayManager ();
    m_pSpectator = pClientGame->GetSpectator ();

    m_iCheckpoint = -1;
    m_bCheckpointReady = true;
    m_ulCheckpointRetryTime = 0;
    m_bWaiting = false;
    m_bRunning = false;
    m_bFinished = false;
    m_bWeaponsDelayed = true;
    m_ulWeaponsTime = 0;

    m_pCountdownDisplay = m_pTextDisplayManager->Create ();
    m_pCountdownDisplay->SetPosition ( CVector ( 0.5f, 0.2f, 0 ) );
    m_pCountdownDisplay->SetFormat ( 1 );
    m_pCountdownDisplay->SetScale ( 2.0f );

    m_iEndReason = 0;
    m_bEnding = false;
    m_ulEndTime = 0;
    m_cOldWeather = 0;
    m_cNewWeather = 0;
    m_bUnknownD2 = false;
    m_ulBrokenTime = 0;
    m_ulSpectateTime = 0;
    m_ulTimeLimit = 0;
    m_ucRank = 0;
    m_szStatus [ 0 ] = 0;
    m_szStatus [ sizeof ( m_szStatus ) - 1 ] = 0;
}


bool CRace::ProcessMessage ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_pSpectator->IsSpectating () )
    {
        switch ( uMsg )
        {
            case WM_KEYUP:
            {
                switch ( wParam )
                {
                    case VK_RIGHT:
                        s_bKeyRight = false;
                        break;

                    case VK_LEFT:
                        s_bKeyLeft = false;
                        break;

                    case '1':
                        s_bKeyOne = false;
                        break;

                    case '2':
                        s_bKeyTwo = false;
                        break;

                    case '3':
                        s_bKeyThree = false;
                        break;
                }
                break;
            }

            case WM_KEYDOWN:
            {
                switch ( wParam )
                {
                    case VK_RIGHT:
                        if ( !s_bKeyRight )
                        {
                            m_pSpectator->SpectateNext ( NULL );
                            s_bKeyRight = true;
                        }
                        break;

                    case VK_LEFT:
                        if ( !s_bKeyLeft )
                        {
                            m_pSpectator->SpectatePrevious ( NULL );
                            s_bKeyLeft = true;
                        }
                        break;

                    case '1':
                        if ( !s_bKeyOne )
                        {
                            m_pSpectator->SetMode ( 1 );
                            s_bKeyOne = true;
                        }
                        break;

                    case '2':
                        if ( !s_bKeyTwo )
                        {
                            m_pSpectator->SetMode ( 2 );
                            s_bKeyTwo = true;
                        }
                        break;

                    case '3':
                        if ( !s_bKeyThree )
                        {
                            m_pSpectator->SetMode ( 3 );
                            s_bKeyThree = true;
                        }
                        break;
                }
                break;
            }
        }
    }

    return false;
}


void CRace::Packet_ObjectList ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (11). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    int iRead = 0;
    while ( iRead < bitStream.GetNumberOfBytesUsed () )
    {
        unsigned short usModelID = 0;
        bitStream.Read ( usModelID );

        CVector vecPosition;
        bitStream.Read ( vecPosition.fX );
        bitStream.Read ( vecPosition.fY );
        bitStream.Read ( vecPosition.fZ );

        CVector vecRotation;
        bitStream.Read ( vecRotation.fX );
        bitStream.Read ( vecRotation.fY );
        bitStream.Read ( vecRotation.fZ );

        iRead += 26;

        if ( CClientObjectManager::IsValidModel ( usModelID ) )
        {
            CClientObject* pObject = m_pManager->GetObjectManager ()->Create ( usModelID, INVALID_ELEMENT_ID );
            pObject->SetOrientation ( vecPosition, vecRotation );
        }
    }
}


void CRace::Packet_ObjectClear ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (13). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    m_pManager->GetObjectManager ()->DeleteAll ();
}


void CRace::Packet_CheckpointAdd ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (13). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID;
    CVector vecPosition;
    float fSize = 4.0f;
    unsigned char ucType = 0;
    unsigned char ucColor [ 3 ] = { 0, 0, 255 };

    bitStream.Read ( ucID );
    bitStream.Read ( vecPosition.fX );
    bitStream.Read ( vecPosition.fY );
    bitStream.Read ( vecPosition.fZ );
    if ( bitStream.GetNumberOfBytesUsed () > 13 )
    {
        bitStream.Read ( ucType );
        if ( bitStream.GetNumberOfBytesUsed () > 14 )
        {
            unsigned char ucSize = 64;
            bitStream.Read ( ucSize );
            fSize = static_cast < float > ( ucSize ) / 16.0f;
            if ( bitStream.GetNumberOfBytesUsed () > 15 )
            {
                bitStream.Read ( ucColor [ 0 ] );
                bitStream.Read ( ucColor [ 1 ] );
                bitStream.Read ( ucColor [ 2 ] );
            }
        }
    }

    CClientCheckpoint* pCheckpoint = m_pCheckpointManager->Create ( ucType, ucID );
    if ( pCheckpoint )
    {
        pCheckpoint->SetPosition ( vecPosition );
        pCheckpoint->SetSize ( fSize );
        pCheckpoint->SetColor ( ucColor [ 0 ], ucColor [ 1 ], ucColor [ 2 ], 255 );

        CClientRadarMarker* pMarker = m_pRadarMarkerManager->Create ( INVALID_ELEMENT_ID );
        pMarker->AttachTo ( pCheckpoint );
        pMarker->SetColor ( ucColor [ 0 ], ucColor [ 1 ], ucColor [ 2 ], 255 );

        if ( ucID )
        {
            CClientCheckpoint* pPrevious = m_pCheckpointManager->Get ( ucID - 1 );
            if ( pPrevious )
            {
                pPrevious->SetNextPosition ( vecPosition );
                if ( pCheckpoint->GetCheckpointType () == CClientCheckpoint::TYPE_CORONA )
                {
                    pPrevious->GetPosition ( vecPosition );
                    pCheckpoint->SetNextPosition ( vecPosition );
                }
            }
        }
        else
        {
            if ( pCheckpoint->GetCheckpointType () == CClientCheckpoint::TYPE_CORONA )
            {
                vecPosition.fX += 10.0f;
                pCheckpoint->SetNextPosition ( vecPosition );
            }
        }
    }
    else
    {
        g_pCore->ShowMessageBox ( "Internal error (1). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
    }
}


void CRace::Packet_CheckpointClear ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (14). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    m_pCheckpointManager->DeleteAll ();
    m_bCheckpointReady = true;
}


void CRace::Packet_RaceInfo ( NetBitStreamInterface& bitStream )
{
    // Map name
    unsigned char ucNameLength = 0;
    bitStream.Read ( ucNameLength );
    if ( ucNameLength > 0 )
    {
        char szMapName [ 256 ];
        bitStream.Read ( szMapName, ucNameLength );
        szMapName [ ucNameLength ] = 0;
        StripUnprintable ( szMapName, ' ' );

        g_pCore->ChatPrintf ( "* Server is playing '%s'", szMapName );
    }

    // Time and weather
    unsigned char ucHour = 12;
    bitStream.Read ( ucHour );
    unsigned char ucMinute = 0;
    bitStream.Read ( ucMinute );
    unsigned char ucWeather = 0;
    bitStream.Read ( ucWeather );

    if ( ucHour < 24 && ucMinute < 60 )
    {
        g_pGame->GetClock ()->Set ( ucHour, ucMinute );
    }
    else
    {
        g_pGame->GetClock ()->Set ( 12, 0 );
    }

    if ( ucWeather > 9 )
    {
        ucWeather = 0;
    }
    m_cOldWeather = ucWeather;
    m_cNewWeather = ucWeather;
    g_pGame->GetWeather ()->Set ( m_cOldWeather, m_cNewWeather );

    // Time that is left
    unsigned long ulTimeLeft = 0;
    bitStream.Read ( ulTimeLeft );
    unsigned long ulCurrentTime = CClientTime::GetTime ();
    if ( ulTimeLeft > 0 )
    {
        m_ulTimeLimit = ulTimeLeft * 1000 + ulCurrentTime;
    }
    else
    {
        m_ulTimeLimit = 0;
    }

    // Checkpoints
    bitStream.Read ( m_ucCheckpoints );
    m_iCheckpoint = 0;
    m_bCheckpointReady = true;
    if ( m_ucCheckpoints > 0 )
    {
        _snprintf ( m_szStatus, sizeof ( m_szStatus ), "?\n0 / %u", m_ucCheckpoints );
    }
    else
    {
        m_szStatus [ 0 ] = 0;
    }

    if ( m_ucCheckpoints > 0 )
    {
        m_pClientGame->GetRanking ()->SetStartTime ( CClientTime::GetTime () );
        m_pClientGame->GetScoreboard ()->SetShowRanking ( true );
    }
    else
    {
        m_pClientGame->GetRanking ()->SetStartTime ( 0 );
        m_pClientGame->GetScoreboard ()->SetShowRanking ( false );
    }

    m_bWaiting = false;
    m_bRunning = true;
}


void CRace::Packet_RaceStart ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (16). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucCountdown = 0;
    bitStream.Read ( ucCountdown );
    unsigned char ucMinute = 0;
    bitStream.Read ( ucMinute );
    unsigned char ucHour = 12;
    bitStream.Read ( ucHour );
    unsigned char ucWeather = 0;
    bitStream.Read ( ucWeather );
    bitStream.Read ( m_ucCheckpoints );
    m_ulTimeLimit = 0;

    unsigned char ucNameLength = 0;
    bitStream.Read ( ucNameLength );
    char szMapName [ 256 ];
    memset ( szMapName, 0, sizeof ( szMapName ) );
    if ( ucNameLength > 0 )
    {
        bitStream.Read ( szMapName, ucNameLength );
    }

    if ( !bitStream.Read ( m_bWeaponsDelayed ) )
    {
        m_bWeaponsDelayed = true;
    }

    // Remove the previous map
    m_iCheckpoint = 0;
    m_bCheckpointReady = true;
    m_pCheckpointManager->DeleteAll ();
    m_pManager->GetObjectManager ()->DeleteAll ();
    g_pClientGame->GetPickupManager ()->DeleteAll ();

    if ( m_ucCheckpoints > 0 )
    {
        _snprintf ( m_szStatus, sizeof ( m_szStatus ), "?\n0 / %u", m_ucCheckpoints );
    }
    else
    {
        m_szStatus [ 0 ] = 0;
    }

    g_pCore->ChatPrintf ( "* Map '%s' started!", szMapName );

    // Time and weather
    if ( ucHour < 24 && ucMinute < 60 )
    {
        g_pGame->GetClock ()->Set ( ucHour, ucMinute );
    }
    else
    {
        g_pGame->GetClock ()->Set ( 12, 0 );
    }

    if ( ucWeather > 9 )
    {
        ucWeather = 0;
    }
    m_cOldWeather = ucWeather;
    m_cNewWeather = ucWeather;
    g_pGame->GetWeather ()->Set ( m_cOldWeather, m_cNewWeather );

    m_pClientGame->GetRanking ()->DeleteAll ();
    m_pClientGame->GetScoreboard ()->SetShowRanking ( false );
    m_pClientGame->GetScoreboard ()->SetForced ( false );

    m_pCountdownDisplay->SetVisible ( false );
    if ( ucCountdown > 0 )
    {
        m_iEndReason = 1;
        m_bEnding = true;
        m_ulEndTime = CClientTime::GetTime () + ucCountdown * 1000;
        m_ucWinner = 0;
    }

    m_ulWeaponsTime = 0;
    g_pMultiplayer->DisableAllVehicleWeapons ( true );
    m_bWaiting = true;
    m_bRunning = true;
}


void CRace::Packet_PlayerFinish ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (19). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucID = 0xFF;
    bitStream.Read ( ucID );
    unsigned char ucRank = 0xFF;
    bitStream.Read ( ucRank );
    unsigned long ulTime = 0;
    bitStream.Read ( ulTime );

    CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
    if ( pPlayer )
    {
        if ( pPlayer->IsLocalPlayer () )
        {
            g_pGame->GetAudio ()->PlayBeatTrack ( 11 );

            m_bFinished = true;
            g_pGame->GetPad ()->Disable ( true );
            g_pGame->GetPad ()->Clear ();

            if ( m_ucCheckpoints > 0 )
            {
                m_pClientGame->GetScoreboard ()->SetShowRanking ( true );
                m_pClientGame->GetScoreboard ()->SetForced ( true );
            }
            else
            {
                m_pClientGame->GetScoreboard ()->SetShowRanking ( false );
                m_pClientGame->GetScoreboard ()->SetForced ( false );
            }

            CClientTextDisplay* pTextDisplay = NULL;
            switch ( ucRank )
            {
                case 1:
                    pTextDisplay = m_pTextDisplayManager->Create ( "You finished FIRST!" );
                    break;

                case 2:
                    pTextDisplay = m_pTextDisplayManager->Create ( "You finished SECOND!" );
                    break;

                case 3:
                    pTextDisplay = m_pTextDisplayManager->Create ( "You finished THIRD!" );
                    break;
            }

            if ( pTextDisplay )
            {
                pTextDisplay->SetExpiration ( CClientTime::GetTime () + 3000 );
                pTextDisplay->SetPosition ( CVector ( 0.5f, 0.1f, 0 ) );
                pTextDisplay->SetScale ( 1.5f );
                pTextDisplay->SetFormat ( 1 );
                pTextDisplay->ApplyEffect ( new CClientTextDisplayFadeEffect ( 500, CClientTextDisplayFadeEffect::FADE_OUT ) );
            }

            m_ulSpectateTime = CClientTime::GetTime () + 3000;
        }

        m_pClientGame->GetRanking ()->Set ( pPlayer, ucRank, ulTime );
    }
}


void CRace::Packet_RaceStop ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (20). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    m_bCheckpointReady = true;
    m_ulTimeLimit = 0;
    m_ulWeaponsTime = 0;
    g_pMultiplayer->DisableAllVehicleWeapons ( true );

    m_pCheckpointManager->DeleteAll ();
    m_pManager->GetObjectManager ()->DeleteAll ();
    g_pClientGame->GetPickupManager ()->DeleteAll ();

    m_bFinished = true;
    g_pGame->GetPad ()->Disable ( true );
    g_pGame->GetPad ()->Clear ();

    if ( m_ucCheckpoints > 0 )
    {
        m_pClientGame->GetScoreboard ()->SetShowRanking ( true );
        m_pClientGame->GetScoreboard ()->SetForced ( true );
    }
    else
    {
        m_pClientGame->GetScoreboard ()->SetShowRanking ( false );
        m_pClientGame->GetScoreboard ()->SetForced ( false );
    }

    m_pClientGame->HideSpawnDisplay ();
    m_bRunning = false;
}


void CRace::CheckpointPulse ( void )
{
    if ( m_bCheckpointReady )
    {
        if ( m_iCheckpoint > -1 )
        {
            CClientCheckpoint* pCheckpoint = m_pCheckpointManager->Get ( m_iCheckpoint );
            if ( pCheckpoint )
            {
                CClientPlayer* pLocalPlayer = m_pPlayerManager->GetLocalPlayer ();
                if ( pLocalPlayer )
                {
                    CClientPlayerModel* pModel = pLocalPlayer->GetModel ();
                    if ( pModel )
                    {
                        CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                        if ( pVehicle )
                        {
                            CVector vecPosition;
                            pVehicle->GetPosition ( vecPosition );
                            if ( pCheckpoint->IsHit ( vecPosition ) )
                            {
                                m_bCheckpointReady = false;
                                m_ulCheckpointRetryTime = CClientTime::GetTime () + 2000;

                                NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                                if ( pBitStream )
                                {
                                    g_pNet->SendPacket ( PACKET_ID_CHECKPOINT_HIT, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                                    g_pNet->DeallocateNetBitStream ( pBitStream );
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    else
    {
        if ( CClientTime::GetTime () > m_ulCheckpointRetryTime )
        {
            m_bCheckpointReady = true;
            m_ulCheckpointRetryTime = 0;
        }
    }
}


void CRace::UpdateStatus ( void )
{
    if ( m_ucCheckpoints > 0 && m_ucRank > 0 && m_iCheckpoint > -1 )
    {
        char szRank [ 32 ] = { 0 };
        sprintf ( szRank, "%d", m_ucRank );
        size_t sizeRank = strlen ( szRank );

        bool bTeen = sizeRank > 1 && szRank [ sizeRank - 2 ] == '1';
        if ( !bTeen )
        {
            switch ( szRank [ sizeRank - 1 ] )
            {
                case '1':
                    _snprintf ( m_szStatus, sizeof ( m_szStatus ), "%ust\n%u / %u", m_ucRank, m_iCheckpoint, m_ucCheckpoints );
                    break;
                case '2':
                    _snprintf ( m_szStatus, sizeof ( m_szStatus ), "%und\n%u / %u", m_ucRank, m_iCheckpoint, m_ucCheckpoints );
                    break;
                case '3':
                    _snprintf ( m_szStatus, sizeof ( m_szStatus ), "%urd\n%u / %u", m_ucRank, m_iCheckpoint, m_ucCheckpoints );
                    break;
                default:
                    _snprintf ( m_szStatus, sizeof ( m_szStatus ), "%uth\n%u / %u", m_ucRank, m_iCheckpoint, m_ucCheckpoints );
                    break;
            }
        }
        else
        {
            _snprintf ( m_szStatus, sizeof ( m_szStatus ), "%uth\n%u / %u", m_ucRank, m_iCheckpoint, m_ucCheckpoints );
        }
    }
    else
    {
        m_szStatus [ 0 ] = 0;
    }
}


CRace::~CRace ( void )
{
    delete m_pCountdownDisplay;
}


void CRace::DoPulse ( void )
{
    unsigned long ulCurrentTime = CClientTime::GetTime ();
    float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

    // Time that is left
    if ( m_ulTimeLimit != 0 && !m_bEnding )
    {
        char szTimeLeft [ 192 ];
        if ( m_ulTimeLimit >= ulCurrentTime )
        {
            unsigned long ulTimeLeft = m_ulTimeLimit - ulCurrentTime;
            if ( ulTimeLeft < 3600000 )
            {
                if ( ulTimeLeft == 0 )
                {
                    strcpy ( szTimeLeft, "00:00:00" );
                }
                else
                {
                    unsigned long ulMinutes = ulTimeLeft / 60000;
                    unsigned long ulRest = ulTimeLeft % 60000;
                    unsigned long ulSeconds = ulRest / 1000;
                    unsigned long ulHundredths = ulRest % 1000 / 10;
                    sprintf ( szTimeLeft, "%02u:%02u:%02u", ulMinutes, ulSeconds, ulHundredths );
                }
            }
            else
            {
                sprintf ( szTimeLeft, "59:59:99" );
            }
        }
        else
        {
            sprintf ( szTimeLeft, "00:00:00" );
        }

        m_pTextDisplayManager->Draw ( szTimeLeft, CVector ( 0.5f, 0.01f, 0 ), 0.9f, 0xFFFF0000 );
    }

    // Weapons work a few seconds after the start
    if ( m_ulWeaponsTime != 0 && ulCurrentTime >= m_ulWeaponsTime )
    {
        m_ulWeaponsTime = 0;
        g_pMultiplayer->DisableAllVehicleWeapons ( false );
    }

    CheckpointPulse ();

    CHud* pHud = g_pGame->GetHud ();
    if ( !m_pSpectator->IsSpectating () )
    {
        CClientPlayer* pLocalPlayer = m_pPlayerManager->GetLocalPlayer ();
        if ( pLocalPlayer )
        {
            CClientPlayerModel* pModel = pLocalPlayer->GetModel ();
            if ( pModel )
            {
                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                if ( pVehicle && m_ulSpectateTime == 0 )
                {
                    if ( pVehicle->GetVehicleType () == CLIENTVEHICLE_BOAT )
                    {
                        if ( pVehicle->IsEngineBroken () )
                        {
                            if ( m_ulBrokenTime == 0 )
                            {
                                m_ulBrokenTime = ulCurrentTime;
                            }
                        }
                        else
                        {
                            m_ulBrokenTime = 0;
                        }

                        if ( pModel->GetGamePlayer ()->GetHealth () < 1.0f ||
                             pVehicle->GetHealth () < 1.0f ||
                             ( m_ulBrokenTime != 0 && m_ulBrokenTime < ulCurrentTime - 5000 ) )
                        {
                            NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                            if ( pBitStream )
                            {
                                pBitStream->Write ( static_cast < unsigned char > ( 0 ) );
                                g_pNet->SendPacket ( PACKET_ID_PLAYER_DIED, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                                g_pNet->DeallocateNetBitStream ( pBitStream );
                            }

                            m_bFinished = true;
                            g_pGame->GetHud ()->Disable ( true );
                            m_pManager->GetCamera ()->SetFocus ( pLocalPlayer, 56, false );
                            m_ulSpectateTime = ulCurrentTime + 3000;
                            m_bDead = true;
                            pLocalPlayer->SetDead ( true );
                        }
                    }
                    else
                    {
                        if ( pModel->GetGamePlayer ()->GetHealth () < 1.0f ||
                             pVehicle->GetHealth () < 1.0f ||
                             pVehicle->IsInWater () )
                        {
                            unsigned char ucInWater = 0;
                            if ( pVehicle->IsInWater () )
                            {
                                pModel->SetFrozen ( true );
                                ucInWater = 1;
                            }

                            NetBitStreamInterface* pBitStream = g_pNet->AllocateNetBitStream ();
                            if ( pBitStream )
                            {
                                pBitStream->Write ( ucInWater );
                                g_pNet->SendPacket ( PACKET_ID_PLAYER_DIED, pBitStream, PACKET_PRIORITY_HIGH, PACKET_RELIABILITY_RELIABLE );
                                g_pNet->DeallocateNetBitStream ( pBitStream );
                            }

                            m_bFinished = true;
                            g_pGame->GetHud ()->Disable ( true );
                            m_pManager->GetCamera ()->SetFocus ( pLocalPlayer, 56, false );
                            m_ulSpectateTime = ulCurrentTime + 3000;
                            m_bDead = true;
                            pLocalPlayer->SetDead ( true );
                        }
                    }

                    // Vehicle health and speed
                    CVector vecMoveSpeed;
                    pVehicle->GetMoveSpeed ( vecMoveSpeed );
                    float fSpeed = sqrt ( vecMoveSpeed.fX * vecMoveSpeed.fX + vecMoveSpeed.fY * vecMoveSpeed.fY + vecMoveSpeed.fZ * vecMoveSpeed.fZ );

                    float fHealth = pVehicle->GetHealth () - 250.0f;
                    if ( fHealth > 750.0f )
                    {
                        fHealth = 750.0f;
                    }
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
                    if ( fHealth <= 0 )
                    {
                        iRed = 255;
                        iGreen = 0;
                    }

                    int iBarHeight = static_cast < int > ( fHeight * 0.02f );
                    int iBarWidth = static_cast < int > ( fWidth * 0.09625f );
                    float fBarX = fWidth * 0.8528125f;
                    pHud->DrawBarChart ( fBarX, fHeight * 0.1083333f, iBarWidth, iBarHeight, ( pVehicle->GetHealth () - 250.0f ) * 0.13333334f, COLOR_ABGR ( 255, 0, static_cast < int > ( iGreen * 0.65 ), static_cast < int > ( iRed * 0.65f ) ), 0 );
                    pHud->DrawBarChart ( fBarX, fHeight * 0.1383333f, iBarWidth, iBarHeight, fSpeed * 76.92308f, COLOR_ABGR ( 255, 180, 29, 25 ), 0 );
                }
            }
        }

        if ( m_ulSpectateTime > 0 && ulCurrentTime >= m_ulSpectateTime )
        {
            m_pSpectator->Start ();
            m_ulSpectateTime = 0;
            g_pGame->GetPad ()->Disable ( true );
            g_pGame->GetPad ()->Clear ();
            m_bFinished = false;
        }
    }

    // Countdown
    if ( m_bEnding )
    {
        m_pCountdownDisplay->SetVisible ( true );
        if ( ulCurrentTime >= m_ulEndTime )
        {
            m_bEnding = false;
            m_ulEndTime = 0;
        }
        else
        {
            unsigned long ulSeconds = ( m_ulEndTime - ulCurrentTime ) / 1000 + 1;
            char szSeconds [ 16 ];
            if ( ulSeconds == 1 )
            {
                strcpy ( szSeconds, "second" );
            }
            else
            {
                strcpy ( szSeconds, "seconds" );
            }

            char szText [ 512 ];
            switch ( m_iEndReason )
            {
                case 1:
                {
                    sprintf ( szText, "%u", ulSeconds );
                    break;
                }

                case 2:
                {
                    CClientPlayer* pWinner = m_pPlayerManager->Get ( m_ucWinner );
                    if ( pWinner && pWinner->GetNick () )
                    {
                        sprintf ( szText, "%s won! Race ends in %u %s!", pWinner->GetNick (), ulSeconds, szSeconds );
                    }
                    else
                    {
                        sprintf ( szText, "Race ends in %u %s!", ulSeconds, szSeconds );
                    }
                    break;
                }

                case 3:
                {
                    sprintf ( szText, "New race in %u %s!", ulSeconds, szSeconds );
                    break;
                }

                case 4:
                {
                    sprintf ( szText, "Race ends in %u %s because there's only one player in the race!", ulSeconds, szSeconds );
                    break;
                }

                case 5:
                {
                    CClientPlayer* pWinner = m_pPlayerManager->Get ( m_ucWinner );
                    if ( pWinner && pWinner->GetNick () )
                    {
                        sprintf ( szText, "%s has won as the last player alive! Race ends in %u %s!", pWinner->GetNick (), ulSeconds, szSeconds );
                    }
                    else
                    {
                        sprintf ( szText, "Race ends in %u %s!", ulSeconds, szSeconds );
                    }
                    break;
                }
            }

            // The original has no default case, so another reason would show an uninitialized text
            m_pCountdownDisplay->SetCaption ( szText );
        }
    }
    else
    {
        m_pCountdownDisplay->SetVisible ( false );
    }

    // Keep the weather and the driving skills
    g_pGame->GetWeather ()->Set ( m_cOldWeather, m_cOldWeather );
    g_pGame->GetStats ()->SetStatValue ( 230, 1000.0f );
    g_pGame->GetStats ()->SetStatValue ( 229, 1000.0f );
    g_pGame->GetStats ()->SetStatValue ( 223, 1000.0f );
    g_pGame->GetStats ()->SetStatValue ( 160, 1000.0f );

    // Race time and rank
    if ( m_ucCheckpoints > 0 )
    {
        bool bHasFinished = false;
        unsigned long ulTime = 0;
        SRankingEntry* pEntry = m_pClientGame->GetRanking ()->Get ( m_pPlayerManager->GetLocalPlayer () );
        if ( pEntry )
        {
            ulTime = pEntry->ulTime;
            bHasFinished = ulTime != 0;
        }
        if ( ulTime == 0 )
        {
            ulTime = m_pClientGame->GetRanking ()->GetStartTime ();
            if ( ulTime > 0 )
            {
                ulTime = ulCurrentTime - ulTime;
            }
        }

        if ( ulTime > 0 || m_bRunning )
        {
            char szTime [ 64 ];
            if ( ulTime < 3600000 )
            {
                unsigned long ulMinutes = ulTime / 60000;
                unsigned long ulRest = ulTime % 60000;
                unsigned long ulSeconds = ulRest / 1000;
                unsigned long ulHundredths = ulRest % 1000 / 10;
                sprintf ( szTime, "%02u:%02u:%02u", ulMinutes, ulSeconds, ulHundredths );
            }
            else
            {
                sprintf ( szTime, "59:59:99" );
            }

            g_pGame->GetHud ()->Draw2DPolygon ( fWidth * 0.875f, fHeight * 0.945f, fWidth, fHeight * 0.945f, fWidth * 0.875f, fHeight, fWidth, fHeight, 0x78000000 );
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fWidth * 0.88f ), static_cast < int > ( fHeight * 0.95f ), static_cast < int > ( fWidth ), static_cast < int > ( fHeight ), 0xFFFFFFFF, szTime, 1.5f, 0 );
        }

        if ( m_szStatus [ 0 ] && ( !m_bDead || bHasFinished ) )
        {
            g_pGame->GetHud ()->Draw2DPolygon ( fWidth * 0.875f, fHeight * 0.865f, fWidth, fHeight * 0.865f, fWidth * 0.875f, fHeight * 0.945f, fWidth, fHeight * 0.945f, 0x78700000 );
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( fWidth * 0.88f ), static_cast < int > ( fHeight * 0.87f ), static_cast < int > ( fWidth ), static_cast < int > ( fHeight ), 0xFFFFFFFF, m_szStatus, 1.5f, 0 );
        }
    }

    if ( m_bFinished )
    {
        g_pGame->GetPad ()->Disable ( true );
        g_pGame->GetPad ()->Clear ();
    }
}


void CRace::Packet_CheckpointHit ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (15). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    if ( bitStream.GetNumberOfBytesUsed () > 0 )
    {
        unsigned char ucID = 0xFF;
        bitStream.Read ( ucID );

        CClientPlayer* pPlayer = m_pPlayerManager->Get ( ucID );
        if ( !pPlayer )
        {
            return;
        }
        bool bLocalPlayer = pPlayer->IsLocalPlayer ();

        // The checkpoint can change the vehicle
        unsigned char ucModel = 0;
        unsigned short usModelID = 0;
        bitStream.Read ( ucModel );
        if ( ucModel > 0 )
        {
            usModelID = ucModel;
            usModelID += 400;
        }
        char cColor1 = 0;
        bitStream.Read ( cColor1 );
        char cColor2 = 0;
        bitStream.Read ( cColor2 );
        char cColor3 = 0;
        bitStream.Read ( cColor3 );
        char cColor4 = 0;
        bitStream.Read ( cColor4 );

        if ( CClientVehicleManager::IsValidModel ( usModelID ) )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            if ( pModel )
            {
                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                if ( pVehicle )
                {
                    pVehicle->SetModel ( usModelID, false );
                    pVehicle->SetHelicopterRotorSpeed ( 0.22f );
                    pVehicle->SetColor ( cColor1, cColor2, cColor3, cColor4 );
                }
            }
        }
        else
        {
            g_pCore->ShowMessageBox ( "Protocol error (26). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
            g_pCore->GetModManager ()->RequestUnload ();
            return;
        }

        if ( !bLocalPlayer )
        {
            return;
        }
    }

    if ( m_iCheckpoint > -1 )
    {
        CClientCheckpoint* pCheckpoint = m_pCheckpointManager->Get ( m_iCheckpoint );
        if ( pCheckpoint )
        {
            m_pRadarMarkerManager->DeleteByEntity ( pCheckpoint );
            pCheckpoint->SetVisible ( false );
        }

        g_pGame->GetAudio ()->PlayFrontEndSound ( 43 );

        // Show the next two
        pCheckpoint = m_pCheckpointManager->Get ( m_iCheckpoint + 1 );
        if ( pCheckpoint )
        {
            if ( !pCheckpoint->IsVisible () )
            {
                CClientRadarMarker* pMarker = m_pRadarMarkerManager->Create ( INVALID_ELEMENT_ID );
                pMarker->AttachTo ( pCheckpoint );
                unsigned char ucRed, ucGreen, ucBlue, ucAlpha;
                pCheckpoint->GetColor ( ucRed, ucGreen, ucBlue, ucAlpha );
                pMarker->SetColor ( ucRed, ucGreen, ucBlue, 255 );
                pCheckpoint->SetVisible ( true );
            }

            pCheckpoint = m_pCheckpointManager->Get ( m_iCheckpoint + 2 );
            if ( pCheckpoint && !pCheckpoint->IsVisible () )
            {
                CClientRadarMarker* pMarker = m_pRadarMarkerManager->Create ( INVALID_ELEMENT_ID );
                pMarker->AttachTo ( pCheckpoint );
                unsigned char ucRed, ucGreen, ucBlue, ucAlpha;
                pCheckpoint->GetColor ( ucRed, ucGreen, ucBlue, ucAlpha );
                pMarker->SetColor ( ucRed, ucGreen, ucBlue, 255 );
                pCheckpoint->SetVisible ( true );
            }
        }

        m_iCheckpoint++;
        m_bCheckpointReady = true;
        m_ulCheckpointRetryTime = 0;
        UpdateStatus ();
    }
}


void CRace::Packet_RaceEnd ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (18). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned char ucReason = 0;
    unsigned char ucSeconds = 0;
    unsigned char ucWinner = 0xFF;
    bitStream.Read ( ucReason );
    bitStream.Read ( ucSeconds );
    if ( !bitStream.Read ( ucWinner ) )
    {
        ucWinner = 0xFF;
    }

    m_iEndReason = ucReason;
    if ( ucSeconds > 0 )
    {
        m_bEnding = true;
        m_ulEndTime = CClientTime::GetTime () + ucSeconds * 1000;
        m_ucWinner = ucWinner;
    }
    else
    {
        m_bEnding = false;
        m_ulEndTime = 0;
        m_ucWinner = 0;
    }

    if ( ucReason == 3 )
    {
        Packet_RaceStop ( bitStream );
    }
}


void CRace::Packet_RankList ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (21). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    for ( int i = 0; i < bitStream.GetNumberOfBytesUsed (); i += 2 )
    {
        unsigned char ucID;
        unsigned char ucRank;
        bitStream.Read ( ucID );
        bitStream.Read ( ucRank );

        CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->Get ( ucID );
        if ( pPlayer && pPlayer->IsLocalPlayer () )
        {
            m_ucRank = ucRank;
            UpdateStatus ();
        }

        SRankingEntry* pEntry = m_pClientGame->GetRanking ()->Get ( pPlayer );
        if ( pEntry )
        {
            if ( pEntry->ulTime == 0 )
            {
                pEntry->ucRank = ucRank;
            }
        }
        else
        {
            m_pClientGame->GetRanking ()->Set ( pPlayer, ucRank, 0 );
        }
    }
}


void CRace::SetCheckpoint ( int iCheckpoint )
{
    if ( iCheckpoint != m_iCheckpoint )
    {
        // Hide the current ones
        list < CClientCheckpoint* > ::const_iterator iter = m_pCheckpointManager->IterBegin ();
        for ( ; iter != m_pCheckpointManager->IterEnd (); iter++ )
        {
            CClientCheckpoint* pCheckpoint = *iter;
            if ( pCheckpoint->IsVisible () )
            {
                m_pRadarMarkerManager->DeleteByEntity ( pCheckpoint );
                pCheckpoint->SetVisible ( false );
            }
        }

        // Show the new one and the one after it
        CClientCheckpoint* pCheckpoint = m_pCheckpointManager->Get ( iCheckpoint );
        if ( pCheckpoint )
        {
            pCheckpoint->SetVisible ( true );
            CClientRadarMarker* pMarker = m_pRadarMarkerManager->Create ( INVALID_ELEMENT_ID );
            pMarker->AttachTo ( pCheckpoint );
            unsigned char ucRed, ucGreen, ucBlue, ucAlpha;
            pCheckpoint->GetColor ( ucRed, ucGreen, ucBlue, ucAlpha );
            pMarker->SetColor ( ucRed, ucGreen, ucBlue, 255 );

            CClientCheckpoint* pNext = m_pCheckpointManager->Get ( iCheckpoint + 1 );
            if ( pNext )
            {
                pNext->SetVisible ( true );
                CClientRadarMarker* pMarker = m_pRadarMarkerManager->Create ( INVALID_ELEMENT_ID );
                pMarker->AttachTo ( pNext );
                unsigned char ucRed, ucGreen, ucBlue, ucAlpha;
                pNext->GetColor ( ucRed, ucGreen, ucBlue, ucAlpha );
                pMarker->SetColor ( ucRed, ucGreen, ucBlue, 255 );

                CVector vecPosition;
                pNext->GetPosition ( vecPosition );
                pCheckpoint->SetNextPosition ( vecPosition );
                if ( pNext->GetCheckpointType () == CClientCheckpoint::TYPE_CORONA )
                {
                    pCheckpoint->GetPosition ( vecPosition );
                    pNext->SetNextPosition ( vecPosition );
                }
            }
        }

        m_iCheckpoint = iCheckpoint;
    }
}


void CRace::Packet_CheckpointSet ( NetBitStreamInterface& bitStream )
{
    unsigned char ucCheckpoint = 0xFF;
    if ( bitStream.Read ( ucCheckpoint ) )
    {
        SetCheckpoint ( ucCheckpoint );
    }
    else
    {
        g_pCore->ShowMessageBox ( "Protocol error (101). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
    }
}


void CRace::Packet_RaceGo ( NetBitStreamInterface& bitStream )
{
    if ( !m_pClientGame->IsJoined () )
    {
        g_pCore->ShowMessageBox ( "Protocol error (17). If this problem repeats, please post a bug report in our forums at www.mtavc.com.", "Information", MB_BUTTON_OK );
        g_pCore->GetModManager ()->RequestUnload ();
        return;
    }

    unsigned long ulTimeLeft = 0;
    bitStream.Read ( ulTimeLeft );
    unsigned long ulCurrentTime = CClientTime::GetTime ();
    if ( ulTimeLeft > 0 )
    {
        m_ulTimeLimit = ulTimeLeft + ulCurrentTime;
    }
    else
    {
        m_ulTimeLimit = 0;
    }

    m_bEnding = false;
    m_ulEndTime = 0;
    m_ucWinner = 0;
    m_pCountdownDisplay->SetVisible ( false );

    CClientTextDisplay* pTextDisplay = m_pTextDisplayManager->Create ( "GO!" );
    pTextDisplay->ApplyEffect ( new CClientTextDisplayFadeEffect ( 800, CClientTextDisplayFadeEffect::FADE_OUT ) );
    pTextDisplay->SetColor ( 0xFFFF0000 );
    pTextDisplay->SetPosition ( CVector ( 0.5f, 0.2f, 0 ) );
    pTextDisplay->SetScale ( 2.0f );
    pTextDisplay->SetFormat ( 1 );
    pTextDisplay->SetExpiration ( CClientTime::GetTime () + 1800 );

    list < CClientPlayer* > ::const_iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        CClientPlayerModel* pModel = ( *iter )->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                pModel->SetFrozen ( false );
                pVehicle->SetCollisionEnabled ( true );
            }
        }
    }

    m_bFinished = false;
    g_pGame->GetPad ()->Disable ( false );
    if ( m_bWeaponsDelayed )
    {
        m_ulWeaponsTime = CClientTime::GetTime () + 4000;
    }

    if ( m_ucCheckpoints > 0 )
    {
        m_pClientGame->GetRanking ()->SetStartTime ( ulCurrentTime );
        m_pClientGame->GetScoreboard ()->SetShowRanking ( true );
    }
    else
    {
        m_pClientGame->GetRanking ()->SetStartTime ( 0 );
        m_pClientGame->GetScoreboard ()->SetShowRanking ( false );
    }

    m_bWaiting = false;
}


bool CRace::ProcessPacket ( char cPacketID, NetBitStreamInterface& bitStream )
{
    if ( m_pClientGame->IsGameInitialized () )
    {
        switch ( cPacketID )
        {
            case PACKET_ID_OBJECT_LIST:
                Packet_ObjectList ( bitStream );
                return true;

            case PACKET_ID_OBJECT_CLEAR:
                Packet_ObjectClear ( bitStream );
                return true;

            case PACKET_ID_CHECKPOINT_ADD:
                Packet_CheckpointAdd ( bitStream );
                return true;

            case PACKET_ID_CHECKPOINT_CLEAR:
                Packet_CheckpointClear ( bitStream );
                return true;

            case PACKET_ID_CHECKPOINT_HIT:
                Packet_CheckpointHit ( bitStream );
                return true;

            case PACKET_ID_CHECKPOINT_SET:
                Packet_CheckpointSet ( bitStream );
                return true;

            case PACKET_ID_RACE_INFO:
                Packet_RaceInfo ( bitStream );
                return true;

            case PACKET_ID_RACE_START:
                Packet_RaceStart ( bitStream );
                return true;

            case PACKET_ID_RACE_GO:
                Packet_RaceGo ( bitStream );
                return true;

            case PACKET_ID_RACE_END:
                Packet_RaceEnd ( bitStream );
                return true;

            case PACKET_ID_PLAYER_FINISH:
                Packet_PlayerFinish ( bitStream );
                return true;

            case PACKET_ID_RACE_STOP:
                Packet_RaceStop ( bitStream );
                return true;

            case PACKET_ID_RANK_LIST:
                Packet_RankList ( bitStream );
                return true;
        }
    }

    return false;
}
