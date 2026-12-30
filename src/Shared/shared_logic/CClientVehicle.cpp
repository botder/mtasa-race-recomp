#include "StdInc.h"

CClientVehicle::CClientVehicle ( CClientManager* pManager, unsigned short usModelID, unsigned long ulID )
{
    m_pManager = pManager;
    m_pLists = pManager->GetLists ();
    m_usModelID = usModelID;
    m_ulID = ulID;
    m_eVehicleType = CClientVehicleManager::GetVehicleType ( usModelID );
    m_pVehicle = NULL;
    m_pBoundingBox = NULL;
    m_pModelInfo = g_pGame->GetModelInfo ( usModelID );
    m_ucMaxPassengers = CClientVehicleManager::GetMaxPassengerCount ( usModelID );
    m_pDriver = NULL;
    memset ( m_pPassengers, 0, sizeof ( m_pPassengers ) );
    m_Matrix.vDirection.fY = 1.0f;
    m_Matrix.vWas.fZ = 1.0f;
    m_Matrix.vRoll.fX = 1.0f;
    m_fHealth = 1000.0f;
    m_fTurretHorizontal = 0;
    m_fTurretVertical = 0;
    m_fSteerAngle = 0;
    m_bVisible = true;
    m_bCollisionEnabled = true;
    m_bUnknownBE = false;
    m_bScriptLocked = false;
    m_bSirenOrAlarmActive = false;
    m_bLandingGearDown = true;
    m_usAdjustablePropertyValue = 0;
    m_bCanShootPetrolTank = true;
    m_bCanBeTargettedByHeatSeekingMissiles = true;
    m_bColorSaved = false;
    m_bFrozen = false;
    m_bModelReferenced = false;
    m_bLoadPending = false;
    m_ulLastRequestTime = 0;
    m_bHasLandingGear = HasLandingGear ( m_usModelID );
    m_bHasAdjustableProperty = CClientVehicleManager::HasAdjustableProperty ( m_usModelID );

    SetStreamer ( pManager->GetVehicleStreamer ()->GetSectorManager () );
    m_pLists->pVehicles->push_back ( this );
}


void CClientVehicle::GetPosition ( CVector& vecPosition )
{
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            vecPosition = *m_pVehicle->GetPosition ();
        }
        else
        {
            vecPosition = m_Matrix.vPos;
        }
    }
    else
    {
        vecPosition = m_matFrozen.vPos;
    }
}


void CClientVehicle::SetRoll ( const CVector& vecRoll )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetRoll ( const_cast < CVector* > ( &vecRoll ) );
    }
    else
    {
        m_Matrix.vRoll = vecRoll;
    }

    if ( m_bFrozen )
    {
        m_matFrozen.vRoll = vecRoll;
    }
}


void CClientVehicle::SetDirection ( const CVector& vecDirection )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetDirection ( const_cast < CVector* > ( &vecDirection ) );
    }
    else
    {
        m_Matrix.vDirection = vecDirection;
    }

    if ( m_bFrozen )
    {
        m_matFrozen.vDirection = vecDirection;
    }
}


void CClientVehicle::SetWas ( const CVector& vecWas )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetWas ( const_cast < CVector* > ( &vecWas ) );
    }
    else
    {
        m_Matrix.vWas = vecWas;
    }

    if ( m_bFrozen )
    {
        m_matFrozen.vWas = vecWas;
    }
}


void CClientVehicle::SetPosition ( const CVector& vecPosition )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetPosition ( const_cast < CVector* > ( &vecPosition ) );
    }
    else
    {
        m_Matrix.vPos = vecPosition;
    }

    if ( m_bFrozen )
    {
        m_matFrozen.vPos = vecPosition;
    }

    UpdateStreamPosition ( vecPosition );
}


float CClientVehicle::GetDistanceFromCentreOfMassToBaseOfModel ( void )
{
    if ( m_pVehicle )
    {
        return m_pVehicle->GetDistanceFromCentreOfMassToBaseOfModel ();
    }

    return 0;
}


void CClientVehicle::GetMatrix ( CMatrix& Matrix )
{
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->GetMatrix ( &Matrix );
        }
        else
        {
            Matrix = m_Matrix;
        }
    }
    else
    {
        Matrix = m_matFrozen;
    }
}


