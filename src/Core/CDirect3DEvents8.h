/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CDirect3DEvents8.h
*  PURPOSE:     Header file for Direct3D 8 events class
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CDIRECT3DEVENTS8_H
#define __CDIRECT3DEVENTS8_H

#include <d3d8.h>

class CDirect3DEvents8
{
    public:

    static void __stdcall   OnDirect3DDeviceCreate  ( IDirect3DDevice8 *pDevice );
    static void __stdcall   OnDirect3DDeviceDestroy ( IDirect3DDevice8 *pDevice );

    static void __stdcall   OnBeginScene            ( IDirect3DDevice8 *pDevice );
    static void __stdcall   OnEndScene              ( IDirect3DDevice8 *pDevice );

    static void __stdcall   OnInvalidate            ( IDirect3DDevice8 *pDevice );
    static void __stdcall   OnRestore               ( IDirect3DDevice8 *pDevice );
};

#endif
