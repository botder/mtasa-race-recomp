/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModelObjectBase.h
*  PURPOSE:     Base class of drawn objects
*
*****************************************************************************/

#ifndef __CMODELOBJECTBASE_H
#define __CMODELOBJECTBASE_H

#include "../sdk/game/CVector.h"

// Has the functions of CModelObjectInterface again, but is not derived from it: the original has a second virtual table
class CModelObjectBase
{
public:
    virtual ~CModelObjectBase ( void ) {}

    virtual bool IsVisible ( void ) = 0;
    virtual void SetVisible ( bool bVisible ) = 0;
    virtual void GetPosition ( CVector& vecPosition ) = 0;
    virtual void SetPosition ( const CVector& vecPosition ) = 0;
    virtual void GetRotation ( CVector& vecRotation ) = 0;
    virtual void SetRotation ( const CVector& vecRotation ) = 0;

    virtual void Draw ( void ) = 0;
};

#endif
