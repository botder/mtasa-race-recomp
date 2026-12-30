#include "StdInc.h"

#ifndef WM_MOUSEWHEEL
#define WM_MOUSEWHEEL 0x020A
#endif

static bool bLeftButtonDown = false;
static bool bRightButtonDown = false;

// What multiplayer_sa.dll asks through this is unknown
static bool Unknown24Handler ( void )
{
    return true;
}


CRaceEditor::CRaceEditor ( CEditor* pEditor, CClientManager* pManager, CMenuManager* pMenuManager, CMenu* pMenu )
{
    m_pEditor = pEditor;
    m_pManager = pManager;
    m_pMenuManager = pMenuManager;
    m_pCheckpointManager = pManager->GetCheckpointManager ();
    m_pPlayerManager = pManager->GetPlayerManager ();
    m_pTextDisplayManager = pManager->GetTextDisplayManager ();

    m_pPickupManager = new CPickupManager ( m_pManager );
    m_pData = new CEditorData ( m_pManager, m_pPickupManager );
    m_pCamera = new CEditorCamera ( m_pManager );
    m_pElementEdit = new CElementEdit ( m_pManager, m_pMenuManager, pMenu );
    m_pTester = new CRaceTester ( m_pManager, m_pData, pMenu );

    m_bEnabled = false;
    m_bPlacing = false;
    m_sWheel = 0;
    m_vecOffset.fX = 0;
    m_vecOffset.fY = 0;
    m_vecOffset.fZ = -50.0f;

    g_pMultiplayer->SetExplosionHandler ( Unknown24Handler );
}


void CRaceEditor::Disable ( void )
{
    if ( m_bEnabled )
    {
        m_bEnabled = false;
        m_pCamera->SetEnabled ( false );

        CClientPlayer* pPlayer = g_pEditor->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
        CVector vecSource ( -2377.0f, -1636.0f, 700.0f );
        g_pEditor->GetManager ()->GetCamera ()->SetFocus ( pPlayer, 15, false );
        g_pEditor->GetManager ()->GetCamera ()->SetFocus ( &vecSource, false );
        g_pEditor->GetManager ()->GetCamera ()->SetView ( &vecSource, &CVector ( 0, 0, 720.0f ) );
    }
}


void CRaceEditor::Enable ( void )
{
    m_pCamera->SetEnabled ( true );
    m_bEnabled = true;
}


void CRaceEditor::Render ( void )
{
    m_pCamera->Render ();
}


