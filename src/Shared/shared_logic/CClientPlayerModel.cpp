#include "StdInc.h"

#define TASK_COMPLEX_ENTER_CAR_AS_DRIVER 701
#define TASK_COMPLEX_ENTER_CAR_AS_PASSENGER 700

void CClientPlayerModel::SetPosition ( const CVector& vecPosition )
{
    m_pPlayerPed->SetPosition ( const_cast < CVector* > ( &vecPosition ) );
}


void CClientPlayerModel::GetControllerState ( CControllerState& ControllerState )
{
    if ( m_bLocalPlayer )
    {
        g_pGame->GetPad ()->GetCurrentControllerState ( &ControllerState );
    }
    else
    {
        g_pMultiplayer->GetRemoteDataManager ()->Get ( m_pPlayerPed )->GetCurrentControllerState ( &ControllerState );
    }
}


void CClientPlayerModel::GetLastControllerState ( CControllerState& ControllerState )
{
    if ( m_bLocalPlayer )
    {
        g_pGame->GetPad ()->GetLastControllerState ( &ControllerState );
    }
    else
    {
        g_pMultiplayer->GetRemoteDataManager ()->Get ( m_pPlayerPed )->GetLastControllerState ( &ControllerState );
    }
}


void CClientPlayerModel::SetControllerState ( const CControllerState& ControllerState )
{
    if ( m_bLocalPlayer )
    {
        CControllerState LastControllerState;
        g_pGame->GetPad ()->GetCurrentControllerState ( &LastControllerState );
        g_pGame->GetPad ()->SetLastControllerState ( &LastControllerState );
        g_pGame->GetPad ()->SetCurrentControllerState ( const_cast < CControllerState* > ( &ControllerState ) );
    }
    else
    {
        CRemotePlayer* pRemotePlayer = g_pMultiplayer->GetRemoteDataManager ()->Get ( m_pPlayerPed );

        CControllerState LastControllerState;
        pRemotePlayer->GetCurrentControllerState ( &LastControllerState );
        pRemotePlayer->SetLastControllerState ( &LastControllerState );
        pRemotePlayer->SetCurrentControllerState ( const_cast < CControllerState* > ( &ControllerState ) );
    }
}


void CClientPlayerModel::SetFrozen ( bool bFrozen )
{
    m_bFrozen = bFrozen;
    GetPosition ( m_vecFrozenPosition );

    if ( m_pOccupiedVehicle )
    {
        m_pOccupiedVehicle->SetFrozen ( bFrozen );
    }
}


void CClientPlayerModel::Create ( void )
{
    if ( !m_bLocalPlayer && !m_pPlayerPed )
    {
        CModelInfo* pModelInfo = g_pGame->GetModelInfo ( m_ulModelID );
        if ( pModelInfo )
        {
            pModelInfo->Request ( TRUE, TRUE );

            m_pPlayerPed = g_pGame->GetPools ()->AddPed ( m_ulModelID );
            if ( m_pPlayerPed )
            {
                m_pTaskManager = m_pPlayerPed->GetPedIntelligence ()->GetTaskManager ();
                m_pManager->RestoreEntity ( this );
            }
        }
    }
}


void CClientPlayerModel::CreateLocal ( void )
{
    if ( m_bLocalPlayer && !m_pPlayerPed )
    {
        g_pGame->InitLocalPlayer ();

        m_pPlayerPed = g_pGame->GetPools ()->GetPedFromRef ( 1 );
        m_pTaskManager = m_pPlayerPed->GetPedIntelligence ()->GetTaskManager ();
        m_pManager->RestoreEntity ( this );
    }
}


void CClientPlayerModel::InternalWarpIntoVehicle ( CVehicle* pGameVehicle )
{
    m_pPlayerPed->SetIsStanding ( true );

    CTask* pTask = m_pTaskManager->CreateTaskSimpleCarSetPedInAsDriver ( pGameVehicle );
    if ( pTask )
    {
        pTask->SetIsWarpingPedIntoCar ();
        pTask->ProcessPed ( m_pPlayerPed );
        pTask->Destroy ();
    }

    if ( !m_bLocalPlayer )
    {
        m_pPlayerPed->SetCantBeKnockedOffBike ( 1 );
    }
}


