/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CObject.cpp
*  PURPOSE:     Map object
*
*****************************************************************************/

#include "StdInc.h"

void CObject::SetPosition ( const CVector& vecPosition )
{
    m_vecPosition = vecPosition;
}


void CObject::SetID ( unsigned short usID )
{
    m_usID = usID;
}


unsigned short CObject::GetModel ( void )
{
    return m_usModel;
}


void CObject::SetModel ( unsigned short usModel )
{
    m_usModel = usModel;
}


const CVector& CObject::GetPosition ( void )
{
    return m_vecPosition;
}


const CVector& CObject::GetRotation ( void )
{
    return m_vecRotation;
}


void CObject::SetRotation ( const CVector& vecRotation )
{
    m_vecRotation = vecRotation;
}


bool CObject::IsValidModel ( unsigned int uiModel )
{
    if ( uiModel < 615 || uiModel > 18630 || uiModel == 1373 || uiModel == 3118 || uiModel == 3553 )
        return false;

    return true;
}


CObject::CObject ( void )
{
    m_usID = 0;
    m_usModel = 0;
}


CObject::~CObject ( void )
{
}


unsigned short CObject::GetID ( void )
{
    return m_usID;
}
