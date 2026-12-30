#include "StdInc.h"

static float g_fPitchSpeed = 0;
static float g_fYawSpeed = 0;
static float g_fMoveSpeed = 0;

CEditorCamera::CEditorCamera ( CClientManager* pManager )
{
    m_pManager = pManager;
    m_bEnabled = true;
    m_pPlacing = NULL;
    m_iUnknown0C = 0;
    m_iCenterX = g_pCore->GetGraphics ()->GetViewportWidth () / 2;
    m_iCenterY = g_pCore->GetGraphics ()->GetViewportHeight () / 2;
    m_bForward = false;
    m_bLeft = false;
    m_bBackward = false;
    m_bRight = false;
    m_bUp = false;
    m_bDown = false;
    m_bFast = false;
    m_iMouseX = 0;
    m_iMouseY = 0;
    m_vecPosition.fX = 0;
    m_vecPosition.fY = 0;
    m_vecPosition.fZ = 0;
    m_pSelected = NULL;
    m_bLocked = false;
    m_bTabReleased = true;
    m_bShowTarget = true;
}


CEditorCamera::~CEditorCamera ( void )
{
}


bool CEditorCamera::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_bEnabled && ( uMsg == WM_KEYDOWN || uMsg == WM_KEYUP || uMsg == WM_MOUSEMOVE ) )
    {
        bool bDown = false;
        if ( uMsg == WM_KEYDOWN )
        {
            bDown = true;
        }

        CMenu* pMenu = g_pEditor->GetMenu ();
        CMenu* pEditMenu = g_pEditor->GetRaceEditor ()->GetElementEdit ()->GetMenu ();

        // The keys belong to the menus while text is entered
        if ( ( !pMenu->IsVisible () || !pMenu->IsTextInput () ) && ( !pEditMenu->IsVisible () || !pEditMenu->IsTextInput () ) )
        {
            switch ( uMsg )
            {
                case WM_KEYDOWN:
                case WM_KEYUP:
                {
                    switch ( wParam )
                    {
                        case 'W':
                            m_bForward = bDown;
                            return true;

                        case 'S':
                            m_bBackward = bDown;
                            return true;

                        case 'A':
                            m_bLeft = bDown;
                            return true;

                        case 'D':
                            m_bRight = bDown;
                            return true;

                        case VK_PRIOR:
                            m_bUp = bDown;
                            return true;

                        case VK_NEXT:
                            m_bDown = bDown;
                            return true;

                        case VK_SHIFT:
                            m_bFast = bDown;
                            return false;

                        case VK_TAB:
                        {
                            if ( bDown )
                            {
                                if ( m_bTabReleased )
                                {
                                    m_bShowTarget = !m_bShowTarget;
                                    m_bTabReleased = false;
                                }
                            }
                            else
                            {
                                m_bTabReleased = true;
                            }

                            return false;
                        }
                    }

                    break;
                }
            }
        }

        if ( uMsg == WM_MOUSEMOVE )
        {
            m_iMouseX += LOWORD ( lParam ) - m_iCenterX;
            m_iMouseY += HIWORD ( lParam ) - m_iCenterY;
            return true;
        }
    }

    return false;
}


void CEditorCamera::SetLocked ( bool bLocked )
{
    m_bLocked = bLocked;
}


void CEditorCamera::SetEnabled ( bool bEnabled )
{
    m_bEnabled = bEnabled;

    if ( bEnabled )
    {
        CClientPlayer* pPlayer = g_pEditor->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
        if ( m_vecPosition.fX == 0 && m_vecPosition.fY == 0 && m_vecPosition.fZ == 0 )
        {
            CVector vecPosition;
            pPlayer->GetModel ()->GetPosition ( vecPosition );
            g_pEditor->GetManager ()->GetCamera ()->SetFocus ( pPlayer, 15, false );
            g_pEditor->GetManager ()->GetCamera ()->SetFocus ( &vecPosition, false );
        }
        else
        {
            g_pEditor->GetManager ()->GetCamera ()->SetFocus ( pPlayer, 15, false );
            g_pEditor->GetManager ()->GetCamera ()->SetFocus ( &m_vecPosition, false );
        }

        g_pEditor->GetManager ()->GetCamera ()->SetView ( &m_vecPosition, &m_vecLookAt );
    }
    else
    {
        g_pEditor->GetManager ()->GetCamera ()->GetView ( m_vecPosition, m_vecLookAt );
        g_pEditor->GetManager ()->GetCamera ()->SetFocusToLocalPlayer ();
    }
}


