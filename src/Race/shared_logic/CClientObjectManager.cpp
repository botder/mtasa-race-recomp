#include "StdInc.h"

CClientObject* CClientObjectManager::Create ( unsigned long ulModelID, unsigned long ulID )
{
    return new CClientObject ( m_pManager, m_pLists, ulModelID, ulID );
}


bool CClientObjectManager::IsValidModel ( unsigned long ulModelID )
{
    if ( ulModelID >= 615 && ulModelID <= 18630 && ulModelID != 1373 && ulModelID != 3118 && ulModelID != 3553 )
    {
        CModelInfo* pModelInfo = g_pGame->GetModelInfo ( ulModelID );
        if ( pModelInfo ) return true; else return false;
    }
    return false;
}


void CClientObjectManager::LoadInRange ( const CVector& vecPosition, float fRange )
{
    CVector vecObjectPosition;
    list < CClientObject* > ::iterator iter = m_pList->begin ();
    for ( ; iter != m_pList->end (); iter++ )
    {
        CClientObject* pObject = *iter;

        float fRadius = 0;
        CBoundingBox* pBoundingBox = pObject->GetBoundingBox ();
        if ( pBoundingBox )
        {
            fRadius = pBoundingBox->fRadius;
        }

        pObject->GetPosition ( vecObjectPosition );
        if ( IsPointNearPoint3D ( vecObjectPosition, vecPosition, fRange - fRadius ) )
        {
            pObject->Create ( true );
        }
    }
}


CClientObjectManager::CClientObjectManager ( CClientManager* pManager, SClientLists* pLists )
{
    m_pManager = pManager;
    m_pLists = pLists;
    m_pList = new list < CClientObject* >;
    m_pLists->pObjects = m_pList;
}


CClientObjectManager::~CClientObjectManager ( void )
{
    DeleteAll ();
    delete m_pList;
    m_pLists->pObjects = NULL;
}


void CClientObjectManager::DeleteAll ( void )
{
    while ( m_pList->size () > 0 )
    {
        delete *m_pList->begin ();
    }
}
