/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CProxyDirect3DDevice8.cpp
*  PURPOSE:     Direct3D 8 device proxy
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

// The singleton checks of this file are not in the original
#define NDEBUG

#include "CProxyDirect3DDevice8.h"
#include "CDirect3DEvents8.h"
#include "CMessageLoopHook.h"


ULONG       CProxyDirect3DDevice8::AddRef ( VOID )
{
    // Incrase refcount.
    m_dwRefCount++;

    return m_pDevice->AddRef ( );
}


HRESULT     CProxyDirect3DDevice8::TestCooperativeLevel ( VOID )
{
    return m_pDevice->TestCooperativeLevel ( );
}


UINT        CProxyDirect3DDevice8::GetAvailableTextureMem ( VOID )
{
    return m_pDevice->GetAvailableTextureMem ( );
}


HRESULT     CProxyDirect3DDevice8::ResourceManagerDiscardBytes ( DWORD Bytes )
{
    return m_pDevice->ResourceManagerDiscardBytes ( Bytes );
}


HRESULT     CProxyDirect3DDevice8::GetDirect3D ( IDirect3D8** ppD3D8 )
{
    return m_pDevice->GetDirect3D ( ppD3D8 );
}


HRESULT     CProxyDirect3DDevice8::GetDeviceCaps ( D3DCAPS8* pCaps )
{
    return m_pDevice->GetDeviceCaps ( pCaps );
}


HRESULT     CProxyDirect3DDevice8::GetDisplayMode ( D3DDISPLAYMODE* pMode )
{
    return m_pDevice->GetDisplayMode ( pMode );
}


HRESULT     CProxyDirect3DDevice8::GetCreationParameters ( D3DDEVICE_CREATION_PARAMETERS *pParameters )
{
    return m_pDevice->GetCreationParameters ( pParameters );
}


BOOL        CProxyDirect3DDevice8::ShowCursor ( BOOL bShow )
{
    return m_pDevice->ShowCursor ( bShow );
}


CProxyDirect3DDevice8::~CProxyDirect3DDevice8 ( )
{
}


HRESULT     CProxyDirect3DDevice8::QueryInterface ( REFIID riid, void** ppvObj )
{
    return m_pDevice->QueryInterface ( riid, ppvObj );
}


HRESULT     CProxyDirect3DDevice8::Reset ( D3DPRESENT_PARAMETERS* pPresentationParameters )
{
    HRESULT hResult;

    // Call our event handler.
    CDirect3DEvents8::OnInvalidate ( m_pDevice );

    // Call the real reset routine.
    hResult = m_pDevice->Reset ( pPresentationParameters );

    // Call our event handler.
    CDirect3DEvents8::OnRestore ( m_pDevice );

    return hResult;
}


HRESULT     CProxyDirect3DDevice8::GetRasterStatus ( D3DRASTER_STATUS* pRasterStatus )
{
    return m_pDevice->GetRasterStatus ( pRasterStatus );
}


HRESULT     CProxyDirect3DDevice8::CreateCubeTexture ( UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture8** ppCubeTexture )
{
    return m_pDevice->CreateCubeTexture ( EdgeLength, Levels, Usage, Format, Pool, ppCubeTexture );
}


HRESULT     CProxyDirect3DDevice8::CreateVertexBuffer ( UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer8** ppVertexBuffer )
{
    return m_pDevice->CreateVertexBuffer ( Length, Usage, FVF, Pool, ppVertexBuffer );
}


HRESULT     CProxyDirect3DDevice8::GetRenderTarget ( IDirect3DSurface8** ppRenderTarget )
{
    return m_pDevice->GetRenderTarget ( ppRenderTarget );
}


HRESULT     CProxyDirect3DDevice8::GetDepthStencilSurface ( IDirect3DSurface8** ppZStencilSurface )
{
    return m_pDevice->GetDepthStencilSurface ( ppZStencilSurface );
}


