/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModelManager.h
*  PURPOSE:     List of loaded models
*
*****************************************************************************/

#ifndef __CMODELMANAGER_H
#define __CMODELMANAGER_H

#include "../sdk/model/CModelManagerInterface.h"
#include "CModel.h"

#include <list>

class CModelManager : public CModelManagerInterface
{
public:
    CModelManager ( IDirect3DDevice9* pDevice );
    ~CModelManager ( void );

    unsigned long Load ( const char* szFilename, const char* szName );
    unsigned long GetModelID ( const char* szName );
    void Remove ( unsigned long ulModelID );
    void RemoveAll ( void );

    virtual void ReleaseTextures ( void );
    virtual void ReloadTextures ( void );
    virtual void BeginDraw ( void );
    virtual void EndDraw ( void );

private:
    IDirect3DDevice9* m_pDevice;
    std::list < CModel* > m_Models;
};

#endif
