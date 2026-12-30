/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        model/CModelManager.cpp
*  PURPOSE:     List of loaded models
*
*****************************************************************************/

#include "CModelManager.h"

#include <string.h>

CModelManager::CModelManager ( IDirect3DDevice9* pDevice )
{
    m_pDevice = pDevice;
}


CModelManager::~CModelManager ( void )
{
    RemoveAll ();
}


unsigned long CModelManager::Load ( const char* szFilename, const char* szName )
{
    CModel* pModel = new CModel ( m_pDevice );
    if ( pModel->Load ( szFilename ) )
    {
        pModel->SetName ( szName );
        m_Models.push_back ( pModel );
        return reinterpret_cast < unsigned long > ( pModel );
    }

    delete pModel;
    return 0;
}


unsigned long CModelManager::GetModelID ( const char* szName )
{
    std::list < CModel* > ::const_iterator iter = m_Models.begin ();
    for ( ; iter != m_Models.end (); iter++ )
    {
        const char* szModelName = (*iter)->GetName ();
        if ( szModelName && strcmp ( szModelName, szName ) == 0 )
        {
            return reinterpret_cast < unsigned long > ( *iter );
        }
    }

    return 0;
}


void CModelManager::Remove ( unsigned long ulModelID )
{
    if ( ulModelID )
    {
        // The original frees the memory without calling the destructor
        m_Models.remove ( reinterpret_cast < CModel* > ( ulModelID ) );
        delete reinterpret_cast < void* > ( ulModelID );
    }
}


void CModelManager::RemoveAll ( void )
{
    std::list < CModel* > ::const_iterator iter = m_Models.begin ();
    for ( ; iter != m_Models.end (); iter++ )
    {
        delete *iter;
    }

    m_Models.clear ();
}


void CModelManager::ReleaseTextures ( void )
{
    std::list < CModel* > ::const_iterator iter = m_Models.begin ();
    for ( ; iter != m_Models.end (); iter++ )
    {
        (*iter)->ReleaseTextures ();
    }
}


void CModelManager::ReloadTextures ( void )
{
    std::list < CModel* > ::const_iterator iter = m_Models.begin ();
    for ( ; iter != m_Models.end (); iter++ )
    {
        (*iter)->ReloadTextures ();
    }
}


void CModelManager::BeginDraw ( void )
{
    m_pDevice->SetRenderState ( D3DRS_CULLMODE, D3DCULL_CCW );
    m_pDevice->SetRenderState ( D3DRS_ZENABLE, D3DZB_TRUE );
    m_pDevice->SetRenderState ( D3DRS_ZWRITEENABLE, TRUE );
    m_pDevice->SetRenderState ( D3DRS_ZFUNC, D3DCMP_LESSEQUAL );
    m_pDevice->SetRenderState ( D3DRS_CLIPPLANEENABLE, 0 );
    m_pDevice->SetRenderState ( D3DRS_LIGHTING, FALSE );
    m_pDevice->SetRenderState ( D3DRS_FOGENABLE, FALSE );
    m_pDevice->SetRenderState ( D3DRS_RANGEFOGENABLE, FALSE );
    m_pDevice->SetRenderState ( D3DRS_SPECULARENABLE, TRUE );
    m_pDevice->LightEnable ( 0, TRUE );

    m_pDevice->SetTextureStageState ( 0, D3DTSS_COLOROP, D3DTOP_MODULATE );
    m_pDevice->SetTextureStageState ( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
    m_pDevice->SetTextureStageState ( 0, D3DTSS_COLORARG2, D3DTA_CURRENT );

    m_pDevice->SetSamplerState ( 0, D3DSAMP_MAGFILTER, D3DTEXF_POINT );
    m_pDevice->SetSamplerState ( 0, D3DSAMP_MINFILTER, D3DTEXF_POINT );
    m_pDevice->SetSamplerState ( 0, D3DSAMP_MIPFILTER, D3DTEXF_NONE );
    m_pDevice->SetSamplerState ( 0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP );
    m_pDevice->SetSamplerState ( 0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP );
}


void CModelManager::EndDraw ( void )
{
    m_pDevice->LightEnable ( 0, FALSE );
    m_pDevice->SetRenderState ( D3DRS_CULLMODE, D3DCULL_NONE );
}
