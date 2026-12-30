#include "StdInc.h"

inline void CClientObject::InvalidateInManager ( void )
{
    m_pManager->InvalidateEntity ( this );
}


void CClientObject::SetRotationDegrees ( int iX, int iY, int iZ )
{
    float fX = iX * 0.017453292f;
    float fY = iY * 0.017453292f;
    float fZ = iZ * 0.017453292f;
    if ( m_pObject )
    {
        m_pObject->SetOrientation ( fX, fY, fZ );
        m_pObject->ProcessCollision ();
        m_pObject->SetupLighting ();
    }

    m_vecRotation = CVector ( fX, fY, fZ );
}


void CClientObject::SetRotationRadians ( const CVector& vecRotation )
{
    if ( m_pObject )
    {
        m_pObject->SetOrientation ( vecRotation.fX, vecRotation.fY, vecRotation.fZ );
        m_pObject->ProcessCollision ();
    }

    m_vecRotation = vecRotation;
}


void CClientObject::SetOrientation ( const CVector& vecPosition, const CVector& vecRotation )
{
    m_vecPosition = vecPosition;
    m_vecRotation = vecRotation;
    UpdateStreamPosition ( vecPosition );

    if ( m_pObject )
    {
        m_pObject->Teleport ( vecPosition.fX, vecPosition.fY, vecPosition.fZ );
        m_pObject->SetOrientation ( vecRotation.fX, vecRotation.fY, vecRotation.fZ );
        m_pObject->ProcessCollision ();
        m_pObject->SetupLighting ();
    }
}


float CClientObject::GetDistanceFromCentreOfMassToBaseOfModel ( void )
{
    if ( m_pObject )
    {
        return m_pObject->GetDistanceFromCentreOfMassToBaseOfModel ();
    }

    return 0;
}


void CClientObject::SetVisible ( bool bVisible )
{
    if ( m_pObject )
    {
        m_pObject->SetVisible ( bVisible );
    }

    m_bVisible = bVisible;
}


void CClientObject::SetScale ( float fScale )
{
    if ( m_pObject )
    {
        m_pObject->SetScale ( fScale );
    }

    m_fScale = fScale;
}


void CClientObject::SetCollisionEnabled ( bool bCollisionEnabled )
{
    if ( m_pObject )
    {
        m_pObject->SetUsesCollision ( bCollisionEnabled );
    }

    m_bCollisionEnabled = bCollisionEnabled;
}


void CClientObject::RequestLoad ( void )
{
    if ( m_pModelInfo )
    {
        if ( m_pManager->GetModelRequestManager ()->Request ( m_usModelID, this ) )
        {
            Create ( false );
        }
    }
}


bool CClientObject::Create ( bool bBlocking )
{
    if ( !m_pObject && m_pModelInfo )
    {
        if ( bBlocking )
        {
            m_pModelInfo->Request ( TRUE, TRUE );
        }

        if ( m_pModelInfo->IsLoaded () )
        {
            CPools* pPools = g_pGame->GetPools ();
            if ( pPools && pPools->GetObjectCount () < 250 )
            {
                int iEntryInfoNodes = pPools->GetEntryInfoNodePool ()->GetNumberOfUsedSpaces ();
                int iSingleLinks = pPools->GetPtrNodeSingleLinkPool ()->GetNumberOfUsedSpaces ();
                int iDoubleLinks = pPools->GetPtrNodeDoubleLinkPool ()->GetNumberOfUsedSpaces ();
                if ( iEntryInfoNodes < 2300 && iSingleLinks < 70000 && iDoubleLinks < 3200 )
                {
                    m_pObject = g_pGame->GetPools ()->AddObject ( m_usModelID );
                    if ( m_pObject )
                    {
                        NotifyCreate ();
                        SetOrientation ( m_vecPosition, m_vecRotation );

                        if ( !m_bVisible ) SetVisible ( false );
                        if ( !m_bCollisionEnabled ) SetCollisionEnabled ( false );
                        if ( m_fScale != 1.0f ) SetScale ( m_fScale );

                        m_pManager->RestoreEntity ( this );
                        return true;
                    }
                }
            }
        }
        else
        {
            RequestLoad ();
        }
    }

    return false;
}


void CClientObject::ReCreate ( void )
{
    if ( m_pObject )
    {
        Destroy ();
        RequestLoad ();
    }
}


void CClientObject::SetModel ( unsigned short usModelID )
{
    m_usModelID = usModelID;
    m_usOriginalModelID = usModelID;

    if ( CClientObjectManager::IsValidModel ( usModelID ) )
    {
        m_pModelInfo = g_pGame->GetModelInfo ( usModelID );
        if ( m_pModelInfo )
        {
            m_pBoundingBox = m_pModelInfo->GetBoundingBox ();
        }
    }
    else
    {
        m_pModelInfo = NULL;
    }

    ReCreate ();
}


void CClientObject::SetPosition ( const CVector& vecPosition )
{
    m_vecPosition = vecPosition;
    UpdateStreamPosition ( vecPosition );

    if ( m_pObject )
    {
        CVector vecRotation;
        GetRotationRadians ( vecRotation );
        m_pObject->Teleport ( vecPosition.fX, vecPosition.fY, vecPosition.fZ );
        m_pObject->ProcessCollision ();
        m_pObject->SetupLighting ();
        SetRotationRadians ( vecRotation );
    }
}


void CClientObject::ModelRequestCallback ( unsigned short usModelID )
{
    if ( usModelID == m_usModelID )
    {
        Create ( false );
    }
}


void CClientObject::StreamIn ( void )
{
    if ( !m_bStreamedIn )
    {
        Create ( false );
    }
}


void CClientObject::StreamOut ( void )
{
    if ( m_bStreamedIn )
    {
        Destroy ();
    }
}


CClientObject::~CClientObject ( void )
{
    m_pManager->GetModelRequestManager ()->Cancel ( this );
    Destroy ();
    m_pLists->pObjects->remove ( this );
}


CClientObject::CClientObject ( CClientManager* pManager, SClientLists* pLists, unsigned short usModelID, unsigned long ulID )
{
    m_pManager = pManager;
    m_pLists = pLists;
    m_usModelID = usModelID;
    m_ulID = ulID;
    m_pObject = NULL;
    m_pModelInfo = NULL;
    m_pBoundingBox = NULL;
    m_usOriginalModelID = usModelID;
    m_bVisible = true;
    m_bUnknown45 = false;
    m_bCollisionEnabled = true;
    m_iUnknown48 = 100;
    m_fScale = 1.0f;

    if ( CClientObjectManager::IsValidModel ( usModelID ) )
    {
        m_pModelInfo = g_pGame->GetModelInfo ( usModelID );
        if ( m_pModelInfo )
        {
            m_pBoundingBox = m_pModelInfo->GetBoundingBox ();
        }
    }

    SetStreamer ( pManager->GetObjectStreamer ()->GetSectorManager () );
    pLists->pObjects->push_back ( this );
}
