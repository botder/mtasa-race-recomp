/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModelBase.h
*  PURPOSE:     Base class of models
*
*****************************************************************************/

#ifndef __CMODELBASE_H
#define __CMODELBASE_H

#include "../sdk/game/CVector.h"

class CModelBase
{
public:
    virtual bool Load ( const char* szFilename ) = 0;
    virtual void SetName ( const char* szName ) = 0;
    virtual const char* GetName ( void ) = 0;
    virtual void GetName ( char* szName ) = 0;
    virtual ~CModelBase ( void ) {}
    virtual void Draw ( const CVector& vecPosition, const CVector& vecRotation, float fTime ) = 0;
    virtual void ReleaseTextures ( void ) = 0;
    virtual void ReloadTextures ( void ) = 0;
};

#endif