void CClientVehicle::SetMatrix ( const CMatrix& Matrix )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetMatrix ( const_cast < CMatrix* > ( &Matrix ) );
    }
    else
    {
        m_Matrix = Matrix;
    }

    if ( m_bFrozen )
    {
        m_matFrozen = Matrix;
    }

    UpdateStreamPosition ( Matrix.vPos );
}


void CClientVehicle::GetMoveSpeed ( CVector& vecMoveSpeed )
{
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->GetMoveSpeed ( &vecMoveSpeed );
        }
        else
        {
            vecMoveSpeed = m_vecMoveSpeed;
        }
    }
    else
    {
        vecMoveSpeed = CVector ( 0, 0, 0 );
    }
}


void CClientVehicle::SetMoveSpeed ( const CVector& vecMoveSpeed )
{
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->SetMoveSpeed ( const_cast < CVector* > ( &vecMoveSpeed ) );
        }
        else
        {
            m_vecMoveSpeed = vecMoveSpeed;
        }
    }
}


void CClientVehicle::GetTurnSpeed ( CVector& vecTurnSpeed )
{
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->GetTurnSpeed ( &vecTurnSpeed );
        }
        else
        {
            vecTurnSpeed = m_vecTurnSpeed;
        }
    }
    else
    {
        vecTurnSpeed = CVector ( 0, 0, 0 );
    }
}


void CClientVehicle::SetTurnSpeed ( const CVector& vecTurnSpeed )
{
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->SetTurnSpeed ( const_cast < CVector* > ( &vecTurnSpeed ) );
        }
        else
        {
            m_vecTurnSpeed = vecTurnSpeed;
        }
    }
}


float CClientVehicle::GetHealth ( void )
{
    if ( m_pVehicle )
    {
        // A plane that has lost its wings is as good as wrecked
        if ( m_eVehicleType == CLIENTVEHICLE_PLANE )
        {
            if ( *m_pVehicle->GetMemoryValue ( 1444 ) == 250 )
            {
                return 0;
            }
        }

        return m_pVehicle->GetHealth ();
    }

    return m_fHealth;
}


void CClientVehicle::Fix ( void )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetHealth ( 1000.0f );
        m_pVehicle->Fix ();
    }
    else
    {
        m_fHealth = 1000.0f;
    }
}


void CClientVehicle::SetColor ( unsigned char ucColor1, unsigned char ucColor2, unsigned char ucColor3, unsigned char ucColor4 )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetColor ( ucColor1, ucColor2, ucColor3, ucColor4 );
    }
    else
    {
        m_ucColor1 = ucColor1;
        m_ucColor2 = ucColor2;
        m_ucColor3 = ucColor3;
        m_ucColor4 = ucColor4;
    }
}


void CClientVehicle::GetTurretRotation ( float& fHorizontal, float& fVertical )
{
    if ( m_pVehicle )
    {
        if ( !HasTurret () )
        {
            fHorizontal = 0;
            fVertical = 0;
        }
        else
        {
            m_pVehicle->GetTurretRotation ( &fHorizontal, &fVertical );
        }
    }
    else
    {
        fHorizontal = m_fTurretHorizontal;
        fVertical = m_fTurretVertical;
    }
}


void CClientVehicle::SetTurretRotation ( float fHorizontal, float fVertical )
{
    if ( m_pVehicle )
    {
        if ( HasTurret () )
        {
            m_pVehicle->SetTurretRotation ( fHorizontal, fVertical );
        }
    }
    else
    {
        m_fTurretHorizontal = fHorizontal;
        m_fTurretVertical = fVertical;
    }
}


bool CClientVehicle::IsInWater ( void )
{
    CVector vecPosition;
    GetPosition ( vecPosition );

    float fWaterLevel = 0;
    if ( g_pGame->GetWorld ()->GetWaterLevel ( &vecPosition, &fWaterLevel, true, NULL ) )
    {
        if ( vecPosition.fZ < fWaterLevel - 0.7 )
        {
            return true;
        }
    }

    return false;
}


bool CClientVehicle::IsEngineBroken ( void )
{
    if ( m_pVehicle )
    {
        return m_pVehicle->IsEngineBroken ();
    }

    return false;
}