HRESULT     CProxyDirect3DDevice8::BeginScene ( VOID )
{
    HRESULT hResult;

    // Call the real routine.
    hResult = m_pDevice->BeginScene ( );

    // Call our event handler.
    CDirect3DEvents8::OnBeginScene ( m_pDevice );

    return hResult;
}


HRESULT     CProxyDirect3DDevice8::EndScene ( VOID )
{
    // Call our event handler.
    CDirect3DEvents8::OnEndScene ( m_pDevice );

    // Call the real routine.
    return m_pDevice->EndScene ( );
}


HRESULT     CProxyDirect3DDevice8::Clear ( DWORD Count, CONST D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil )
{
    return m_pDevice->Clear ( Count, pRects, Flags, Color, Z, Stencil );
}


HRESULT     CProxyDirect3DDevice8::SetTransform ( D3DTRANSFORMSTATETYPE State, CONST D3DMATRIX* pMatrix )
{
    // Store the matrix
    m_Data.StoreTransform ( State, pMatrix );

    // Call original
    return m_pDevice->SetTransform ( State, pMatrix );
}


HRESULT     CProxyDirect3DDevice8::GetTransform ( D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix )
{
    return m_pDevice->GetTransform ( State, pMatrix );
}


HRESULT     CProxyDirect3DDevice8::MultiplyTransform ( D3DTRANSFORMSTATETYPE State, CONST D3DMATRIX* pMatrix )
{
    return m_pDevice->MultiplyTransform ( State, pMatrix );
}


HRESULT     CProxyDirect3DDevice8::SetViewport ( CONST D3DVIEWPORT8* pViewport )
{
    return m_pDevice->SetViewport ( pViewport );
}


HRESULT     CProxyDirect3DDevice8::GetViewport ( D3DVIEWPORT8* pViewport )
{
    // Store the viewport. The original does this here before the call, and not in SetViewport.
    m_Data.StoreViewport ( pViewport->X, pViewport->Y, pViewport->Width, pViewport->Height );

    // Call original
    return m_pDevice->GetViewport ( pViewport );
}


HRESULT     CProxyDirect3DDevice8::SetMaterial ( CONST D3DMATERIAL8* pMaterial )
{
    return m_pDevice->SetMaterial ( pMaterial );
}


HRESULT     CProxyDirect3DDevice8::GetMaterial ( D3DMATERIAL8* pMaterial )
{
    return m_pDevice->GetMaterial ( pMaterial );
}


HRESULT     CProxyDirect3DDevice8::SetLight ( DWORD Index, CONST D3DLIGHT8* pLight )
{
    return m_pDevice->SetLight ( Index, pLight );
}


HRESULT     CProxyDirect3DDevice8::GetLight ( DWORD Index, D3DLIGHT8* pLight )
{
    return m_pDevice->GetLight ( Index, pLight );
}


HRESULT     CProxyDirect3DDevice8::LightEnable ( DWORD Index, BOOL Enable )
{
    return m_pDevice->LightEnable ( Index, Enable );
}


HRESULT     CProxyDirect3DDevice8::GetLightEnable ( DWORD Index, BOOL* pEnable )
{
    return m_pDevice->GetLightEnable ( Index, pEnable );
}


HRESULT     CProxyDirect3DDevice8::SetClipPlane ( DWORD Index, CONST float* pPlane )
{
    return m_pDevice->SetClipPlane ( Index, pPlane );
}


HRESULT     CProxyDirect3DDevice8::GetClipPlane ( DWORD Index, float* pPlane )
{
    return m_pDevice->GetClipPlane ( Index, pPlane );
}


HRESULT     CProxyDirect3DDevice8::SetRenderState ( D3DRENDERSTATETYPE State, DWORD Value )
{
    return m_pDevice->SetRenderState ( State, Value );
}


HRESULT     CProxyDirect3DDevice8::GetRenderState ( D3DRENDERSTATETYPE State, DWORD* pValue )
{
    return m_pDevice->GetRenderState ( State, pValue );
}


