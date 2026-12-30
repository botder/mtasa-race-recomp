/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CSpectator.cpp
*  PURPOSE:     Spectator mode
*
*****************************************************************************/

#include "StdInc.h"

CSpectator::CSpectator ( CClientManager* pManager, CRanking* pRanking )
{
    m_pManager = pManager;
    m_pCamera = pManager->GetCamera ();
    m_pPlayerManager = pManager->GetPlayerManager ();
    m_pRanking = pRanking;
    m_iMode = 1;
    m_iLastMode = 1;
    m_bSpectating = false;
    m_bNobody = false;
    m_ulNextTime = 0;
    m_pTarget = NULL;

    m_pTextDisplay = pManager->GetTextDisplayManager ()->Create ( "" );
    m_pTextDisplay->SetColor ( 0xFFFF0000 );
    m_pTextDisplay->SetPosition ( CVector ( 0.5f, 0.92f, 0 ) );
    m_pTextDisplay->ApplyEffect ( new CClientTextDisplayBlinkEffect ( 1500, 128, 255 ) );
    m_pTextDisplay->SetFormat ( 1 );
    m_pTextDisplay->SetScale ( 2.0f );
}


bool CSpectator::CanSpectate ( CClientPlayer* pPlayer )
{
    if ( pPlayer && !pPlayer->IsLocalPlayer () && !pPlayer->IsDead () && !m_pRanking->HasFinished ( pPlayer ) )
    {
        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            return pModel->GetOccupiedVehicle () != NULL;
        }
    }

    return false;
}


void CSpectator::HideLocalPlayer ( void )
{
    CClientPlayer* pLocalPlayer = m_pManager->GetPlayerManager ()->GetLocalPlayer ();
    if ( pLocalPlayer )
    {
        CClientPlayerModel* pModel = pLocalPlayer->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                delete pVehicle;
            }

            pModel->SetHealth ( 100.0f );
            pModel->SetPosition ( CVector ( -2457.0f, -1636.0f, 700.0f ) );
            pModel->SetFrozen ( true );
        }
    }
}


void CSpectator::ShowWorld ( void )
{
    g_pGame->GetCoronas ()->DisableSunAndMoon ( false );
    g_pMultiplayer->DisableClouds ( false );
    g_pMultiplayer->DisableZoneNames ( false );
    g_pMultiplayer->DisableBirds ( false );
    g_pMultiplayer->ResetSky ();
}


void CSpectator::HideWorld ( void )
{
    g_pGame->GetCoronas ()->DisableSunAndMoon ( true );
    g_pMultiplayer->DisableClouds ( true );
    g_pMultiplayer->DisableZoneNames ( true );
    g_pMultiplayer->DisableBirds ( true );
    g_pMultiplayer->SetSkyColor ( 59, 122, 187, 59, 122, 187 );
}


void CSpectator::SetTarget ( CClientPlayer* pPlayer )
{
    CClientPlayer* pOldTarget = m_pTarget;
    m_pTarget = pPlayer;
    if ( pPlayer && ( pPlayer != pOldTarget || m_iMode != m_iLastMode ) )
    {
        ShowWorld ();

        char szText [ 128 ];
        const char* szNick = m_pTarget->GetNick ();
        if ( szNick )
        {
            sprintf ( szText, "Currently spectating %s (mode %u)", szNick, m_iMode );
        }
        else
        {
            sprintf ( szText, "Currently spectating <unknown> (mode %u)", m_iMode );
        }
        m_pTextDisplay->SetCaption ( szText );

        m_iLastMode = m_iMode;
        switch ( m_iMode )
        {
            case 1:
                m_pCamera->SetFocus ( pPlayer, 56, false );
                break;

            case 2:
                m_pCamera->SetFocus ( pPlayer, 14, false );
                break;

            case 3:
                m_pCamera->SetFocus ( pPlayer, 18, false );
                break;
        }

        g_pMultiplayer->HideRadar ( false );
    }
}


void CSpectator::SetMode ( int iMode )
{
    if ( m_bSpectating && !m_bNobody )
    {
        m_iMode = iMode;
        SetTarget ( m_pTarget );
    }
}


void CSpectator::Stop ( void )
{
    m_bSpectating = false;
    m_pTarget = NULL;
    m_pCamera->SetFocusToLocalPlayer ();
    g_pGame->GetHud ()->Disable ( false );
    ShowWorld ();
    g_pMultiplayer->HideRadar ( false );
    m_pTextDisplay->SetVisible ( false );
}


void CSpectator::SpectateNobody ( void )
{
    m_bNobody = true;
    m_pTextDisplay->SetCaption ( "Nobody to spectate!" );
    m_pTextDisplay->SetVisible ( true );

    m_pCamera->SetFocus ( m_pPlayerManager->GetLocalPlayer (), 15, false );
    m_pCamera->SetFocus ( &CVector ( -2377.0f, -1636.0f, 700.0f ), false );
    m_pCamera->SetView ( &CVector ( -2377.0f, -1636.0f, 700.0f ), &CVector ( 0, 0, 720.0f ) );
    HideWorld ();
    g_pMultiplayer->HideRadar ( true );
}


