#include "StdInc.h"

#define COLOR_ARGB(a,r,g,b) \
    ( ( ( ( a ) & 0xFF ) << 24 ) | ( ( ( r ) & 0xFF ) << 16 ) | ( ( ( g ) & 0xFF ) << 8 ) | ( ( b ) & 0xFF ) )


CRaceTester::CRaceTester ( CClientManager* pManager, CEditorData* pData, CMenu* pMenu )
{
    m_pManager = pManager;
    m_pData = pData;
    m_pMenu = pMenu;

    m_pCheckpoints = new CTestCheckpoints ( pManager, pData );
    m_pObjects = new CTestObjects ( pManager, pData );
    m_pPickups = new CTestPickups ( pManager, pData );

    m_bTesting = false;
    m_BrokenSince = 0;
    m_szError [ 0 ] = 0;
    m_iUnknown5C = 0;
    m_bCanRestart = false;
    m_bNearest = false;
    m_bFromSpawnpoint = false;
    m_bStartingFromSpawnpoint = false;
    m_usVehicleID = 0;
    m_ucWeather = 0;
    m_ucMinute = 0;
    m_ucHour = 12;
}


CRaceTester::~CRaceTester ( void )
{
    if ( m_pPickups )
    {
        delete m_pPickups;
    }

    if ( m_pObjects )
    {
        delete m_pObjects;
    }

    if ( m_pCheckpoints )
    {
        delete m_pCheckpoints;
    }
}


void CRaceTester::Stop ( void )
{
    if ( m_bTesting )
    {
        m_pData->SetIcons ( true );
        m_pData->SetVisible ( true, ELEMENT_SPAWNPOINT );

        g_pMultiplayer->DisableHeatHazeEffect ( true );
        g_pMultiplayer->DisableZoneNames ( true );
        g_pMultiplayer->DisableBirds ( true );
        g_pMultiplayer->DisableClouds ( true );

        SetWeather ( 0 );
        m_bTesting = false;
        m_BrokenSince = 0;

        CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
        if ( pPlayer )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            if ( pModel )
            {
                pModel->SetHealth ( 100.0f, false );

                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                if ( pVehicle )
                {
                    delete pVehicle;
                }
            }
        }

        g_pEditor->GetRaceEditor ()->GetCamera ()->SetEnabled ( true );
        m_pPickups->Reset ();
        m_pObjects->Reset ();
        m_pCheckpoints->Reset ();
        m_pData->SetVisible ( true );

        m_pMenu->SetVisible ( true );
        m_pMenu->Back ();
        m_pMenu->SetPage ( g_pEditor->GetTestRacePage () );
        g_pGame->GetHud ()->Disable ( true );
    }
}


void CRaceTester::Reset ( void )
{
    Stop ();
    m_bCanRestart = false;
}


