/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModel.cpp
*  PURPOSE:     Model from a DirectX mesh file
*
*****************************************************************************/

#include "CModel.h"

#include <math.h>
#include <string.h>
#include <new>


CModel::CModel ( IDirect3DDevice9* pDevice )
{
    m_pDevice = pDevice;
    m_szName = NULL;
    m_szFilename = NULL;
    m_pMesh = NULL;
    m_pMaterials = NULL;
    m_ppTextures = NULL;
    m_dwMaterials = 0;
    m_ulUnknown = 0;
}


bool CModel::Load ( const char* szFilename )
{
    if ( m_szFilename )
        delete [] m_szFilename;

    m_szFilename = new char [ strlen ( szFilename ) + 1 ];
    strcpy ( m_szFilename, szFilename );

    ID3DXBuffer* pMaterialBuffer;
    if ( D3DXLoadMeshFromX ( szFilename, D3DXMESH_MANAGED, m_pDevice, NULL, &pMaterialBuffer, NULL, &m_dwMaterials, &m_pMesh ) == D3D_OK )
    {
        m_pFileMaterials = static_cast < D3DXMATERIAL* > ( pMaterialBuffer->GetBufferPointer () );
        m_pMaterials = new D3DMATERIAL9 [ m_dwMaterials ];
        m_ppTextures = new IDirect3DTexture9* [ m_dwMaterials ];

        for ( unsigned int i = 0; i < m_dwMaterials; i++ )
        {
            // The file has no ambient color
            m_pMaterials [ i ] = m_pFileMaterials [ i ].MatD3D;
            m_pMaterials [ i ].Ambient = m_pMaterials [ i ].Diffuse;
            m_ppTextures [ i ] = NULL;

            if ( m_pFileMaterials [ i ].pTextureFilename )
            {
                // The textures are in the directory of the model
                char szPath [ MAX_PATH + 1 ];
                strncpy ( szPath, szFilename, MAX_PATH );

                char* szEnd = strrchr ( szPath, '/' );
                if ( !szEnd )
                    szEnd = strrchr ( szPath, '\\' );

                if ( szEnd )
                {
                    *szEnd = 0;
                    strcat ( szPath, "/" );
                    strcat ( szPath, m_pFileMaterials [ i ].pTextureFilename );
                    D3DXCreateTextureFromFile ( m_pDevice, szPath, &m_ppTextures [ i ] );
                }
            }
        }

        return true;
    }

    return false;
}


void CModel::SetName ( const char* szName )
{
    if ( m_szName )
        delete [] m_szName;

    m_szName = new char [ strlen ( szName ) + 1 ];
    strcpy ( m_szName, szName );
}


void CModel::GetName ( char* szName )
{
    if ( m_szName )
        strcpy ( szName, m_szName );
    else
        szName [ 0 ] = 0;
}


void CModel::ReleaseTextures ( void )
{
    for ( unsigned int i = 0; i < m_dwMaterials; i++ )
    {
        if ( m_ppTextures [ i ] )
        {
            m_ppTextures [ i ]->Release ();
            m_ppTextures [ i ] = NULL;
        }
    }
}


void CModel::ReloadTextures ( void )
{
    if ( m_szFilename )
    {
        for ( unsigned int i = 0; i < m_dwMaterials; i++ )
        {
            if ( m_pFileMaterials [ i ].pTextureFilename )
            {
                char szPath [ MAX_PATH + 1 ];
                strncpy ( szPath, m_szFilename, MAX_PATH );

                char* szEnd = strrchr ( szPath, '/' );
                if ( !szEnd )
                    szEnd = strrchr ( szPath, '\\' );

                if ( szEnd )
                {
                    *szEnd = 0;
                    strcat ( szPath, "/" );
                    strcat ( szPath, m_pFileMaterials [ i ].pTextureFilename );
                    D3DXCreateTextureFromFile ( m_pDevice, szPath, &m_ppTextures [ i ] );
                }
            }
        }
    }
}


CModel::~CModel ( void )
{
    if ( m_szName )
        delete [] m_szName;

    if ( m_szFilename )
        delete [] m_szFilename;

    if ( m_pMaterials )
        delete [] m_pMaterials;

    if ( m_ppTextures )
    {
        for ( unsigned int i = 0; i < m_dwMaterials; i++ )
        {
            m_ppTextures [ i ]->Release ();
        }

        delete [] m_ppTextures;
    }

    if ( m_pMesh )
        m_pMesh->Release ();
}


void CModel::Draw ( const CVector& vecPosition, const CVector& vecRotation, float fTime )
{
    if ( m_pMesh )
    {
        D3DXMATRIX matRotationX, matRotationY, matRotationZ, matScale, matTranslation;
        D3DXMatrixRotationX ( &matRotationX, vecRotation.fX + D3DX_PI / 2 );
        D3DXMatrixRotationY ( &matRotationY, vecRotation.fY + D3DX_PI / 2 );
        D3DXMatrixRotationZ ( &matRotationZ, vecRotation.fZ );

        // Let it grow and shrink
        float fScale = 1.5 - fabs ( cos ( fTime * 4 ) ) * ( 1.0f / 3.0f );
        D3DXMatrixScaling ( &matScale, fScale, fScale, fScale );
        D3DXMatrixTranslation ( &matTranslation, vecPosition.fX, vecPosition.fY, vecPosition.fZ );

        D3DXMATRIX matWorld = matScale * matRotationY * matRotationX * matRotationZ * matTranslation;
        m_pDevice->SetTransform ( D3DTS_WORLD, &matWorld );

        if ( m_pMaterials && m_ppTextures )
        {
            for ( unsigned int i = 0; i < m_dwMaterials; i++ )
            {
                m_pDevice->SetMaterial ( &m_pMaterials [ i ] );
                if ( m_ppTextures [ i ] )
                    m_pDevice->SetTexture ( 0, m_ppTextures [ i ] );

                m_pMesh->DrawSubset ( i );
            }
        }
    }
}
