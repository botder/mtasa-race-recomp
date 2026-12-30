#include "StdInc.h"

CClientCamera::CClientCamera ( CClientManager* pManager )
{
    m_pManager = pManager;
    m_pPlayerManager = pManager->GetPlayerManager ();
    m_pFocusedPlayer = NULL;
    m_pFocusedEntity = NULL;
    m_pFocusedGameEntity = NULL;
    m_bInvalidated = false;
    m_bStreamable = true;
    m_fYaw = 0;
    m_fPitch = 0;
    m_vecDirection.fX = 1.0f;
    m_vecDirection.fZ = 0;
    m_fDistance = 120.0f;
}


int CClientCamera::GetType ( void )
{
    return CCLIENTCAMERA;
}


void CClientCamera::SetView ( CVector* pvecSource, CVector* pvecFront )
{
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        CCam* pCam = pCamera->GetCam ( pCamera->GetActiveCam () );
        CVector* pvecCamSource = pCam->GetSource ();
        CVector* pvecCamFront = pCam->GetFront ();

        if ( pvecSource )
        {
            *pvecCamSource = *pvecSource;
        }

        if ( pvecFront )
        {
            *pvecCamFront = *pvecFront;
        }

        m_fYaw = asinf ( m_vecDirection.fX ) * 4.0f;
    }
}


void CClientCamera::GetView ( CVector& vecSource, CVector& vecFront )
{
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        CCam* pCam = pCamera->GetCam ( pCamera->GetActiveCam () );
        vecSource = *pCam->GetSource ();
        vecFront = *pCam->GetFront ();
    }
}


void CClientCamera::SetFocus ( CVector* pvecTarget, bool bSmooth )
{
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        int iCamSwitchStyle = 2;
        if ( bSmooth )
        {
            iCamSwitchStyle = 1;
        }

        pCamera->TakeControl ( pvecTarget, iCamSwitchStyle );
        m_bFixed = true;
        m_bUnknown30 = true;
    }
}


void CClientCamera::UnreferenceEntity ( CClientEntity* pEntity )
{
    if ( m_pFocusedEntity == pEntity )
    {
        g_pGame->GetCamera ()->RestoreWithJumpCut ();
        g_pMultiplayer->SetCenterOfWorld ( NULL, NULL, 0 );

        m_pFocusedEntity = NULL;
        m_pFocusedGameEntity = NULL;
        m_bInvalidated = false;
    }
}


void CClientCamera::InvalidateEntity ( CClientEntity* pEntity )
{
    if ( !m_bInvalidated && m_pFocusedEntity && m_pFocusedEntity == pEntity )
    {
        g_pGame->GetCamera ()->RestoreWithJumpCut ();
        g_pMultiplayer->SetCenterOfWorld ( NULL, NULL, 0 );
        m_bInvalidated = true;
    }
}


void CClientCamera::AddYaw ( float fYaw )
{
    m_fYaw += fYaw;
    m_vecDirection.fX = sinf ( m_fYaw * 0.5f );
    m_vecDirection.fY = cosf ( m_fYaw * 0.5f );
}


void CClientCamera::AddPitch ( float fPitch )
{
    m_fPitch += fPitch;
    if ( m_fPitch > 2.0f )
    {
        m_fPitch = 2.0f;
    }

    if ( m_fPitch < -3.0f )
    {
        m_fPitch = -3.0f;
    }

    m_vecDirection.fZ = m_fPitch;
}


void CClientCamera::Move ( void )
{
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        CCam* pCam = pCamera->GetCam ( pCamera->GetActiveCam () );
        CVector* pvecSource = pCam->GetSource ();
        CVector* pvecFront = pCam->GetFront ();

        pvecSource->fX += m_vecDirection.fX * m_fSpeed;
        pvecSource->fY += m_vecDirection.fY * m_fSpeed;
        pvecSource->fZ += m_vecDirection.fZ * m_fSpeed;
        pvecFront->fX = pvecSource->fX + m_vecDirection.fX * ( m_fDistance + m_fSpeed );
        pvecFront->fY = pvecSource->fY + m_vecDirection.fY * ( m_fDistance + m_fSpeed );
        pvecFront->fZ = pvecSource->fZ + m_vecDirection.fZ * ( m_fDistance + m_fSpeed );
    }
}