void CRaceTester::DoPulse ( void )
{
    if ( m_bTesting )
    {
        m_pCheckpoints->DoPulse ();
        m_pObjects->DoPulse ();
        m_pPickups->DoPulse ();

        g_pGame->GetWeather ()->ForceWeatherNow ( m_pData->GetWeather () );
        g_pGame->GetStats ()->SetStatValue ( 230, 1000.0f );
        g_pGame->GetStats ()->SetStatValue ( 229, 1000.0f );
        g_pGame->GetStats ()->SetStatValue ( 223, 1000.0f );
        g_pGame->GetStats ()->SetStatValue ( 160, 1000.0f );

        float fWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
        float fHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );

        CClientPlayer* pPlayer = g_pEditor->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
        CHud* pHud = g_pGame->GetHud ();
        if ( pPlayer )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            if ( pModel )
            {
                CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
                if ( pVehicle )
                {
                    CVector vecMoveSpeed;
                    pVehicle->GetMoveSpeed ( vecMoveSpeed );
                    float fSpeed = sqrtf ( vecMoveSpeed.fX * vecMoveSpeed.fX + vecMoveSpeed.fY * vecMoveSpeed.fY + vecMoveSpeed.fZ * vecMoveSpeed.fZ );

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
                    float fLeft = fWidth * 0.8528125f;

                    pHud->DrawBarChart ( fLeft, fHeight * 0.1083333f, iBarWidth, iBarHeight, ( pVehicle->GetHealth () - 250.0f ) * 0.13333334f,
                                         COLOR_ARGB ( 255, 0, static_cast < int > ( iGreen * 0.65f ), static_cast < int > ( iRed * 0.65f ) ), 0 );
                    pHud->DrawBarChart ( fLeft, fHeight * 0.1383333f, iBarWidth, iBarHeight, fSpeed * 76.92308f, 0xFFB41D19, 0 );
                }
            }
        }
    }
    else
    {
        g_pGame->GetWeather ()->ForceWeatherNow ( m_ucWeather );
        g_pGame->GetClock ()->Set ( m_ucHour, m_ucMinute );
    }

    CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
    if ( pPlayer )
    {
        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                if ( pVehicle->GetVehicleType () == CLIENTVEHICLE_BOAT )
                {
                    if ( pVehicle->IsEngineBroken () )
                    {
                        if ( m_BrokenSince == 0 )
                        {
                            m_BrokenSince = clock ();
                        }
                    }
                    else
                    {
                        m_BrokenSince = 0;
                    }

                    if ( pModel->GetGamePlayer ()->GetHealth () < 1.0f || ( m_BrokenSince != 0 && m_BrokenSince < clock () - 5000 ) )
                    {
                        Stop ();
                    }
                }
                else
                {
                    if ( pModel->GetGamePlayer ()->GetHealth () < 1.0f || pVehicle->IsInWater () )
                    {
                        Stop ();
                    }
                }
            }
        }
    }
}


bool CRaceTester::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_bTesting && uMsg == WM_KEYDOWN && wParam == VK_ESCAPE )
    {
        Stop ();
        return true;
    }

    return false;
}