bool CClientVehicle::IsSirenOrAlarmActive ( void )
{
    if ( m_pVehicle )
    {
        return m_pVehicle->IsSirenOrAlarmActive () != FALSE;
    }

    return m_bSirenOrAlarmActive;
}


void CClientVehicle::SetSirenOrAlarmActive ( bool bActive )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetSirenOrAlarmActive ( bActive );
    }
    else
    {
        m_bSirenOrAlarmActive = bActive;
    }
}


bool CClientVehicle::IsLandingGearDown ( void )
{
    if ( m_bHasLandingGear )
    {
        if ( m_pVehicle )
        {
            return m_pVehicle->IsLandingGearDown ();
        }

        return m_bLandingGearDown;
    }

    return true;
}


void CClientVehicle::SetLandingGearDown ( bool bLandingGearDown )
{
    if ( m_bHasLandingGear )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->SetLandingGearDown ( bLandingGearDown );
        }
        else
        {
            m_bLandingGearDown = bLandingGearDown;
        }
    }
}


unsigned short CClientVehicle::GetAdjustablePropertyValue ( void )
{
    unsigned short usPropertyValue;
    if ( m_pVehicle )
    {
        usPropertyValue = m_pVehicle->GetAdjustablePropertyValue ();
    }
    else
    {
        usPropertyValue = m_usAdjustablePropertyValue;
    }

    // The nozzles of a Hydra count the other way around
    if ( m_usModelID == 520 )
    {
        usPropertyValue = 5000 - usPropertyValue;
    }

    return usPropertyValue;
}


void CClientVehicle::SetAdjustablePropertyValue ( unsigned short usValue )
{
    if ( m_usModelID == 520 )
    {
        usValue = 5000 - usValue;
    }

    if ( m_pVehicle )
    {
        if ( m_bHasAdjustableProperty )
        {
            m_pVehicle->SetAdjustablePropertyValue ( usValue );
        }
    }
    else
    {
        m_usAdjustablePropertyValue = usValue;
    }
}


void CClientVehicle::SetHelicopterRotorSpeed ( float fSpeed )
{
    if ( m_pVehicle && m_eVehicleType == CLIENTVEHICLE_HELI )
    {
        m_pVehicle->SetHelicopterRotorSpeed ( fSpeed );
    }
}


void CClientVehicle::SetCollisionEnabled ( bool bCollisionEnabled )
{
    if ( m_pVehicle )
    {
        if ( m_bHasAdjustableProperty )
        {
            m_pVehicle->SetUsesCollision ( bCollisionEnabled );
        }
    }

    m_bCollisionEnabled = bCollisionEnabled;
}


void CClientVehicle::SetCanShootPetrolTank ( bool bCanShoot )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetCanShootPetrolTank ( bCanShoot );
    }
    else
    {
        m_bCanShootPetrolTank = bCanShoot;
    }
}


void CClientVehicle::SetCanBeTargettedByHeatSeekingMissiles ( bool bEnabled )
{
    if ( m_pVehicle )
    {
        m_pVehicle->SetCanBeTargettedByHeatSeekingMissiles ( bEnabled );
    }
    else
    {
        m_bCanBeTargettedByHeatSeekingMissiles = bEnabled;
    }
}


void CClientVehicle::PlaceProperlyOnGround ( void )
{
    if ( m_pVehicle )
    {
        if ( m_eVehicleType == CLIENTVEHICLE_BMX || m_eVehicleType == CLIENTVEHICLE_BIKE )
        {
            m_pVehicle->PlaceBikeOnRoadProperly ();
        }
        else if ( m_eVehicleType != CLIENTVEHICLE_BOAT )
        {
            m_pVehicle->PlaceAutomobileOnRoadProperly ();
        }
    }
}


bool CClientVehicle::IsUpgradeCompatible ( int iUpgrade )
{
    if ( iUpgrade >= 1009 && iUpgrade <= 1010 )
    {
        return ( m_eVehicleType != CLIENTVEHICLE_BIKE && m_eVehicleType != CLIENTVEHICLE_BMX && m_eVehicleType != CLIENTVEHICLE_BOAT );
    }

    return false;
}


unsigned long CClientVehicle::GetMemoryValue ( unsigned long ulOffset )
{
    if ( m_pVehicle )
    {
        return *m_pVehicle->GetMemoryValue ( ulOffset );
    }

    return 0;
}


