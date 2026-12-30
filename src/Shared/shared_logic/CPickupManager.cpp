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


CPickup* CPickupManager::Get ( unsigned long ulID )
{
    list < CPickup* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        CPickup* pPickup = *iter;
        if ( pPickup && pPickup->GetID () == ulID )
        {
            return pPickup;
        }
    }

    return NULL;
}


void CPickupManager::Delete ( unsigned long ulID )
{
    CPickup* pPickup = Get ( ulID );
    if ( pPickup )
    {
        delete pPickup;
    }
}


CPickup* CPickupManager::IterFirst ( list < CPickup* > ::const_iterator& iter )
{
    if ( m_List.size () > 0 )
    {
        iter = m_List.begin ();
        return *m_List.begin ();
    }

    return NULL;
}


CPickup* CPickupManager::IterNext ( list < CPickup* > ::const_iterator& iter )
{
    iter++;
    if ( iter != m_List.end () )
    {
        return *iter;
    }

    return NULL;
}


void CPickupManager::DeleteAll ( void )
{
    while ( m_List.size () > 0 )
    {
        delete *m_List.begin ();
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
