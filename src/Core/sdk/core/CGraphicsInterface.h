/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/core/CGraphicsInterface.h
*  PURPOSE:     Graphics interface
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CGRAPHICSINTERFACE_H
#define __CGRAPHICSINTERFACE_H

class CGraphicsInterface
{
public:
    virtual void            BeginDrawing        ( void ) = 0;
    virtual void            EndDrawing          ( void ) = 0;

    virtual int             GetTextExtent       ( const char* szText, float fScale ) = 0;
    virtual int             GetTextHeight       ( float fScale ) = 0;

    virtual void            DrawText            ( int iLeft, int iTop, int iRight, int iBottom, unsigned long ulColor, const char* szText, float fScale, unsigned long ulFormat ) = 0;
    virtual void            DrawText2D          ( int iX, int iY, unsigned long ulColor, const char* szText, float fScale ) = 0;
    virtual void            DrawText3D          ( float fX, float fY, float fZ, unsigned long ulColor, const char* szText, float fScale ) = 0;
    virtual void            DrawLine            ( float fX1, float fY1, float fZ1, float fX2, float fY2, float fZ2, unsigned long ulColor ) = 0;
    virtual void            Render3DSprite      ( float fX, float fY, float fZ, float fScale, unsigned long ulColor ) = 0;

    virtual unsigned int    GetViewportWidth    ( void ) = 0;
    virtual unsigned int    GetViewportHeight   ( void ) = 0;
};

#endif