void CClientVehicle::SetIgnored ( bool bIgnored )
{
    if ( bIgnored )
    {
        g_pGame->GetWorld ()->IgnoreEntity ( m_pVehicle );
    }
    else
    {
        g_pGame->GetWorld ()->IgnoreEntity ( NULL );
    }
}


void CClientVehicle::SetFrozen ( bool bFrozen )
{
    m_bFrozen = bFrozen;
    if ( bFrozen )
    {
        CVector vecNull;
        if ( m_pVehicle )
        {
            m_pVehicle->GetMatrix ( &m_matFrozen );
            m_pVehicle->SetMoveSpeed ( &vecNull );
            m_pVehicle->SetTurnSpeed ( &vecNull );
        }
        else
        {
            m_matFrozen = m_Matrix;
            m_vecMoveSpeed = vecNull;
            m_vecTurnSpeed = vecNull;
        }
    }
}


void CClientVehicle::Create ( void )
{
    if ( !m_pVehicle )
    {
        AddModelRef ();

        m_pVehicle = g_pGame->GetPools ()->AddVehicle ( m_usModelID );
        if ( m_pVehicle )
        {
            NotifyCreate ();

            m_pVehicle->SetMatrix ( &m_Matrix );
            m_pVehicle->SetMoveSpeed ( &m_vecMoveSpeed );
            m_pVehicle->SetTurnSpeed ( &m_vecTurnSpeed );
            m_pVehicle->SetHealth ( m_fHealth );
            m_pVehicle->SetVisible ( m_bVisible );
            m_pVehicle->SetUsesCollision ( m_bCollisionEnabled );
            m_pVehicle->SetScriptLocked ( m_bScriptLocked );
            m_pVehicle->SetSirenOrAlarmActive ( m_bSirenOrAlarmActive );
            SetLandingGearDown ( m_bLandingGearDown );
            SetAdjustablePropertyValue ( m_usAdjustablePropertyValue );
            m_pVehicle->SetCanShootPetrolTank ( m_bCanShootPetrolTank );
            m_pVehicle->SetCanBeTargettedByHeatSeekingMissiles ( m_bCanBeTargettedByHeatSeekingMissiles );

            if ( m_bColorSaved )
            {
                m_pVehicle->SetColor ( m_ucColor1, m_ucColor2, m_ucColor3, m_ucColor4 );
            }

            if ( HasTurret () )
            {
                m_pVehicle->SetTurretRotation ( m_fTurretHorizontal, m_fTurretVertical );
            }

            PlaceProperlyOnGround ();

            // Put the occupants back in
            if ( m_pDriver )
            {
                m_pDriver->WarpIntoVehicle ( this, 0 );
            }

            for ( unsigned int i = 0; i < 8; i++ )
            {
                if ( m_pPassengers [ i ] )
                {
                    m_pPassengers [ i ]->WarpIntoVehicle ( this, i + 1 );
                }
            }

            m_pManager->RestoreEntity ( this );
        }
    }
}


bool CClientVehicle::LoadModel ( bool bBlocking )
{
    if ( !m_bModelReferenced )
    {
        if ( !bBlocking )
        {
            m_pModelInfo->Request ( TRUE, FALSE );
            if ( m_pModelInfo->IsLoaded () )
            {
                m_pModelInfo->AddRef ();
                m_pBoundingBox = m_pModelInfo->GetBoundingBox ();
                m_bModelReferenced = true;
            }
            else
            {
                m_ulLastRequestTime = CClientTime::GetTime ();
                return false;
            }
        }
        else
        {
            m_pModelInfo->AddRef ();
            m_pBoundingBox = m_pModelInfo->GetBoundingBox ();
            m_bModelReferenced = true;
        }
    }

    return true;
}


void CClientVehicle::GetRotationRadians ( CVector& vecRotation )
{
    CMatrix matTemp;
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->GetMatrix ( &matTemp );
        }
        else
        {
            matTemp = m_Matrix;
        }
    }
    else
    {
        matTemp = m_matFrozen;
    }

    g_pMultiplayer->ConvertMatrixToEulerAngles ( matTemp, vecRotation.fX, vecRotation.fY, vecRotation.fZ );
}


