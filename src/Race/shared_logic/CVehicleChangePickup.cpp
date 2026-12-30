#include "StdInc.h"

void CVehicleChangePickup::Draw ( void )
{
    if ( m_bVisible )
    {
        g_pCore->GetGraphics ()->DrawText3D ( m_vecPosition.fX, m_vecPosition.fY, m_vecPosition.fZ + 2.5f, 0xFFFFFFFF, m_szName, 2.0f );

        C3DMarker* pMarker = g_pGame->Get3DMarkers ()->CreateMarker ( m_ulID, 1, &m_vecPosition, 5.0f, 0.3f );
        if ( pMarker )
        {
            pMarker->SetColor ( 0xFF008000 );
            pMarker->SetSize ( 1.0f );
        }
    }
}


bool CVehicleChangePickup::Use ( unsigned char ucPlayerID )
{
    CClientPlayer* pPlayer = m_pManager->GetPlayerManager ()->Get ( ucPlayerID );
    if ( pPlayer )
    {
        CClientPlayerModel* pModel = pPlayer->GetModel ();
        if ( pModel )
        {
            CClientVehicle* pVehicle = pModel->GetOccupiedVehicle ();
            if ( pVehicle )
            {
                if ( pVehicle->GetModel () != m_ulVehicleID && CClientVehicleManager::IsValidModel ( m_ulVehicleID ) )
                {
                    float fOldDistance = pVehicle->GetDistanceFromCentreOfMassToBaseOfModel ();
                    pVehicle->SetModel ( static_cast < unsigned short > ( m_ulVehicleID ), false );
                    pVehicle->SetHelicopterRotorSpeed ( 0.22f );

                    // Keep the new vehicle on the ground
                    CVector vecPosition;
                    pVehicle->GetPosition ( vecPosition );
                    vecPosition += CVector ( 0, 0, pVehicle->GetDistanceFromCentreOfMassToBaseOfModel () - fOldDistance );
                    pVehicle->SetPosition ( vecPosition );
                    pVehicle->PlaceProperlyOnGround ();

                    if ( m_ucColor4 != 0xFF )
                    {
                        pVehicle->SetColor ( m_ucColor1, m_ucColor2, m_ucColor3, m_ucColor4 );
                    }

                    return true;
                }
            }
        }
    }

    return false;
}


void CVehicleChangePickup::SetPosition ( const CVector& vecPosition )
{
    if ( m_pObject )
    {
        m_pObject->SetPosition ( const_cast < CVector* > ( &vecPosition ) );
    }

    m_vecPosition = vecPosition;
}


void CVehicleChangePickup::SetVisible ( bool bVisible )
{
    if ( m_pObject )
    {
        m_pObject->SetVisible ( bVisible );
    }

    m_bVisible = bVisible;
}


void CVehicleChangePickup::SetVehicle ( unsigned long ulVehicleID )
{
    m_ulVehicleID = ulVehicleID;
    UpdateName ();
}


void CVehicleChangePickup::SetColor ( unsigned char ucColor1, unsigned char ucColor2, unsigned char ucColor3, unsigned char ucColor4 )
{
    m_bHasColor = true;
    m_ucColor1 = ucColor1;
    m_ucColor2 = ucColor2;
    m_ucColor3 = ucColor3;
    m_ucColor4 = ucColor4;
}


CVehicleChangePickup::~CVehicleChangePickup ( void )
{
    if ( m_pObject )
    {
        m_pManager->GetModelObjects ()->Destroy ( m_pObject );
    }

    m_pList->remove ( this );
}


CVehicleChangePickup::CVehicleChangePickup ( CClientManager* pManager, list < CPickup* >* pList, unsigned long ulID, const CVector& vecPosition, unsigned long ulVehicleID )
{
    m_pManager = pManager;
    m_pList = pList;
    m_ulID = ulID;
    m_ulVehicleID = ulVehicleID;
    m_vecPosition = vecPosition;
    m_bHasColor = false;
    m_ucColor1 = 0;
    m_ucColor2 = 0;
    m_ucColor3 = 0;
    m_ucColor4 = 0xFF;
    m_bVisible = true;

    unsigned long ulModelID = pManager->GetModelNames ()->GetModelID ( "carchange" );
    if ( ulModelID )
    {
        m_pObject = pManager->GetModelObjects ()->Create ( ulModelID );
        if ( m_pObject )
        {
            // The model's origin is at its center
            m_vecPosition.fZ += 0.75f;
            m_pObject->SetPosition ( &m_vecPosition );
            m_vecPosition.fZ -= 0.75f;
        }
    }
    else
    {
        m_pObject = NULL;
    }

    UpdateName ();
    m_pList->push_back ( this );
}