CEditorElement* CEditorCamera::GetPlacing ( void )
{
    return m_pPlacing;
}


void CEditorCamera::SetPlacing ( CEditorElement* pElement )
{
    m_pPlacing = pElement;
}


CEditorElement* CEditorCamera::GetSelected ( void )
{
    return m_pSelected;
}


void CEditorCamera::SetSelected ( CEditorElement* pElement )
{
    m_pSelected = pElement;
}


CVector* CEditorCamera::GetTarget ( void )
{
    return &m_vecTarget;
}


void CEditorCamera::Move ( void )
{
    if ( m_iMouseX != 0 || m_iMouseY != 0 )
    {
        g_pEditor->GetManager ()->GetCamera ()->AddYaw ( m_iMouseX * ( 1.0f / 150.0f ) );
        g_pEditor->GetManager ()->GetCamera ()->AddPitch ( -( m_iMouseY * ( 1.0f / 150.0f ) ) );
        m_iMouseX = 0;
        m_iMouseY = 0;
    }

    float fMaxSpeed = 1.0f;
    if ( m_bFast )
    {
        fMaxSpeed = 3.0f;
    }

    if ( m_bForward )
    {
        if ( g_fMoveSpeed < 0 )
        {
            g_fMoveSpeed = 0;
        }

        if ( fMaxSpeed * 2.0f > g_fMoveSpeed )
        {
            g_fMoveSpeed += 0.1f;
        }
        else
        {
            g_fMoveSpeed -= 0.1f;
        }
    }

    if ( m_bBackward )
    {
        if ( g_fMoveSpeed > 0 )
        {
            g_fMoveSpeed = 0;
        }

        if ( g_fMoveSpeed > fMaxSpeed * -2.0f )
        {
            g_fMoveSpeed -= 0.1f;
        }
        else
        {
            g_fMoveSpeed += 0.1f;
        }
    }

    if ( !m_bBackward && !m_bForward )
    {
        if ( g_fMoveSpeed < 0 )
        {
            g_fMoveSpeed += 0.1f;
        }
        else if ( g_fMoveSpeed > 0 )
        {
            g_fMoveSpeed -= 0.1f;
        }

        if ( g_fMoveSpeed < 0.1f && g_fMoveSpeed > -0.1f )
        {
            g_fMoveSpeed = 0;
        }
    }

    g_pEditor->GetManager ()->GetCamera ()->SetSpeed ( g_fMoveSpeed );

    if ( m_bRight )
    {
        if ( g_fYawSpeed < 0 )
        {
            g_fYawSpeed = 0;
        }

        if ( g_fYawSpeed < 0.14f )
        {
            g_fYawSpeed += 0.007f;
        }
        else
        {
            g_fYawSpeed = 0.14f;
        }
    }

    if ( m_bLeft )
    {
        if ( g_fYawSpeed > 0 )
        {
            g_fYawSpeed = 0;
        }

        if ( g_fYawSpeed > -0.14f )
        {
            g_fYawSpeed -= 0.007f;
        }
        else
        {
            g_fYawSpeed = -0.14f;
        }
    }

    if ( !m_bRight && !m_bLeft )
    {
        if ( g_fYawSpeed < 0 )
        {
            g_fYawSpeed += 0.007f;
        }
        else if ( g_fYawSpeed > 0 )
        {
            g_fYawSpeed -= 0.007f;
        }

        if ( g_fYawSpeed < 0.007f && g_fYawSpeed > -0.007f )
        {
            g_fYawSpeed = 0;
        }
    }

    g_pEditor->GetManager ()->GetCamera ()->AddYaw ( g_fYawSpeed );

    if ( m_bUp )
    {
        if ( g_fPitchSpeed < 0 )
        {
            g_fPitchSpeed = 0;
        }

        if ( g_fPitchSpeed < 0.045f )
        {
            g_fPitchSpeed += 0.0022500001f;
        }
        else
        {
            g_fPitchSpeed = 0.045f;
        }
    }

    if ( m_bDown )
    {
        if ( g_fPitchSpeed > 0 )
        {
            g_fPitchSpeed = 0;
        }

        if ( g_fPitchSpeed > -0.045f )
        {
            g_fPitchSpeed -= 0.0022500001f;
        }
        else
        {
            g_fPitchSpeed = -0.045f;
        }
    }

    if ( !m_bUp && !m_bDown )
    {
        if ( g_fPitchSpeed < 0 )
        {
            g_fPitchSpeed += 0.0022500001f;
        }
        else if ( g_fPitchSpeed > 0 )
        {
            g_fPitchSpeed -= 0.0022500001f;
        }

        if ( g_fPitchSpeed < 0.0022500001f && g_fPitchSpeed > -0.0022500001f )
        {
            g_fPitchSpeed = 0;
        }
    }

    g_pEditor->GetManager ()->GetCamera ()->AddPitch ( g_fPitchSpeed );

    g_pEditor->GetManager ()->GetCamera ()->Move ();
}


