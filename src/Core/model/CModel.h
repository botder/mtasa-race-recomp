/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModel.h
*  PURPOSE:     Model from a DirectX mesh file
*
*****************************************************************************/

#ifndef __CMODEL_H
#define __CMODEL_H

#include "CModelBase.h"
#include <d3dx9.h>

class CModel : public CModelBase
{
public:
    CModel ( IDirect3DDevice9* pDevice );

    bool Load ( const char* szFilename );
    void SetName ( const char* szName );
    const char* GetName ( void ) { return m_szName; }
    void GetName ( char* szName );
    ~CModel ( void );
    void Draw ( const CVector& vecPosition, const CVector& vecRotation, float fTime );
    void ReleaseTextures ( void );
    void ReloadTextures ( void );

private:
    IDirect3DDevice9* m_pDevice;
    char* m_szName;
    char* m_szFilename;
    unsigned long m_ulUnknown;    // Set to 0 and not used otherwise
    ID3DXMesh* m_pMesh;
    D3DMATERIAL9* m_pMaterials;
    IDirect3DTexture9** m_ppTextures;
    D3DXMATERIAL* m_pFileMaterials;
    DWORD m_dwMaterials;
};

#endif
