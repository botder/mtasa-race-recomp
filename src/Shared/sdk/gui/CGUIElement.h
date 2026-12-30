/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIElement.h
*  PURPOSE:     Base class of all GUI elements
*
*****************************************************************************/

#ifndef __CGUIELEMENT_H
#define __CGUIELEMENT_H

#include "CGUITypes.h"

class CGUI;

// The derived classes add no virtual functions, and there is no virtual destructor: delete an element through its own class.
// The compiler puts overloads in reverse order into the virtual function table, so keep the order of the declarations.
class CGUIElement
{
    friend class CGUI;

public:
    virtual void            SetVisible              ( bool bVisible );                                  // +0x00
    virtual bool            IsVisible               ( void );

    virtual void            SetEnabled              ( bool bEnabled );                                  // +0x08
    virtual bool            IsEnabled               ( void );
    virtual void            SetZOrderingEnabled     ( bool bZOrderingEnabled );                         // +0x10
    virtual bool            IsZOrderingEnabled      ( void );

    virtual void            BringToFront            ( void );                                           // +0x18
    virtual void            MoveToBack              ( void );

    virtual void            SetPosition             ( CGUIPosition Position );                          // +0x24
    virtual void            SetPosition             ( float fX, float fY );                             // +0x20
    virtual CGUIPosition    GetPosition             ( void );                                           // +0x2c
    virtual void            GetPosition             ( float& fX, float& fY );                           // +0x28

    virtual void            SetSize                 ( CGUISize Size );                                  // +0x34
    virtual void            SetSize                 ( float fWidth, float fHeight );                    // +0x30
    virtual CGUISize        GetSize                 ( void );                                           // +0x3c
    virtual void            GetSize                 ( float& fWidth, float& fHeight );                  // +0x38

    virtual void            SetMinimumSize          ( CGUISize Size );                                  // +0x44
    virtual void            SetMinimumSize          ( float fWidth, float fHeight );                    // +0x40
    virtual CGUISize        GetMinimumSize          ( void );                                           // +0x4c
    virtual void            GetMinimumSize          ( float& fWidth, float& fHeight );                  // +0x48

    virtual void            SetMaximumSize          ( CGUISize Size );                                  // +0x54
    virtual void            SetMaximumSize          ( float fWidth, float fHeight );                    // +0x50
    virtual CGUISize        GetMaximumSize          ( void );                                           // +0x5c
    virtual void            GetMaximumSize          ( float& fWidth, float& fHeight );                  // +0x58

    virtual void                    SetText         ( const CEGUI::String& Text );                      // +0x60
    virtual const CEGUI::String&    GetText         ( void );                                           // +0x64

    virtual void            SetAlpha                ( float fAlpha );                                   // +0x68
    virtual float           GetAlpha                ( void );
    virtual void            SetInheritsAlpha        ( bool bInheritsAlpha );                            // +0x70
    virtual bool            GetInheritsAlpha        ( void );

    virtual void            Activate                ( void );                                           // +0x78
    virtual void            Deactivate              ( void );
    virtual bool            IsActive                ( void );                                           // +0x80

    virtual void            SetAlwaysOnTop          ( bool bAlwaysOnTop );                              // +0x84
    virtual bool            IsAlwaysOnTop           ( void );                                           // +0x88

    virtual CGUIPosition    AbsoluteToRelative      ( const CGUIPosition& Position );                   // +0x94
    virtual CGUIRect        AbsoluteToRelative      ( const CGUIRect& Rect );                           // +0x90
    virtual CGUISize        AbsoluteToRelative      ( const CGUISize& Size );                           // +0x8c

    virtual CGUIPosition    RelativeToAbsolute      ( const CGUIPosition& Position );                   // +0xa0
    virtual CGUIRect        RelativeToAbsolute      ( const CGUIRect& Rect );                           // +0x9c
    virtual CGUISize        RelativeToAbsolute      ( const CGUISize& Size );                           // +0x98

    virtual void            SetParent               ( CGUIElement* pParent );                           // +0xa4
    virtual CEGUI::Window*  GetWindow               ( void );                                           // +0xa8

protected:
    void                    CorrectEdges            ( void );

    CEGUI::Window*          m_pWindow;
};

#endif
