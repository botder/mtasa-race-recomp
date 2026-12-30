/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/model/CModelObjectManagerInterface.h
*  PURPOSE:     Interface of the list of drawn objects
*
*****************************************************************************/

#ifndef __CMODELOBJECTMANAGERINTERFACE_H
#define __CMODELOBJECTMANAGERINTERFACE_H

#include "CModelObjectInterface.h"

class CModelObjectManagerInterface
{
public:
    virtual ~CModelObjectManagerInterface ( void ) {}

    virtual CModelObjectInterface* Create ( unsigned long ulModelID ) = 0;
    virtual void Destroy ( CModelObjectInterface* pObject ) = 0;
    virtual void DestroyAll ( void ) = 0;
};

#endif
