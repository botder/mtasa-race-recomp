#include "StdInc.h"

bool CNitroPickup::Use ( unsigned char ucPlayerID )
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
                int iUpgrade;
                if ( m_ulNitroType == 0 )
                {
                    iUpgrade = 1009;
                }
                else
                {
                    iUpgrade = m_ulNitroType == 1 ? 1010 : 1009;
                }

                if ( pVehicle->IsUpgradeCompatible ( iUpgrade ) )
                {
                    pVehicle->AddUpgrade ( iUpgrade );
                    return true;
                }
            }
        }
    }

    return false;
}


void CNitroPickup::SetPosition ( const CVector& vecPosition )
{
    if ( m_pObject )
    {
        m_pObject->SetPosition ( const_cast < CVector* > ( &vecPosition ) );
    }

    m_vecPosition = vecPosition;
}


void CNitroPickup::SetVisible ( bool bVisible )
{
    if ( m_pObject )
    {
        m_pObject->SetVisible ( bVisible );
    }

    m_bVisible = bVisible;
}


CNitroPickup::~CNitroPickup ( void )
{
    if ( m_pObject )
    {
        m_pManager->GetModelObjects ()->Destroy ( m_pObject );
    }

    m_pList->remove ( this );
}


CNitroPickup::CNitroPickup ( CClientManager* pManager, list < CPickup* >* pList, unsigned long ulID, const CVector& vecPosition, unsigned long ulNitroType )
{
    m_pManager = pManager;
    m_pList = pList;
    m_ulID = ulID;
    m_vecPosition = vecPosition;
    m_ulNitroType = ulNitroType;
    m_bVisible = true;

    unsigned long ulModelID = pManager->GetModelNames ()->GetModelID ( "nitro" );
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