void CRaceEditor::DoPulse ( void )
{
    bool bRight = false;
    bool bLeft = false;

    if ( GetAsyncKeyState ( VK_RBUTTON ) & 0x80000000 )
    {
        if ( !bRightButtonDown )
        {
            bRightButtonDown = true;
            bRight = true;
        }
        else
        {
            bRight = false;
        }
    }
    else
    {
        bRightButtonDown = false;
    }

    if ( GetAsyncKeyState ( VK_LBUTTON ) & 0x80000000 )
    {
        if ( !bLeftButtonDown )
        {
            bLeftButtonDown = true;
            bLeft = true;
        }
        else
        {
            bLeft = false;
        }
    }
    else
    {
        bLeftButtonDown = false;
    }

    m_pData->Draw ();
    m_pCamera->DoPulse ();
    m_pTester->DoPulse ();

    if ( !m_pTester->IsTesting () )
    {
        CVector vecSource;
        CVector vecFront;
        g_pEditor->GetManager ()->GetCamera ()->GetView ( vecSource, vecFront );
        CClientPlayer* pPlayer = g_pEditor->GetManager ()->GetPlayerManager ()->GetLocalPlayer ();
        vecSource.fZ += 200.0f;
        pPlayer->GetModel ()->SetPosition ( vecSource );
    }

    if ( m_bPlacing )
    {
        CEditorElement* pElement = m_pCamera->GetPlacing ();
        if ( pElement )
        {
            CVector vecRotation;
            pElement->GetRotation ( vecRotation );

            if ( m_sWheel != 0 )
            {
                vecRotation.fX += static_cast < float > ( m_sWheel / 120 ) * 0.1963495f;
                m_sWheel = 0;
            }

            pElement->SetRotation ( vecRotation );
        }

        if ( ( bRightButtonDown && bRight ) || ( bLeftButtonDown && bLeft ) )
        {
            m_bPlacing = false;

            CEditorElement* pPlaced = m_pCamera->GetPlacing ();
            if ( pPlaced )
            {
                m_pCamera->SetPlacing ( NULL );
                g_pEditor->GetManager ()->GetCamera ()->SetDistance ( 120.0f );
                m_pData->Add ( pPlaced );
                m_pElementEdit->Select ( pPlaced );
            }
        }
    }
    else if ( !m_pTester->IsTesting () && !g_pEditor->GetCheckpointOrder ()->IsActive () )
    {
        float fRadius = 0;
        CVector vecPosition;
        bool bMark = false;

        CEditorElement* pElement = m_pCamera->GetSelected ();
        if ( pElement )
        {
            if ( !bRight )
            {
                if ( !bLeft )
                {
                    pElement->GetPosition ( vecPosition );
                    if ( pElement->GetType () == ELEMENT_OBJECT )
                    {
                        CBoundingBox* pBoundingBox = static_cast < CClientObject* > ( pElement->GetEntity () )->GetBoundingBox ();
                        if ( pBoundingBox )
                        {
                            fRadius = pBoundingBox->fRadius;
                            vecPosition.fZ += fRadius;
                        }
                    }
                    else if ( pElement->GetType () == 5 )
                    {
                        fRadius = 1.5f;
                        vecPosition.fZ += 1.5f;
                    }

                    bMark = true;
                }
                else
                {
                    m_pElementEdit->Select ( pElement );
                }
            }
            else
            {
                if ( !bLeft )
                {
                    m_bPlacing = true;
                    m_pCamera->SetPlacing ( pElement );
                }

                m_pElementEdit->Select ( pElement );
            }
        }
        else
        {
            float fDistance;
            CVector* pvecTarget = m_pCamera->GetTarget ();
            CVector vecSource;
            CVector vecFront;
            m_pEditor->GetManager ()->GetCamera ()->GetView ( vecSource, vecFront );

            if ( pvecTarget->fX != 0 || pvecTarget->fY != 0 || pvecTarget->fZ != 0 )
            {
                CEditorData* pData = m_pData;
                pElement = pData->FindNearest ( *pvecTarget, &fDistance );
            }

            if ( !pElement )
            {
                CEditorData* pData = m_pData;
                pElement = pData->FindNearest ( vecSource, &fDistance );
                if ( pElement )
                {
                    fDistance *= 0.33333334f;
                }
            }

            if ( pElement )
            {
                switch ( pElement->GetType () )
                {
                    case ELEMENT_SPAWNPOINT:
                    {
                        if ( fDistance <= 3.0f )
                        {
                            if ( bRight || bLeft )
                            {
                                if ( !bLeft )
                                {
                                    m_pCamera->SetPlacing ( pElement );
                                    m_bPlacing = true;
                                }

                                m_pElementEdit->Select ( pElement );
                            }
                            else
                            {
                                pElement->GetPosition ( vecPosition );
                                vecPosition.fZ += 1.5f;
                                fRadius = 2.0f;
                                bMark = true;
                            }
                        }
                        break;
                    }

                    case ELEMENT_PICKUP:
                    {
                        if ( fDistance <= 5.0f )
                        {
                            if ( bRight || bLeft )
                            {
                                if ( !bLeft )
                                {
                                    m_pCamera->SetPlacing ( pElement );
                                    m_bPlacing = true;
                                }

                                m_pElementEdit->Select ( pElement );
                            }
                            else
                            {
                                pElement->GetPosition ( vecPosition );
                                vecPosition.fZ += 2.0f;
                                fRadius = 2.0f;
                                bMark = true;
                            }
                        }
                        break;
                    }

                    case ELEMENT_CHECKPOINT:
                    {
                        CClientCheckpoint* pCheckpoint = static_cast < CClientCheckpoint* > ( pElement->GetEntity () );
                        float fSize = pCheckpoint->GetSize ();
                        float fScale = 1.0f;
                        if ( pCheckpoint->GetCheckpointType () == 1 )
                        {
                            fScale = 2.0f;
                        }

                        if ( fDistance <= fScale * fSize )
                        {
                            if ( bRight || bLeft )
                            {
                                if ( !bLeft )
                                {
                                    m_pCamera->SetPlacing ( pElement );
                                    m_bPlacing = true;
                                }

                                m_pElementEdit->Select ( pElement );
                            }
                            else
                            {
                                pElement->GetPosition ( vecPosition );
                                vecPosition.fZ += 5.5f;
                                fRadius = 10.0f;
                                bMark = true;
                            }
                        }
                        break;
                    }
                }
            }
        }

        if ( bMark )
        {
            C3DMarker* pMarker = g_pGame->Get3DMarkers ()->CreateMarker ( 98765, 5, &vecPosition, fRadius * 0.5f, 0.2f );
            if ( pMarker )
            {
                pMarker->SetColor ( 0xFF );
            }
        }
    }

    m_pElementEdit->DoPulse ();
}


