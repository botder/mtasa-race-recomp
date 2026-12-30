/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CSpinningModelObject.h
*  PURPOSE:     Object that turns around and changes its size
*
*****************************************************************************/

#ifndef __CSPINNINGMODELOBJECT_H
#define __CSPINNINGMODELOBJECT_H

#include "../sdk/model/CModelObjectInterface.h"
#include "CModelBase.h"
#include "CModelObjectBase.h"

class CSpinningModelObject : public CModelObjectInterface, public CModelObjectBase
{
public:
    CSpinningModelObject ( CModelBase* pModel );
    ~CSpinningModelObject ( void ) {}

    bool IsVisible ( void );
    void SetVisible ( bool bVisible );
    void GetPosition ( CVector& vecPosition );
    void SetPosition ( const CVector& vecPosition );
    void GetRotation ( CVector& vecRotation );
    void SetRotation ( const CVector& vecRotation );

    void Draw ( void );

private:
    float m_fTime;
    CModelBase* m_pModel;
    bool m_bVisible;
    CVector m_vecPosition;
    CVector m_vecRotation;
};

#endif
