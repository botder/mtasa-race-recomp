/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CDirect3DHook8.h
*  PURPOSE:     Header file for Direct3D 8 hooker class
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CDIRECT3DHOOK8_H
#define __CDIRECT3DHOOK8_H

#include "CDirectXHook.h"
#include "CSingleton.h"

class CDirect3DHook8 : public CDirectXHook, public CSingleton < CDirect3DHook8 >
{
public:

                                    CDirect3DHook8      ( );
                                   ~CDirect3DHook8      ( );
    // Hook routines.
    static  IUnknown *  __stdcall   API_Direct3DCreate8 ( UINT SDKVersion );

    // Hook utilities.
            bool                    ApplyHook           ( );
            bool                    RemoveHook          ( );

    pDirect3DCreate     m_pfnDirect3DCreate8;

};

#endif
