/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModelObjectManager.cpp
*  PURPOSE:     List of drawn objects
*
*****************************************************************************/

#include "CModelObjectManager.h"

CModelObjectManager::CModelObjectManager ( void )
{
}


CModelObjectManager::~CModelObjectManager ( void )
{
    DestroyAll ();
}


CModelObjectInterface* CModelObjectManager::Create ( unsigned long ulModelID )
{
    CSpinningModelObject* pObject = new CSpinningModelObject ( reinterpret_cast < CModelBase* > ( ulModelID ) );
    m_Objects.push_back ( pObject );
    return pObject;
}


void CModelObjectManager::Destroy ( CModelObjectInterface* pObject )
{
    if ( pObject )
    {
        m_Objects.remove ( static_cast < CSpinningModelObject* > ( pObject ) );
        delete pObject;
    }
}


void CModelObjectManager::Draw ( void )
{
    std::list < CSpinningModelObject* > ::const_iterator iter = m_Objects.begin ();
    for ( ; iter != m_Objects.end (); iter++ )
    {
        (*iter)->Draw ();
    }
}


void CModelObjectManager::DestroyAll ( void )
{
    std::list < CSpinningModelObject* > ::const_iterator iter = m_Objects.begin ();
    for ( ; iter != m_Objects.end (); iter++ )
    {
        delete *iter;
    }

    m_Objects.clear ();
}


unsigned int CModelObjectManager::Count ( void )
{
    return m_Objects.size ();
}
