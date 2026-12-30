#include "StdInc.h"

CPickup* CPickupManager::AddNitro ( unsigned long ulID, const CVector& vecPosition )
{
    return new CNitroPickup ( m_pManager, &m_List, ulID, vecPosition, 1 );
}


CPickup* CPickupManager::AddRepair ( unsigned long ulID, const CVector& vecPosition )
{
    return new CRepairPickup ( m_pManager, &m_List, ulID, vecPosition );
}


CPickup* CPickupManager::AddVehicleChange ( unsigned long ulID, const CVector& vecPosition )
{
    return new CVehicleChangePickup ( m_pManager, &m_List, ulID, vecPosition, 0 );
}


void CPickupManager::Draw ( void )
{
    if ( m_List.size () > 0 )
    {
        g_pCore->GetGraphics ()->BeginDrawing ();

        CVector vecCamera;
        m_pManager->GetCamera ()->GetPosition ( vecCamera );

        CVector vecPosition;
        list < CPickup* > ::iterator iter = m_List.begin ();
        for ( ; iter != m_List.end (); iter++ )
        {
            (*iter)->GetPosition ( vecPosition );
            if ( IsPointNearPoint2D ( vecCamera, vecPosition, 60.0f ) )
            {
                (*iter)->Draw ();
            }
        }

        g_pCore->GetGraphics ()->EndDrawing ();
    }
}


CPickupManager::CPickupManager ( CClientManager* pManager )
{
    m_pManager = pManager;
}


CPickupManager::~CPickupManager ( void )
{
    DeleteAll ();
}