HRESULT     CProxyDirect3DDevice8::BeginStateBlock ( VOID )
{
    return m_pDevice->BeginStateBlock ( );
}


HRESULT     CProxyDirect3DDevice8::EndStateBlock ( DWORD* pToken )
{
    return m_pDevice->EndStateBlock ( pToken );
}


HRESULT     CProxyDirect3DDevice8::ApplyStateBlock ( DWORD Token )
{
    return m_pDevice->ApplyStateBlock ( Token );
}


HRESULT     CProxyDirect3DDevice8::CaptureStateBlock ( DWORD Token )
{
    return m_pDevice->CaptureStateBlock ( Token );
}


HRESULT     CProxyDirect3DDevice8::DeleteStateBlock ( DWORD Token )
{
    return m_pDevice->DeleteStateBlock ( Token );
}


HRESULT     CProxyDirect3DDevice8::CreateStateBlock ( D3DSTATEBLOCKTYPE Type, DWORD* pToken )
{
    return m_pDevice->CreateStateBlock ( Type, pToken );
}


HRESULT     CProxyDirect3DDevice8::SetClipStatus ( CONST D3DCLIPSTATUS8* pClipStatus )
{
    return m_pDevice->SetClipStatus ( pClipStatus );
}


HRESULT     CProxyDirect3DDevice8::GetClipStatus ( D3DCLIPSTATUS8* pClipStatus )
{
    return m_pDevice->GetClipStatus ( pClipStatus );
}


HRESULT     CProxyDirect3DDevice8::GetTexture ( DWORD Stage, IDirect3DBaseTexture8** ppTexture )
{
    return m_pDevice->GetTexture ( Stage, ppTexture );
}


HRESULT     CProxyDirect3DDevice8::SetTexture ( DWORD Stage, IDirect3DBaseTexture8* pTexture )
{
    return m_pDevice->SetTexture ( Stage, pTexture );
}


HRESULT     CProxyDirect3DDevice8::GetTextureStageState ( DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue )
{
    return m_pDevice->GetTextureStageState ( Stage, Type, pValue );
}


HRESULT     CProxyDirect3DDevice8::SetTextureStageState ( DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value )
{
    return m_pDevice->SetTextureStageState ( Stage, Type, Value );
}


HRESULT     CProxyDirect3DDevice8::ValidateDevice ( DWORD* pNumPasses )
{
    return m_pDevice->ValidateDevice ( pNumPasses );
}


HRESULT     CProxyDirect3DDevice8::GetInfo ( DWORD DevInfoID, void* pDevInfoStruct, DWORD DevInfoStructSize )
{
    return m_pDevice->GetInfo ( DevInfoID, pDevInfoStruct, DevInfoStructSize );
}


HRESULT     CProxyDirect3DDevice8::SetPaletteEntries ( UINT PaletteNumber, CONST PALETTEENTRY* pEntries )
{
    return m_pDevice->SetPaletteEntries ( PaletteNumber, pEntries );
}


HRESULT     CProxyDirect3DDevice8::GetPaletteEntries ( UINT PaletteNumber, PALETTEENTRY* pEntries )
{
    return m_pDevice->GetPaletteEntries ( PaletteNumber, pEntries );
}


HRESULT     CProxyDirect3DDevice8::SetCurrentTexturePalette ( UINT PaletteNumber )
{
    return m_pDevice->SetCurrentTexturePalette ( PaletteNumber );
}


HRESULT     CProxyDirect3DDevice8::GetCurrentTexturePalette ( UINT *PaletteNumber )
{
    return m_pDevice->GetCurrentTexturePalette ( PaletteNumber );
}


HRESULT     CProxyDirect3DDevice8::DrawPrimitive ( D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount )
{
    return m_pDevice->DrawPrimitive ( PrimitiveType, StartVertex, PrimitiveCount );
}


