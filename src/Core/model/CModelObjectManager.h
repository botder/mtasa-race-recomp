/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModelObjectManager.h
*  PURPOSE:     List of drawn objects
*
*****************************************************************************/

#ifndef __CMODELOBJECTMANAGER_H
#define __CMODELOBJECTMANAGER_H

#include "../sdk/model/CModelObjectManagerInterface.h"
#include "CSpinningModelObject.h"

#include <list>

class CModelObjectManager : public CModelObjectManagerInterface
{
public:
    CModelObjectManager ( void );
    ~CModelObjectManager ( void );

    CModelObjectInterface* Create ( unsigned long ulModelID );
    void Destroy ( CModelObjectInterface* pObject );
    void DestroyAll ( void );

    unsigned int Count ( void );
    void Draw ( void );

private:
    std::list < CSpinningModelObject* > m_Objects;
};

#endif