void CClientPlayerModel::InternalRemoveFromVehicle ( CVehicle* pGameVehicle )
{
    CTask* pTask = m_pTaskManager->CreateTaskSimpleCarSetPedOut ( pGameVehicle, 1, false );
    if ( pTask )
    {
        pTask->SetIsWarpingPedOutOfCar ();
        pTask->ProcessPed ( m_pPlayerPed );
        pTask->SetIsWarpingPedIntoCar ();
        pTask->Destroy ();
    }

    m_pPlayerPed->SetIsStanding ( true );
}


void CClientPlayerModel::GetPosition ( CVector& vecPosition )
{
    vecPosition = *m_pPlayerPed->GetPosition ();
}


CClientVehicle* CClientPlayerModel::GetRealOccupiedVehicle ( void )
{
    CVehicle* pGameVehicle = m_pPlayerPed->GetVehicle ();
    if ( pGameVehicle )
    {
        CClientVehicleManager* pVehicleManager = m_pManager->GetVehicleManager ();
        if ( pVehicleManager )
        {
            list < CClientVehicle* > ::iterator iter = pVehicleManager->IterBegin ();
            for ( ; iter != pVehicleManager->IterEnd (); iter++ )
            {
                if ( (*iter)->GetGameVehicle () == pGameVehicle )
                {
                    return *iter;
                }
            }
        }
    }

    return NULL;
}


void CClientPlayerModel::RemoveFromVehicle ( void )
{
    // Abort if we are just entering a vehicle
    if ( m_pPlayerPed )
    {
        CTask* pTask = m_pTaskManager->GetTask ( 3 );
        if ( pTask )
        {
            int iTaskType = pTask->GetTaskType ();
            if ( iTaskType == TASK_COMPLEX_ENTER_CAR_AS_DRIVER || iTaskType == TASK_COMPLEX_ENTER_CAR_AS_PASSENGER )
            {
                pTask->MakeAbortable ( m_pPlayerPed, 2, NULL );
                g_pCore->GetConsole ()->Echo ( "Aborted entering" );
            }
        }
    }

    CClientVehicle* pVehicle = GetRealOccupiedVehicle ();
    if ( !pVehicle )
    {
        pVehicle = m_pOccupiedVehicle;
    }

    if ( pVehicle )
    {
        CVehicle* pGameVehicle = pVehicle->GetGameVehicle ();
        if ( pGameVehicle )
        {
            InternalRemoveFromVehicle ( pGameVehicle );
            pVehicle->SetFrozen ( false );
        }

        if ( m_uiOccupiedVehicleSeat == 0 )
        {
            pVehicle->m_pDriver = NULL;
        }
        else if ( m_uiOccupiedVehicleSeat < 9 )
        {
            pVehicle->m_pPassengers [ m_uiOccupiedVehicleSeat - 1 ] = NULL;
        }
    }

    m_pOccupiedVehicle = NULL;
    m_uiOccupiedVehicleSeat = 0xFF;
}


void CClientPlayerModel::Destroy ( void )
{
    if ( m_pPlayerPed )
    {
        if ( !m_bLocalPlayer )
        {
            RemoveFromVehicle ();
            m_pManager->InvalidateEntity ( this );

            CRemotePlayer* pRemotePlayer = g_pMultiplayer->GetRemoteDataManager ()->Get ( m_pPlayerPed );
            if ( pRemotePlayer )
            {
                pRemotePlayer->Remove ();
            }

            g_pGame->GetPools ()->RemovePed ( m_pPlayerPed, true );
            m_pPlayerPed = NULL;
            m_pTaskManager = NULL;
        }
        else
        {
            m_pManager->InvalidateEntity ( this );
        }
    }
}