CClientCamera::~CClientCamera ( void )
{
    if ( g_pGame->GetSystemState () == 9 )
    {
        g_pGame->GetCamera ()->RestoreWithJumpCut ();
        g_pMultiplayer->SetCenterOfWorld ( NULL, NULL, 0 );
    }
}


void CClientCamera::GetPosition ( CVector& vecPosition )
{
    CMatrix matCamera;
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        pCamera->GetMatrix ( &matCamera );
    }

    vecPosition = matCamera.vPos;
}


float CClientCamera::GetCameraRotation ( void )
{
    CVector vecRotation;
    GetRotation ( vecRotation );
    return vecRotation.fZ * 57.295776f;
}


void CClientCamera::SetFocusToLocalPlayer ( void )
{
    g_pGame->GetCamera ()->RestoreWithJumpCut ();
    g_pMultiplayer->SetCenterOfWorld ( NULL, NULL, 0 );

    m_pFocusedPlayer = NULL;
    m_pFocusedEntity = NULL;
    m_pFocusedGameEntity = NULL;
    m_bFixed = false;
}


void CClientCamera::SetFocus ( CClientEntity* pEntity, int iMode, bool bSmooth )
{
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        if ( pEntity )
        {
            CEntity* pGameEntity = NULL;
            switch ( pEntity->GetType () )
            {
                case CCLIENTPLAYERMODEL:
                {
                    m_bStreamable = true;
                    pGameEntity = static_cast < CClientPlayerModel* > ( pEntity )->GetGamePlayer ();
                    break;
                }

                case CCLIENTVEHICLE:
                {
                    CClientVehicle* pVehicle = static_cast < CClientVehicle* > ( pEntity );
                    m_bStreamable = pVehicle->m_bStreamable;
                    pGameEntity = pVehicle->GetGameVehicle ();
                    break;
                }

                default:
                    return;
            }

            if ( pGameEntity )
            {
                int iCamSwitchStyle = 2;
                if ( bSmooth )
                {
                    iCamSwitchStyle = 1;
                }

                pCamera->TakeControl ( pGameEntity, iMode, iCamSwitchStyle );
                m_pFocusedEntity = pEntity;
                m_pFocusedGameEntity = pGameEntity;
                m_pFocusedPlayer = NULL;
            }
        }
        else
        {
            SetFocusToLocalPlayer ();
        }
    }
}


void CClientCamera::SetFocus ( CClientPlayer* pPlayer, int iMode, bool bSmooth )
{
    if ( pPlayer != NULL )
    {
        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                SetFocus ( pVehicle, iMode, bSmooth );
            }
            else
            {
                SetFocus ( pModel, iMode, bSmooth );
            }
        }
    }
    else
    {
        SetFocus ( static_cast < CClientEntity* > ( NULL ), iMode, bSmooth );
    }

    m_pFocusedPlayer = pPlayer;
}


void CClientCamera::RestoreEntity ( CClientEntity* pEntity )
{
    if ( m_bInvalidated && m_pFocusedEntity && m_pFocusedEntity == pEntity )
    {
        SetFocus ( pEntity, 3, false );
        m_bInvalidated = false;
    }
}


void CClientCamera::DoPulse ( void )
{
    if ( !m_bInvalidated )
    {
#ifndef MTA_MAP_EDITOR
        // The player may have got a model or vehicle by now
        if ( m_pFocusedPlayer && !m_pFocusedEntity )
        {
            SetFocus ( m_pFocusedPlayer, 3, false );
        }
#endif

        if ( m_pFocusedGameEntity )
        {
            float fRotation = 0;
            if ( m_pFocusedEntity && m_pFocusedEntity->GetType () == CCLIENTVEHICLE )
            {
                CVector vecRotation;
                static_cast < CClientVehicle* > ( m_pFocusedEntity )->GetRotationRadians ( vecRotation );
                fRotation = vecRotation.fZ * 0.01745328f;
            }

            g_pMultiplayer->SetCenterOfWorld ( NULL, m_pFocusedGameEntity->GetPosition (), fRotation );
        }
    }
}


void CClientCamera::GetRotation ( CVector& vecRotation )
{
    CMatrix matCamera;
    CCamera* pCamera = g_pGame->GetCamera ();
    if ( pCamera )
    {
        pCamera->GetMatrix ( &matCamera );
    }

    g_pMultiplayer->ConvertMatrixToEulerAngles ( matCamera, vecRotation.fX, vecRotation.fY, vecRotation.fZ );
}