CSpectator::~CSpectator ( void )
{
    if ( g_pGame->GetSystemState () == 9 )
    {
        Stop ();
    }

    delete m_pTextDisplay;
}


CClientPlayer* CSpectator::FindNext ( CClientPlayer* pPlayer, CClientPlayer* pIgnore )
{
    CClientPlayer* pFirst = NULL;
    list < CClientPlayer* > ::const_iterator iter;
    if ( !m_pTarget )
    {
        iter = m_pPlayerManager->IterBegin ();
    }
    else
    {
        iter = m_pPlayerManager->IterGet ( pPlayer );
        iter++;
        if ( iter == m_pPlayerManager->IterEnd () )
        {
            iter = m_pPlayerManager->IterBegin ();
        }
    }

    CClientPlayer* pCurrent = *iter;
    while ( pCurrent != pFirst )
    {
        if ( !pFirst )
        {
            pFirst = pCurrent;
        }

        if ( !pIgnore || pIgnore != pCurrent )
        {
            if ( CanSpectate ( pCurrent ) )
            {
                return pCurrent;
            }
        }

        iter++;
        if ( iter == m_pPlayerManager->IterEnd () )
        {
            iter = m_pPlayerManager->IterBegin ();
        }
        pCurrent = *iter;
    }

    return NULL;
}


CClientPlayer* CSpectator::FindPrevious ( CClientPlayer* pPlayer, CClientPlayer* pIgnore )
{
    CClientPlayer* pFirst = NULL;
    list < CClientPlayer* > ::const_reverse_iterator iter;
    if ( !m_pTarget )
    {
        iter = m_pPlayerManager->IterReverseBegin ();
    }
    else
    {
        iter = m_pPlayerManager->IterGetReverse ( pPlayer );
        iter++;
        if ( iter == m_pPlayerManager->IterReverseEnd () )
        {
            iter = m_pPlayerManager->IterReverseBegin ();
        }
    }

    CClientPlayer* pCurrent = *iter;
    while ( pCurrent != pFirst )
    {
        if ( !pFirst )
        {
            pFirst = pCurrent;
        }

        // The original never moves on from an ignored player that is not the first one
        if ( !pIgnore || pIgnore != pCurrent )
        {
            if ( CanSpectate ( pCurrent ) )
            {
                return pCurrent;
            }

            iter++;
            if ( iter == m_pPlayerManager->IterReverseEnd () )
            {
                iter = m_pPlayerManager->IterReverseBegin ();
            }
            pCurrent = *iter;
        }
    }

    return NULL;
}


CClientPlayer* CSpectator::FindFirst ( CClientPlayer* pIgnore )
{
    list < CClientPlayer* > ::const_iterator iter = m_pPlayerManager->IterBegin ();
    for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
    {
        if ( CanSpectate ( *iter ) )
        {
            return *iter;
        }
    }

    return NULL;
}


void CSpectator::SpectateNext ( CClientPlayer* pIgnore )
{
    if ( !m_bNobody )
    {
        CClientPlayer* pPlayer = FindNext ( m_pTarget, pIgnore );
        if ( pPlayer )
        {
            SetTarget ( pPlayer );
        }
        else
        {
            SpectateNobody ();
        }
    }
}


void CSpectator::SpectatePrevious ( CClientPlayer* pIgnore )
{
    if ( !m_bNobody )
    {
        CClientPlayer* pPlayer = FindPrevious ( m_pTarget, pIgnore );
        if ( pPlayer )
        {
            SetTarget ( pPlayer );
        }
        else
        {
            SpectateNobody ();
        }
    }
}


void CSpectator::Start ( void )
{
    m_pTarget = NULL;
    g_pGame->GetHud ()->Disable ( true );
    HideLocalPlayer ();

    m_bSpectating = true;
    m_bNobody = false;
    SpectateNext ( NULL );
    m_pTextDisplay->SetVisible ( true );
}


void CSpectator::DoPulse ( void )
{
    if ( m_bSpectating )
    {
        if ( m_bNobody )
        {
            CClientPlayer* pPlayer = FindFirst ( NULL );
            if ( pPlayer )
            {
                SetTarget ( pPlayer );
                m_bNobody = false;
            }
        }
        else
        {
            g_pGame->GetPad ()->Disable ( false );
            if ( m_ulNextTime > 0 )
            {
                if ( CClientTime::GetTime () >= m_ulNextTime )
                {
                    SpectateNext ( NULL );
                    m_ulNextTime = 0;
                }
            }
            else if ( !CanSpectate ( m_pTarget ) )
            {
                m_ulNextTime = CClientTime::GetTime () + 3000;
            }
        }
    }
}