HRESULT     CProxyDirect3DDevice8::DrawIndexedPrimitive ( D3DPRIMITIVETYPE PrimitiveType, UINT minIndex, UINT NumVertices, UINT startIndex, UINT primCount )
{
    return m_pDevice->DrawIndexedPrimitive ( PrimitiveType, minIndex, NumVertices, startIndex, primCount );
}


HRESULT     CProxyDirect3DDevice8::DrawPrimitiveUP ( D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride )
{
    return m_pDevice->DrawPrimitiveUP ( PrimitiveType, PrimitiveCount, pVertexStreamZeroData, VertexStreamZeroStride );
}


HRESULT     CProxyDirect3DDevice8::DrawIndexedPrimitiveUP ( D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertexIndices, UINT PrimitiveCount, CONST void* pIndexData, D3DFORMAT IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride )
{
    return m_pDevice->DrawIndexedPrimitiveUP ( PrimitiveType, MinVertexIndex, NumVertexIndices, PrimitiveCount, pIndexData, IndexDataFormat, pVertexStreamZeroData, VertexStreamZeroStride );
}


HRESULT     CProxyDirect3DDevice8::ProcessVertices ( UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer8* pDestBuffer, DWORD Flags )
{
    return m_pDevice->ProcessVertices ( SrcStartIndex, DestIndex, VertexCount, pDestBuffer, Flags );
}


HRESULT     CProxyDirect3DDevice8::CreateVertexShader ( CONST DWORD* pDeclaration, CONST DWORD* pFunction, DWORD* pHandle, DWORD Usage )
{
    return m_pDevice->CreateVertexShader ( pDeclaration, pFunction, pHandle, Usage );
}


HRESULT     CProxyDirect3DDevice8::SetVertexShader ( DWORD Handle )
{
    return m_pDevice->SetVertexShader ( Handle );
}


HRESULT     CProxyDirect3DDevice8::GetVertexShader ( DWORD* pHandle )
{
    return m_pDevice->GetVertexShader ( pHandle );
}


HRESULT     CProxyDirect3DDevice8::DeleteVertexShader ( DWORD Handle )
{
    return m_pDevice->DeleteVertexShader ( Handle );
}


HRESULT     CProxyDirect3DDevice8::SetVertexShaderConstant ( DWORD Register, CONST void* pConstantData, DWORD ConstantCount )
{
    return m_pDevice->SetVertexShaderConstant ( Register, pConstantData, ConstantCount );
}


HRESULT     CProxyDirect3DDevice8::GetVertexShaderConstant ( DWORD Register, void* pConstantData, DWORD ConstantCount )
{
    return m_pDevice->GetVertexShaderConstant ( Register, pConstantData, ConstantCount );
}


HRESULT     CProxyDirect3DDevice8::GetVertexShaderDeclaration ( DWORD Handle, void* pData, DWORD* pSizeOfData )
{
    return m_pDevice->GetVertexShaderDeclaration ( Handle, pData, pSizeOfData );
}


HRESULT     CProxyDirect3DDevice8::GetVertexShaderFunction ( DWORD Handle, void* pData, DWORD* pSizeOfData )
{
    return m_pDevice->GetVertexShaderFunction ( Handle, pData, pSizeOfData );
}


HRESULT     CProxyDirect3DDevice8::SetStreamSource ( UINT StreamNumber, IDirect3DVertexBuffer8* pStreamData, UINT Stride )
{
    return m_pDevice->SetStreamSource ( StreamNumber, pStreamData, Stride );
}


HRESULT     CProxyDirect3DDevice8::GetStreamSource ( UINT StreamNumber, IDirect3DVertexBuffer8** ppStreamData, UINT* pStride )
{
    return m_pDevice->GetStreamSource ( StreamNumber, ppStreamData, pStride );
}


HRESULT     CProxyDirect3DDevice8::SetIndices ( IDirect3DIndexBuffer8* pIndexData, UINT BaseVertexIndex )
{
    return m_pDevice->SetIndices ( pIndexData, BaseVertexIndex );
}