void CClientVehicle::SetRotationRadians ( const CVector& vecRotation )
{
    CMatrix matTemp;
    if ( !m_bFrozen )
    {
        if ( m_pVehicle )
        {
            m_pVehicle->GetMatrix ( &matTemp );
        }
        else
        {
            matTemp = m_Matrix;
        }
    }
    else
    {
        matTemp = m_matFrozen;
    }

    g_pMultiplayer->ConvertEulerAnglesToMatrix ( matTemp, vecRotation.fX, vecRotation.fY, vecRotation.fZ );

    if ( m_pVehicle )
    {
        m_pVehicle->SetMatrix ( &matTemp );
    }
    else
    {
        m_Matrix = matTemp;
    }

    if ( m_bFrozen )
    {
        m_matFrozen = matTemp;
    }

    UpdateStreamPosition ( matTemp.vPos );

    if ( m_pVehicle && m_eVehicleType == CLIENTVEHICLE_BOAT )
    {
        m_pVehicle->FixBoatOrientation ();
    }
}


void CClientVehicle::AddUpgrade ( int iUpgrade )
{
    if ( IsUpgradeCompatible ( iUpgrade ) && m_pVehicle )
    {
        CModelInfo* pModelInfo = g_pGame->GetModelInfo ( iUpgrade );
        if ( pModelInfo )
        {
            pModelInfo->Request ( TRUE, TRUE );
            m_pVehicle->AddVehicleUpgrade ( iUpgrade );
        }
    }
}


void CClientVehicle::SetStreamable ( bool bStreamable )
{
    if ( m_bStreamable != bStreamable )
    {
        m_bStreamable = bStreamable;
        if ( bStreamable )
        {
            UpdateStreamPosition ( m_Matrix.vPos );
        }
        else
        {
            Create ();
        }
    }
}


void CClientVehicle::StreamedInPulse ( void )
{
    if ( m_pVehicle )
    {
        // Don't let it fall through the world
        CVector* pvecPosition = m_pVehicle->GetPosition ();
        if ( pvecPosition->fZ < -50.0f )
        {
            pvecPosition->fZ = -50.0f;
        }

        m_pVehicle->SetUsesCollision ( m_bCollisionEnabled );

        if ( m_bFrozen )
        {
            m_pVehicle->SetMatrix ( &m_matFrozen );

            CVector vecNull;
            m_pVehicle->SetMoveSpeed ( &vecNull );
            m_pVehicle->SetTurnSpeed ( &vecNull );
        }

        UpdateStreamPosition ( *pvecPosition );
    }
    else if ( m_bLoadPending )
    {
        if ( m_pModelInfo->IsLoaded () )
        {
            m_bLoadPending = false;
            if ( !m_bModelReferenced )
            {
                    m_pModelInfo->AddRef ();
                m_pBoundingBox = m_pModelInfo->GetBoundingBox ();
                m_bModelReferenced = true;
            }
            Create ();
        }
        else if ( CClientTime::GetTime () >= m_ulLastRequestTime + 300 )
        {
            LoadModel ( false );
        }
    }
}


void CClientVehicle::StreamIn ( void )
{
    if ( LoadModel ( false ) )
    {
        Create ();
    }
}


void CClientVehicle::GetRotationDegrees ( CVector& vecRotation )
{
    GetRotationRadians ( vecRotation );
    vecRotation.fX *= 57.295776f;
    vecRotation.fY *= 57.295776f;
    vecRotation.fZ *= 57.295776f;
}


void CClientVehicle::SetRotationDegrees ( const CVector& vecRotation )
{
    CVector vecTemp ( vecRotation.fX * 0.017453292f, vecRotation.fY * 0.017453292f, vecRotation.fZ * 0.017453292f );
    SetRotationRadians ( vecTemp );
}