void CEditorCamera::UpdateTarget ( void )
{
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        CCam* pCam = pCamera->GetCam ( pCamera->GetActiveCam () );
        if ( pCam )
        {
            CVector* pvecSource = pCam->GetSource ();
            CVector* pvecFront = pCam->GetFront ();

            CVector vecRotation;
            m_pManager->GetCamera ()->GetRotation ( vecRotation );
            g_pMultiplayer->SetCenterOfWorld ( NULL, pvecSource, 3.1415927f - vecRotation.fZ );

            CColPoint* pColPoint = NULL;
            bool bIsWater = false;
            CWorld* pWorld = g_pGame->GetWorld ();
            CEntity* pHit = NULL;

            // The element that is being placed must not be hit
            if ( m_pPlacing )
            {
                CClientEntity* pEntity = m_pPlacing->GetEntity ();
                if ( pEntity )
                {
                    switch ( pEntity->GetType () )
                    {
                        case CCLIENTOBJECT:
                            pWorld->IgnoreEntity ( static_cast < CClientObject* > ( pEntity )->GetGameObject () );
                            break;

                        case CCLIENTCIVILIAN:
                            pWorld->IgnoreEntity ( static_cast < CClientCivilian* > ( pEntity )->GetGameCivilian () );
                            break;
                    }
                }
            }

            CVector vecWater;
            bool bWater = pWorld->TestLineAgainstWater ( pvecSource, pvecFront, &vecWater );

            bool bHit;
            if ( m_pPlacing && m_pPlacing->GetEntity () && m_pPlacing->GetEntity ()->GetType () == CCLIENTCIVILIAN )
            {
                bHit = pWorld->ProcessLineOfSight ( pvecSource, pvecFront, &pColPoint, &pHit, true, true, false, true, true, true, false, true );
            }
            else
            {
                bHit = pWorld->ProcessLineOfSight ( pvecSource, pvecFront, &pColPoint, &pHit, true, true, true, true, true, true, false, true );
            }

            if ( bWater && !( bHit && pColPoint->GetPosition ()->fZ >= vecWater.fZ ) )
            {
                m_vecTarget = vecWater;
                g_pGame->GetWorld ()->GetWaterLevel ( &m_vecTarget, &m_vecTarget.fZ, true, NULL );
                bIsWater = true;
            }
            else if ( bHit )
            {
                m_vecTarget = *pColPoint->GetPosition ();
            }
            else
            {
                m_vecTarget = CVector ( 0, 0, 0 );
            }

            if ( m_pPlacing )
            {
                pWorld->IgnoreEntity ( NULL );
            }

            CRegisteredCorona* pCorona = g_pGame->GetCoronas ()->CreateCorona ( 0x783, &m_vecTarget );
            if ( pCorona )
            {
                if ( m_bShowTarget && !g_pEditor->GetCheckpointOrder ()->IsActive () )
                {
                    pCorona->SetSize ( 1.0f );
                    pCorona->SetRange ( 200.0f );
                    if ( bIsWater )
                    {
                        pCorona->SetColor ( 0x40, 0x40, 0xFF, 0xFF );
                        pCorona->SetTexture ( 1 );
                    }
                    else
                    {
                        pCorona->SetColor ( 0xFF, 0x80, 0x40, 0xFF );
                        pCorona->SetTexture ( 1 );
                    }
                }
                else
                {
                    pCorona->SetPosition ( &CVector ( 0, 0, 0 ) );
                }
            }

            if ( bHit && pHit )
            {
                m_pSelected = g_pEditor->GetRaceEditor ()->GetData ()->Find ( pHit );
            }
            else
            {
                m_pSelected = NULL;
            }

            if ( m_pPlacing )
            {
                if ( !( m_vecTarget.fX == 0 && m_vecTarget.fY == 0 && m_vecTarget.fZ == 0 ) )
                {
                    CVector vecPosition = m_vecTarget;
                    if ( m_pPlacing->GetType () == ELEMENT_OBJECT || m_pPlacing->GetType () == ELEMENT_SPAWNPOINT || m_pPlacing->GetType () == 5 )
                    {
                        CClientEntity* pEntity = m_pPlacing->GetEntity ();
                        if ( pEntity )
                        {
                            if ( pEntity->GetType () == CCLIENTOBJECT )
                            {
                                vecPosition.fZ += static_cast < CClientObject* > ( pEntity )->GetDistanceFromCentreOfMassToBaseOfModel ();
                            }
                            else if ( pEntity->GetType () == CCLIENTVEHICLE )
                            {
                                vecPosition.fZ += static_cast < CClientVehicle* > ( pEntity )->GetDistanceFromCentreOfMassToBaseOfModel ();
                            }
                            else if ( pEntity->GetType () == CCLIENTCIVILIAN )
                            {
                                vecPosition.fZ += static_cast < CClientCivilian* > ( pEntity )->GetDistanceFromCentreOfMassToBaseOfModel ();
                            }
                        }
                    }
                    else if ( m_pPlacing->GetType () == ELEMENT_PICKUP )
                    {
                        vecPosition.fZ += 1.5;
                    }
                    else if ( m_pPlacing->GetType () == ELEMENT_CHECKPOINT )
                    {
                        CClientCheckpoint* pCheckpoint = static_cast < CClientCheckpoint* > ( m_pPlacing->GetEntity () );
                        if ( pCheckpoint && pCheckpoint->GetCheckpointType () == 1 )
                        {
                            vecPosition.fZ += pCheckpoint->GetSize () * 1.05;
                        }
                    }

                    m_pPlacing->SetPosition ( vecPosition );
                }
                else if ( !m_iUnknown0C )
                {
                    m_pPlacing->SetPosition ( *pvecFront );
                }
            }

            if ( pColPoint )
            {
                pColPoint->Destroy ();
            }
        }
    }
}


void CEditorCamera::DoPulse ( void )
{
    if ( m_bEnabled )
    {
        if ( !m_bLocked )
        {
            Move ();
        }

        UpdateTarget ();
    }
}


void CEditorCamera::Render ( void )
{
}