HRESULT     CProxyDirect3DDevice8::GetIndices ( IDirect3DIndexBuffer8** ppIndexData, UINT* pBaseVertexIndex )
{
    return m_pDevice->GetIndices ( ppIndexData, pBaseVertexIndex );
}


HRESULT     CProxyDirect3DDevice8::CreatePixelShader ( CONST DWORD* pFunction, DWORD* pHandle )
{
    return m_pDevice->CreatePixelShader ( pFunction, pHandle );
}


HRESULT     CProxyDirect3DDevice8::SetPixelShader ( DWORD Handle )
{
    return m_pDevice->SetPixelShader ( Handle );
}


HRESULT     CProxyDirect3DDevice8::GetPixelShader ( DWORD* pHandle )
{
    return m_pDevice->GetPixelShader ( pHandle );
}


HRESULT     CProxyDirect3DDevice8::DeletePixelShader ( DWORD Handle )
{
    return m_pDevice->DeletePixelShader ( Handle );
}


HRESULT     CProxyDirect3DDevice8::SetPixelShaderConstant ( DWORD Register, CONST void* pConstantData, DWORD ConstantCount )
{
    return m_pDevice->SetPixelShaderConstant ( Register, pConstantData, ConstantCount );
}


HRESULT     CProxyDirect3DDevice8::GetPixelShaderConstant ( DWORD Register, void* pConstantData, DWORD ConstantCount )
{
    return m_pDevice->GetPixelShaderConstant ( Register, pConstantData, ConstantCount );
}


HRESULT     CProxyDirect3DDevice8::GetPixelShaderFunction ( DWORD Handle, void* pData, DWORD* pSizeOfData )
{
    return m_pDevice->GetPixelShaderFunction ( Handle, pData, pSizeOfData );
}


HRESULT     CProxyDirect3DDevice8::DrawRectPatch ( UINT Handle, CONST float* pNumSegs, CONST D3DRECTPATCH_INFO* pRectPatchInfo )
{
    return m_pDevice->DrawRectPatch ( Handle, pNumSegs, pRectPatchInfo );
}


HRESULT     CProxyDirect3DDevice8::DrawTriPatch ( UINT Handle, CONST float* pNumSegs, CONST D3DTRIPATCH_INFO* pTriPatchInfo )
{
    return m_pDevice->DrawTriPatch ( Handle, pNumSegs, pTriPatchInfo );
}


HRESULT     CProxyDirect3DDevice8::DeletePatch ( UINT Handle )
{
    return m_pDevice->DeletePatch ( Handle );
}


ULONG       CProxyDirect3DDevice8::Release ( VOID )
{
    ULONG ulRefCount;

    m_dwRefCount -= 1;

    // Check to see if we should self-destruct
    if ( m_dwRefCount == 0 )
    {
        // Remove input hook
        CMessageLoopHook::GetSingleton ( ).RemoveHook ( );

        do
        {
            // Call device's release function and get refcount.
            ulRefCount = m_pDevice->Release ( );

        } while ( ulRefCount != 0 );

        delete this;
    }

    return m_dwRefCount;
}


CProxyDirect3DDevice8::CProxyDirect3DDevice8 ( IDirect3DDevice8* pInterface )
{
    m_pDevice       = pInterface;
    m_dwRefCount    = 1;

    // Call event handler
    CDirect3DEvents8::OnDirect3DDeviceCreate ( pInterface );

    // Apply input hook
    HWND hWindow = FindWindow ( NULL, "GTA: Vice City" );
    CMessageLoopHook::GetSingleton ( ).ApplyHook ( hWindow );
}


HRESULT     CProxyDirect3DDevice8::SetCursorProperties ( UINT XHotSpot, UINT YHotSpot, IDirect3DSurface8* pCursorBitmap )
{
    return m_pDevice->SetCursorProperties ( XHotSpot, YHotSpot, pCursorBitmap );
}


