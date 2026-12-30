#include "StdInc.h"

bool CRepairPickup::Use ( unsigned char ucPlayerID )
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
                pVehicle->Fix ();
                return true;
            }
        }
    }

    return false;
}


void CRepairPickup::SetPosition ( const CVector& vecPosition )
{
    if ( m_pObject )
    {
        m_pObject->SetPosition ( const_cast < CVector* > ( &vecPosition ) );
    }

    m_vecPosition = vecPosition;
}


void CRepairPickup::SetVisible ( bool bVisible )
{
    if ( m_pObject )
    {
        m_pObject->SetVisible ( bVisible );
    }

    m_bVisible = bVisible;
}


CRepairPickup::~CRepairPickup ( void )
{
    if ( m_pObject )
    {
        m_pManager->GetModelObjects ()->Destroy ( m_pObject );
    }

    m_pList->remove ( this );
}


CRepairPickup::CRepairPickup ( CClientManager* pManager, list < CPickup* >* pList, unsigned long ulID, const CVector& vecPosition )
{
    m_pManager = pManager;
    m_pList = pList;
    m_ulID = ulID;
    m_vecPosition = vecPosition;
    m_bVisible = true;
    m_bUnknown24 = false;

    unsigned long ulModelID = pManager->GetModelNames ()->GetModelID ( "repair" );
    if ( ulModelID )
    {
        m_pObject = m_pManager->GetModelObjects ()->Create ( ulModelID );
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

    m_pList->push_back ( this );
}