void CClientPlayerModel::WarpIntoVehicle ( CClientVehicle* pVehicle, unsigned int uiSeat )
{
    RemoveFromVehicle ();

    if ( pVehicle )
    {
        if ( uiSeat == 0 )
        {
            CVehicle* pGameVehicle = pVehicle->GetGameVehicle ();
            if ( pGameVehicle )
            {
                InternalWarpIntoVehicle ( pGameVehicle );
            }

            m_pOccupiedVehicle = pVehicle;
            m_uiOccupiedVehicleSeat = 0;
            pVehicle->m_pDriver = this;
            pVehicle->SetFrozen ( m_bFrozen );
        }
        else
        {
            unsigned char ucDoor = CClientVehicleManager::ConvertIndexToGameSeat ( pVehicle->m_usModelID, static_cast < unsigned char > ( uiSeat ) );
            if ( ucDoor != 0 && ucDoor != 0xFF )
            {
                CVehicle* pGameVehicle = pVehicle->GetGameVehicle ();
                if ( pGameVehicle )
                {
                    m_pPlayerPed->SetIsStanding ( true );

                    CTask* pTask = m_pTaskManager->CreateTaskSimpleCarSetPedInAsPassenger ( pGameVehicle, ucDoor );
                    if ( pTask )
                    {
                        pTask->SetIsWarpingPedIntoCar ();
                        pTask->ProcessPed ( m_pPlayerPed );
                        pTask->Destroy ();
                    }
                }

                m_pOccupiedVehicle = pVehicle;
                m_uiOccupiedVehicleSeat = uiSeat;
                pVehicle->m_pPassengers [ uiSeat - 1 ] = this;
            }
        }
    }
}


void CClientPlayerModel::SetHealth ( float fHealth, bool bRespawn )
{
    if ( ( m_pPlayerPed->GetHealth () == 0 && fHealth > 0 ) || bRespawn )
    {
        CClientVehicle* pVehicle = m_pOccupiedVehicle;
        RemoveFromVehicle ();

        CVector vecPosition;
        GetPosition ( vecPosition );

        if ( m_bLocalPlayer )
        {
            m_pPlayerPed->Respawn ( &vecPosition );
        }
        else
        {
            Destroy ();
            Create ();
        }

        if ( pVehicle )
        {
            WarpIntoVehicle ( pVehicle, 0 );
        }
    }

    m_pPlayerPed->SetHealth ( fHealth );
    m_fHealth = fHealth;
}


void CClientPlayerModel::StreamedInPulse ( void )
{
    if ( m_bFrozen && !m_pOccupiedVehicle )
    {
        SetPosition ( m_vecFrozenPosition );
    }

    if ( m_bHealthLocked )
    {
        SetHealth ( m_fHealth );
    }
}


CClientPlayerModel::CClientPlayerModel ( CClientManager* pManager, unsigned long ulModelID, bool bLocalPlayer )
{
    m_pManager = pManager;
    m_ulModelID = ulModelID;
    m_bLocalPlayer = bLocalPlayer;
    m_pPlayerPed = NULL;
    m_pTaskManager = NULL;
    m_pOccupiedVehicle = NULL;
    m_uiOccupiedVehicleSeat = 0xFF;
    m_bFrozen = false;
    m_bHealthLocked = false;
    m_ulUnknownC = 0;

    if ( bLocalPlayer )
    {
        CreateLocal ();
        SetHealth ( 100.0f );
        SetPosition ( CVector ( 2488.562f, -1662.4f, 23.335f ) );
    }
    else
    {
        Create ();
    }
}


CClientPlayerModel::~CClientPlayerModel ( void )
{
    m_pManager->UnreferenceEntity ( this );
    Destroy ();

    if ( m_bLocalPlayer )
    {
        SetHealth ( 100.0f );
        SetPosition ( CVector ( 2488.562f, -1662.4f, 23.335f ) );
    }
}