void CClientVehicle::Destroy ( void )
{
    if ( m_pVehicle )
    {
        m_pManager->InvalidateEntity ( this );

        // Remember everything for when it comes back
        m_pVehicle->GetMatrix ( &m_Matrix );
        m_pVehicle->GetMoveSpeed ( &m_vecMoveSpeed );
        m_pVehicle->GetTurnSpeed ( &m_vecTurnSpeed );
        m_fHealth = m_pVehicle->GetHealth ();
        m_fSteerAngle = m_pVehicle->GetSteerAngle ();
        m_bVisible = m_pVehicle->IsVisible ();
        m_bScriptLocked = m_pVehicle->IsScriptLocked ();
        m_bSirenOrAlarmActive = m_pVehicle->IsSirenOrAlarmActive () != FALSE;
        m_bLandingGearDown = IsLandingGearDown ();
        m_usAdjustablePropertyValue = GetAdjustablePropertyValue ();
        m_bCanShootPetrolTank = m_pVehicle->GetCanShootPetrolTank ();
        m_bCanBeTargettedByHeatSeekingMissiles = m_pVehicle->GetCanBeTargettedByHeatSeekingMissiles ();
        m_pVehicle->GetColor ( reinterpret_cast < char* > ( &m_ucColor1 ), reinterpret_cast < char* > ( &m_ucColor2 ), reinterpret_cast < char* > ( &m_ucColor3 ), reinterpret_cast < char* > ( &m_ucColor4 ) );
        m_bColorSaved = true;

        if ( HasTurret () )
        {
            m_pVehicle->GetTurretRotation ( &m_fTurretHorizontal, &m_fTurretVertical );
        }

        if ( m_pVehicle )
        {
            CPed* pDriver = m_pVehicle->GetDriver ();
            if ( pDriver && m_pLists->pPlayers )
            {
                list < CClientPlayer* > ::iterator iter = m_pLists->pPlayers->begin ();
                for ( ; iter != m_pLists->pPlayers->end (); iter++ )
                {
                    CClientPlayerModel* pModel = (*iter)->GetModel ();
                    if ( pModel && pModel->GetGamePlayer () == pDriver )
                    {
                        pModel->InternalRemoveFromVehicle ( m_pVehicle );
                        break;
                    }
                }
            }
        }

        for ( int i = 0; i < 8; i++ )
        {
            if ( m_pPassengers [ i ] )
            {
                m_pPassengers [ i ]->InternalRemoveFromVehicle ( m_pVehicle );
            }
        }

        g_pGame->GetPools ()->RemoveVehicle ( m_pVehicle );
        m_pVehicle = NULL;
        NotifyDestroy ();
    }
}


CClientVehicle::~CClientVehicle ( void )
{
    m_pManager->UnreferenceEntity ( this );
    Destroy ();
    RemoveModelRef ();

    if ( m_pDriver )
    {
        m_pDriver->m_pOccupiedVehicle = NULL;
    }

    for ( int i = 0; i < 8; i++ )
    {
        if ( m_pPassengers [ i ] )
        {
            m_pPassengers [ i ]->m_pOccupiedVehicle = NULL;
            m_pPassengers [ i ]->m_uiOccupiedVehicleSeat = 0;
        }
    }

    m_pLists->pVehicles->remove ( this );
}


void CClientVehicle::SetHealth ( float fHealth, bool bUnknown )
{
    if ( m_pVehicle )
    {
        // A wreck has to be created again
        if ( fHealth > 0 && m_pVehicle->GetHealth () == 0 )
        {
            ReCreate ();
        }

        m_pVehicle->SetHealth ( fHealth );
    }
    else
    {
        m_fHealth = fHealth;
    }
}


void CClientVehicle::SetModel ( unsigned short usModelID, bool bBlocking )
{
    if ( m_usModelID != usModelID )
    {
        bool bWasCreated = false;
        if ( m_pVehicle )
        {
            Destroy ();
            bWasCreated = true;
        }

        RemoveModelRef ();

        m_usModelID = usModelID;
        m_eVehicleType = CClientVehicleManager::GetVehicleType ( usModelID );
        m_bHasLandingGear = HasLandingGear ( m_usModelID );
        m_bHasAdjustableProperty = CClientVehicleManager::HasAdjustableProperty ( m_usModelID );
        m_usAdjustablePropertyValue = 0;
        m_pModelInfo = g_pGame->GetModelInfo ( usModelID );
        m_pBoundingBox = m_pModelInfo->GetBoundingBox ();
        m_ucMaxPassengers = CClientVehicleManager::GetMaxPassengerCount ( usModelID );

        if ( bWasCreated )
        {
            if ( LoadModel ( !m_bStreamable || bBlocking ) )
            {
                Create ();
            }
            else
            {
                m_bLoadPending = true;
            }
        }
    }
}


void CClientVehicle::StreamOut ( void )
{
    Destroy ();
    RemoveModelRef ();
}
