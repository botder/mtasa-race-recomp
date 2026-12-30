/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CSpinningModelObject.cpp
*  PURPOSE:     Object that turns around and changes its size
*
*****************************************************************************/

#include "CSpinningModelObject.h"

#include <string.h>

CSpinningModelObject::CSpinningModelObject ( CModelBase* pModel )
{
    m_pModel = pModel;
    m_bVisible = true;
    memset ( &m_vecRotation, 0, sizeof ( m_vecRotation ) );
    memset ( &m_vecPosition, 0, sizeof ( m_vecPosition ) );
    m_fTime = 0;
}


bool CSpinningModelObject::IsVisible ( void )
{
    return m_bVisible;
}


void CSpinningModelObject::SetVisible ( bool bVisible )
{
    m_bVisible = bVisible;
}


void CSpinningModelObject::GetPosition ( CVector& vecPosition )
{
    vecPosition = m_vecPosition;
}


void CSpinningModelObject::SetPosition ( const CVector& vecPosition )
{
    m_vecPosition = vecPosition;
}


void CSpinningModelObject::GetRotation ( CVector& vecRotation )
{
    vecRotation = m_vecRotation;
}


void CSpinningModelObject::SetRotation ( const CVector& vecRotation )
{
    m_vecRotation = vecRotation;
}


void CSpinningModelObject::Draw ( void )
{
    m_fTime += 0.05f;
    m_vecRotation.fZ += 0.05f;

    if ( m_pModel && m_bVisible )
    {
        m_pModel->Draw ( m_vecPosition, m_vecRotation, m_fTime );
    }
}