bool CRaceTester::Start ( const CVector& vecPosition, int iRotation, unsigned long ulVehicleID, bool bNearest )
{
    if ( !m_bTesting )
    {
        g_pMultiplayer->DisableZoneNames ( false );
        g_pMultiplayer->DisableBirds ( false );
        g_pMultiplayer->DisableClouds ( false );
        m_pData->SetIcons ( false );

        if ( ulVehicleID == 0 )
        {
            ulVehicleID = m_pData->GetVehicle ();
            if ( ulVehicleID == 0 )
            {
                return false;
            }
        }

        m_vecPosition = vecPosition;
        m_iRotation = iRotation;
        m_ulVehicleID = ulVehicleID;
        m_bNearest = bNearest;
        m_bCanRestart = true;
        if ( !m_bStartingFromSpawnpoint )
        {
            m_bFromSpawnpoint = false;
        }
        m_bStartingFromSpawnpoint = false;
        m_bTesting = true;
        m_BrokenSince = 0;

        g_pEditor->GetRaceEditor ()->GetElementEdit ()->Deselect ( false );
        m_pMenu->SetVisible ( false );
        g_pGame->GetHud ()->Disable ( false );
        m_pData->SetVisible ( false );

        g_pGame->GetCoronas ()->CreateCorona ( 1923, &CVector () );
        m_pData->SetVisible ( true, ELEMENT_SPAWNPOINT );

        if ( bNearest )
        {
            unsigned int uiIndex = 0;
            CVector vecStart = vecPosition;
            g_pEditor->GetRaceEditor ()->GetData ()->FindNearest ( vecStart, NULL, ELEMENT_CHECKPOINT, &uiIndex );
            m_pCheckpoints->Start ( uiIndex );
        }
        else
        {
            m_pCheckpoints->Start ( 0 );
        }

        m_pObjects->Start ();
        m_pPickups->Start ();

        g_pEditor->GetRaceEditor ()->GetCamera ()->SetEnabled ( false );
        m_pManager->GetCamera ()->SetFocusToLocalPlayer ();
        g_pGame->GetClock ()->Set ( m_pData->GetHour (), m_pData->GetMinute () );

        CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
        if ( pPlayer )
        {
            CClientPlayerModel* pModel = pPlayer->GetModel ();
            if ( pModel )
            {
                pModel->SetPosition ( vecPosition );
                pModel->GetGamePlayer ()->SetIsStanding ( true );
                pModel->SetHealth ( 100.0f, false );

                CClientVehicle* pOldVehicle = pModel->GetOccupiedVehicle ();
                if ( pOldVehicle )
                {
                    delete pOldVehicle;
                }

                CClientVehicle* pVehicle = m_pManager->GetVehicleManager ()->Create ( static_cast < unsigned short > ( ulVehicleID ), 0xFFFFFFFF );
                if ( pVehicle )
                {
                    pVehicle->SetStreamable ( false );
                    pVehicle->SetCanBeTargettedByHeatSeekingMissiles ( false );
                    pVehicle->SetCanShootPetrolTank ( false );
                    pVehicle->SetRotationDegrees ( CVector ( 0, 0, static_cast < float > ( iRotation ) ) );

                    CVector vecVehicle = vecPosition;
                    vecVehicle.fZ += pVehicle->GetDistanceFromCentreOfMassToBaseOfModel ();
                    pModel->WarpIntoVehicle ( pVehicle, 0 );
                    pVehicle->SetPosition ( vecVehicle );

                    g_pEditor->GetMessageBox ()->Show ( "Testing race. Press Escape to stop testing.", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
                    g_pEditor->GetManager ()->GetCamera ()->SetFocus ( pVehicle, 3, false );
                    g_pEditor->GetManager ()->GetCamera ()->SetFocusToLocalPlayer ();
                    return true;
                }
            }
        }
    }

    Stop ();
    sprintf ( m_szError, "already testing" );
    return false;
}


bool CRaceTester::Start ( unsigned short usVehicleID )
{
    if ( !m_bTesting )
    {
        m_bFromSpawnpoint = true;
        m_usVehicleID = usVehicleID;
        m_bStartingFromSpawnpoint = true;
        g_pMultiplayer->DisableHeatHazeEffect ( 0 );
        unsigned int uiCount = m_pData->CountSpawnpoints ();
        int iCount = uiCount;
        int iRandom = 0;
        int iIndex = 0;
        if ( iCount > 1 )
        {
            srand ( time ( NULL ) );
            iRandom = rand () % ( iCount - 1 );
        }

        list < CEditorElement* > ::iterator iter;
        CEditorElement* pElement = m_pData->First ( iter );
        while ( pElement )
        {
            if ( pElement->GetType () == ELEMENT_SPAWNPOINT )
            {
                if ( iIndex == iRandom )
                {
                    CEditorSpawnpoint* pSpawnpoint = static_cast < CEditorSpawnpoint* > ( pElement );
                    CVector vecPosition;
                    pSpawnpoint->GetPosition ( vecPosition );
                    int iRotation = pSpawnpoint->GetRotationDegrees ();
                    unsigned long ulVehicleID = pSpawnpoint->GetVehicle ();
                    if ( usVehicleID )
                    {
                        ulVehicleID = usVehicleID;
                    }

                    return Start ( vecPosition, iRotation, ulVehicleID, false );
                }

                iIndex++;
            }

            pElement = m_pData->Next ( iter );
        }

        strcpy ( m_szError, "no spawnpoints defined" );
        return false;
    }

    strcpy ( m_szError, "already testing" );
    return false;
}


bool CRaceTester::Restart ( void )
{
    if ( m_bCanRestart )
    {
        if ( !m_bFromSpawnpoint )
        {
            return Start ( m_vecPosition, m_iRotation, m_ulVehicleID, m_bNearest );
        }

        return Start ( m_usVehicleID );
    }

    return false;
}


bool CRaceTester::CanRestart ( void )
{
    return m_bCanRestart;
}


bool CRaceTester::IsTesting ( void )
{
    return m_bTesting;
}


void CRaceTester::SetWeather ( unsigned char ucWeather )
{
    m_ucWeather = ucWeather;
}