void CRaceEditor::PlaceNew ( CEditorElement* pElement )
{
    if ( pElement )
    {
        m_bPlacing = true;
        m_pCamera->SetPlacing ( pElement );
        g_pEditor->GetMenu ()->SetVisible ( false );
    }
}


void CRaceEditor::CancelPlacing ( void )
{
    if ( m_bPlacing )
    {
        m_bPlacing = false;
        g_pEditor->GetMenu ()->SetVisible ( true );

        CEditorElement* pElement = m_pCamera->GetPlacing ();
        if ( pElement )
        {
            m_pCamera->SetPlacing ( NULL );
            g_pEditor->GetManager ()->GetCamera ()->SetDistance ( 120.0f );

            CEditorCamera* pCamera = g_pEditor->GetRaceEditor ()->GetCamera ();
            if ( pCamera->GetSelected () == pElement )
            {
                pCamera->SetSelected ( NULL );
            }

            delete pElement;
        }
    }
}


bool CRaceEditor::ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    if ( m_pTester->ProcessMessage ( uMsg, wParam, lParam ) )
    {
        return true;
    }

    if ( m_pCamera->ProcessMessage ( uMsg, wParam, lParam ) )
    {
        return true;
    }

    if ( m_pElementEdit->ProcessMessage ( uMsg, wParam, lParam ) )
    {
        return true;
    }

    switch ( uMsg )
    {
        case WM_KEYDOWN:
        {
            switch ( wParam )
            {
                case VK_F1:
                {
                    g_pEditor->GetMessageBox ()->ShowAgain ();
                    return true;
                }

                case VK_ESCAPE:
                {
                    if ( m_bPlacing )
                    {
                        CancelPlacing ();
                        return true;
                    }
                    break;
                }
            }
        }

        case WM_MOUSEWHEEL:
        {
            if ( m_bPlacing )
            {
                m_sWheel += HIWORD ( wParam );
                return true;
            }
            break;
        }
    }

    return false;
}


CRaceEditor::~CRaceEditor ( void )
{
    if ( m_pTester )
    {
        delete m_pTester;
    }

    if ( m_pElementEdit )
    {
        delete m_pElementEdit;
    }

    if ( m_pCamera )
    {
        delete m_pCamera;
    }

    if ( m_pData )
    {
        delete m_pData;
    }

    if ( m_pPickupManager )
    {
        delete m_pPickupManager;
    }
}
