/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/model/CModelObjectInterface.h
*  PURPOSE:     Interface of an object that is drawn with a model
*
*****************************************************************************/

#ifndef __CMODELOBJECTINTERFACE_H
#define __CMODELOBJECTINTERFACE_H

#include "../game/CVector.h"

class CModelObjectInterface
{
public:
    virtual ~CModelObjectInterface ( void ) {}

    virtual bool IsVisible ( void ) = 0;
    virtual void SetVisible ( bool bVisible ) = 0;
    virtual void GetPosition ( CVector& vecPosition ) = 0;
    virtual void SetPosition ( const CVector& vecPosition ) = 0;
    virtual void GetRotation ( CVector& vecRotation ) = 0;
    virtual void SetRotation ( const CVector& vecRotation ) = 0;
};

#endif
