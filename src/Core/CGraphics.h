/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CGraphics.h
*  PURPOSE:     Drawing functions for mods
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CGRAPHICS_H
#define __CGRAPHICS_H

#include <core/CGraphicsInterface.h>
#include "CSingleton.h"

class CLocalGUI;

class CGraphics : public CGraphicsInterface
{
public:
                        CGraphics           ( CLocalGUI* pGUI );
                        ~CGraphics          ( void );

    void                BeginDrawing        ( void );
    void                EndDrawing          ( void );

    int                 GetTextExtent       ( const char* szText, float fScale );
    int                 GetTextHeight       ( float fScale );

    void                DrawText            ( int iLeft, int iTop, int iRight, int iBottom, unsigned long ulColor, const char* szText, float fScale, unsigned long ulFormat );
    void                DrawText2D          ( int iX, int iY, unsigned long ulColor, const char* szText, float fScale );
    void                DrawText3D          ( float fX, float fY, float fZ, unsigned long ulColor, const char* szText, float fScale );
    void                DrawLine            ( float fX1, float fY1, float fZ1, float fX2, float fY2, float fZ2, unsigned long ulColor );
    void                Render3DSprite      ( float fX, float fY, float fZ, float fScale, unsigned long ulColor );

    unsigned int        GetViewportWidth    ( void );
    unsigned int        GetViewportHeight   ( void );

private:
    inline void         BeginSingleDrawing  ( void );
    inline void         EndSingleDrawing    ( void );

    CLocalGUI*          m_pGUI;             // +0x04
    CEGUI::Font*        m_pFont;            // +0x08
    bool                m_bIsDrawing;       // +0x0c
};

#endif