void        CProxyDirect3DDevice8::SetCursorPosition ( int X, int Y, DWORD Flags )
{
    m_pDevice->SetCursorPosition ( X, Y, Flags );
}


HRESULT     CProxyDirect3DDevice8::CreateAdditionalSwapChain ( D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain8** pSwapChain )
{
    return m_pDevice->CreateAdditionalSwapChain ( pPresentationParameters, pSwapChain );
}


HRESULT     CProxyDirect3DDevice8::Present ( CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion )
{
    return m_pDevice->Present ( pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion );
}


HRESULT     CProxyDirect3DDevice8::CreateTexture ( UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture8** ppTexture )
{
    return m_pDevice->CreateTexture ( Width, Height, Levels, Usage, Format, Pool, ppTexture );
}


HRESULT     CProxyDirect3DDevice8::CreateVolumeTexture ( UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture8** ppVolumeTexture )
{
    return m_pDevice->CreateVolumeTexture ( Width, Height, Depth, Levels, Usage, Format, Pool, ppVolumeTexture );
}


HRESULT     CProxyDirect3DDevice8::CreateRenderTarget ( UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, BOOL Lockable, IDirect3DSurface8** ppSurface )
{
    return m_pDevice->CreateRenderTarget ( Width, Height, Format, MultiSample, Lockable, ppSurface );
}


HRESULT     CProxyDirect3DDevice8::CreateDepthStencilSurface ( UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, IDirect3DSurface8** ppSurface )
{
    return m_pDevice->CreateDepthStencilSurface ( Width, Height, Format, MultiSample, ppSurface );
}


HRESULT     CProxyDirect3DDevice8::GetFrontBuffer ( IDirect3DSurface8* pDestSurface )
{
    return m_pDevice->GetFrontBuffer ( pDestSurface );
}


HRESULT     CProxyDirect3DDevice8::SetRenderTarget ( IDirect3DSurface8* pRenderTarget, IDirect3DSurface8* pNewZStencil )
{
    return m_pDevice->SetRenderTarget ( pRenderTarget, pNewZStencil );
}


HRESULT     CProxyDirect3DDevice8::GetBackBuffer ( UINT BackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface8** ppBackBuffer )
{
    return m_pDevice->GetBackBuffer ( BackBuffer, Type, ppBackBuffer );
}


void        CProxyDirect3DDevice8::SetGammaRamp ( DWORD Flags, CONST D3DGAMMARAMP* pRamp )
{
    m_pDevice->SetGammaRamp ( Flags, pRamp );
}


void        CProxyDirect3DDevice8::GetGammaRamp ( D3DGAMMARAMP* pRamp )
{
    m_pDevice->GetGammaRamp ( pRamp );
}


HRESULT     CProxyDirect3DDevice8::CreateIndexBuffer ( UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer8** ppIndexBuffer )
{
    return m_pDevice->CreateIndexBuffer ( Length, Usage, Format, Pool, ppIndexBuffer );
}


HRESULT     CProxyDirect3DDevice8::CreateImageSurface ( UINT Width, UINT Height, D3DFORMAT Format, IDirect3DSurface8** ppSurface )
{
    return m_pDevice->CreateImageSurface ( Width, Height, Format, ppSurface );
}


HRESULT     CProxyDirect3DDevice8::CopyRects ( IDirect3DSurface8* pSourceSurface, CONST RECT* pSourceRectsArray, UINT cRects, IDirect3DSurface8* pDestinationSurface, CONST POINT* pDestPointsArray )
{
    return m_pDevice->CopyRects ( pSourceSurface, pSourceRectsArray, cRects, pDestinationSurface, pDestPointsArray );
}


HRESULT     CProxyDirect3DDevice8::UpdateTexture ( IDirect3DBaseTexture8* pSourceTexture, IDirect3DBaseTexture8* pDestinationTexture )
{
    return m_pDevice->UpdateTexture ( pSourceTexture, pDestinationTexture );
}
