/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        gui/CGUIElement.cpp
*  PURPOSE:     Base class of all GUI elements
*
*****************************************************************************/

#include "StdInc.h"

// Size of the border of a frame window, where children are not drawn
#define CGUI_NODRAW_LEFT    9.0f
#define CGUI_NODRAW_RIGHT   9.0f
#define CGUI_NODRAW_TOP     9.0f
#define CGUI_NODRAW_BOTTOM  9.0f


void CGUIElement::SetVisible ( bool bVisible )
{
    m_pWindow->setVisible ( bVisible );
}


bool CGUIElement::IsVisible ( void )
{
    return m_pWindow->isVisible ();
}


void CGUIElement::SetEnabled ( bool bEnabled )
{
    m_pWindow->setEnabled ( bEnabled );
    m_pWindow->setZOrderingEnabled ( bEnabled );
}


bool CGUIElement::IsEnabled ( void )
{
    return !m_pWindow->isDisabled ();
}


void CGUIElement::SetZOrderingEnabled ( bool bZOrderingEnabled )
{
    m_pWindow->setZOrderingEnabled ( bZOrderingEnabled );
}


bool CGUIElement::IsZOrderingEnabled ( void )
{
    return m_pWindow->isZOrderingEnabled ();
}


void CGUIElement::BringToFront ( void )
{
    m_pWindow->moveToFront ();
}


void CGUIElement::MoveToBack ( void )
{
    m_pWindow->moveToBack ();
}


void CGUIElement::GetPosition ( float& fX, float& fY )
{
    CEGUI::Point Temp = m_pWindow->getPosition ( CEGUI::Relative );
    fX = Temp.d_x;
    fY = Temp.d_y;
}


void CGUIElement::GetSize ( float& fWidth, float& fHeight )
{
    CEGUI::Size Temp = m_pWindow->getSize ( CEGUI::Relative );
    fWidth = Temp.d_width;
    fHeight = Temp.d_height;
}


void CGUIElement::SetMinimumSize ( float fWidth, float fHeight )
{
    m_pWindow->setMinimumSize ( CEGUI::Size ( fWidth, fHeight ) );
}


void CGUIElement::SetMinimumSize ( CGUISize Size )
{
    m_pWindow->setMinimumSize ( CEGUI::Size ( Size.fWidth, Size.fHeight ) );
}


void CGUIElement::GetMinimumSize ( float& fWidth, float& fHeight )
{
    CEGUI::Size Temp = m_pWindow->getMinimumSize ();
    fWidth = Temp.d_width;
    fHeight = Temp.d_height;
}


void CGUIElement::SetMaximumSize ( float fWidth, float fHeight )
{
    m_pWindow->setMaximumSize ( CEGUI::Size ( fWidth, fHeight ) );
}


void CGUIElement::SetMaximumSize ( CGUISize Size )
{
    m_pWindow->setMaximumSize ( CEGUI::Size ( Size.fWidth, Size.fHeight ) );
}


void CGUIElement::GetMaximumSize ( float& fWidth, float& fHeight )
{
    // The original asks for the size, not for the maximum size
    CEGUI::Size Temp = m_pWindow->getSize ();
    fWidth = Temp.d_width;
    fHeight = Temp.d_height;
}


void CGUIElement::SetText ( const CEGUI::String& Text )
{
    m_pWindow->setText ( Text );
}


const CEGUI::String& CGUIElement::GetText ( void )
{
    return m_pWindow->getText ();
}


void CGUIElement::SetAlpha ( float fAlpha )
{
    m_pWindow->setAlpha ( fAlpha );
}


float CGUIElement::GetAlpha ( void )
{
    return m_pWindow->getAlpha ();
}


void CGUIElement::SetInheritsAlpha ( bool bInheritsAlpha )
{
    m_pWindow->setInheritsAlpha ( bInheritsAlpha );
}


bool CGUIElement::GetInheritsAlpha ( void )
{
    return m_pWindow->inheritsAlpha ();
}


void CGUIElement::Activate ( void )
{
    m_pWindow->activate ();
}


void CGUIElement::Deactivate ( void )
{
    m_pWindow->deactivate ();
}


bool CGUIElement::IsActive ( void )
{
    return m_pWindow->isActive ();
}


void CGUIElement::SetAlwaysOnTop ( bool bAlwaysOnTop )
{
    m_pWindow->setAlwaysOnTop ( bAlwaysOnTop );
}


bool CGUIElement::IsAlwaysOnTop ( void )
{
    return m_pWindow->isAlwaysOnTop ();
}


void CGUIElement::SetParent ( CGUIElement* pParent )
{
    pParent->m_pWindow->addChildWindow ( m_pWindow );
}


CEGUI::Window* CGUIElement::GetWindow ( void )
{
    return m_pWindow;
}


void CGUIElement::CorrectEdges ( void )
{
    CEGUI::Point currentPoint = m_pWindow->getPosition ( CEGUI::Absolute );
    CEGUI::Size currentSize = m_pWindow->getSize ( CEGUI::Absolute );

    // Labels are allowed to overlap the border
    if ( m_pWindow->getType () == "SharpHour/StaticText" ) return;

    if ( m_pWindow->getParent ()->getType () == "SharpHour/FrameWindow" )
    {
        CEGUI::Size parentSize = m_pWindow->getParent ()->getSize ( CEGUI::Absolute );
        if ( currentPoint.d_x < CGUI_NODRAW_LEFT )
            currentPoint.d_x += CGUI_NODRAW_LEFT - currentPoint.d_x;
        if ( currentPoint.d_y < CGUI_NODRAW_TOP )
            currentPoint.d_y += CGUI_NODRAW_TOP - currentPoint.d_x;
        if ( ( currentSize.d_height + currentPoint.d_y ) > ( parentSize.d_height - CGUI_NODRAW_BOTTOM ) )
            currentSize.d_height -= ( currentSize.d_height + currentPoint.d_y ) - ( parentSize.d_height - CGUI_NODRAW_BOTTOM );
        if ( ( currentSize.d_width + currentPoint.d_x ) > ( parentSize.d_width - CGUI_NODRAW_RIGHT ) )
            currentSize.d_width -= ( currentSize.d_width + currentPoint.d_x ) - ( parentSize.d_width - CGUI_NODRAW_RIGHT );
        m_pWindow->setPosition ( CEGUI::Absolute, currentPoint );
        m_pWindow->setSize ( CEGUI::Absolute, currentSize );
    }
}


void CGUIElement::SetPosition ( float fX, float fY )
{
    m_pWindow->setPosition ( CEGUI::Relative, CEGUI::Point ( fX, fY ) );
    CorrectEdges ();
}


void CGUIElement::SetPosition ( CGUIPosition Position )
{
    m_pWindow->setPosition ( CEGUI::Relative, CEGUI::Point ( Position.fX, Position.fY ) );
    CorrectEdges ();
}


CGUIPosition CGUIElement::GetPosition ( void )
{
    CEGUI::Point Temp = m_pWindow->getPosition ( CEGUI::Relative );
    CGUIPosition Position ( Temp.d_x, Temp.d_y );
    return Position;
}


void CGUIElement::SetSize ( float fWidth, float fHeight )
{
    m_pWindow->setSize ( CEGUI::Relative, CEGUI::Size ( fWidth, fHeight ) );
    CorrectEdges ();
}


void CGUIElement::SetSize ( CGUISize Size )
{
    m_pWindow->setSize ( CEGUI::Relative, CEGUI::Size ( Size.fWidth, Size.fHeight ) );
    CorrectEdges ();
}


CGUISize CGUIElement::GetSize ( void )
{
    CEGUI::Size Temp = m_pWindow->getSize ( CEGUI::Relative );
    CGUISize Size ( Temp.d_width, Temp.d_height );
    return Size;
}


CGUISize CGUIElement::GetMinimumSize ( void )
{
    CEGUI::Size Temp = m_pWindow->getMinimumSize ();
    CGUISize Size ( Temp.d_width, Temp.d_height );
    return Size;
}


CGUISize CGUIElement::GetMaximumSize ( void )
{
    CEGUI::Size Temp = m_pWindow->getMaximumSize ();
    CGUISize Size ( Temp.d_width, Temp.d_height );
    return Size;
}


CGUIPosition CGUIElement::AbsoluteToRelative ( const CGUIPosition& Position )
{
    CEGUI::Point Temp = CEGUI::Point ( Position.fX, Position.fY );
    Temp = m_pWindow->absoluteToRelative ( Temp );
    return CGUIPosition ( Temp.d_x, Temp.d_y );
}


CGUIRect CGUIElement::AbsoluteToRelative ( const CGUIRect& Rect )
{
    CEGUI::Rect Temp = CEGUI::Rect ( Rect.fLeft, Rect.fTop, Rect.fRight, Rect.fBottom );
    Temp = m_pWindow->absoluteToRelative ( Temp );
    return CGUIRect ( Temp.d_left, Temp.d_top, Temp.d_right, Temp.d_bottom );
}


CGUISize CGUIElement::AbsoluteToRelative ( const CGUISize& Size )
{
    CEGUI::Size Temp = CEGUI::Size ( Size.fWidth, Size.fHeight );
    Temp = m_pWindow->absoluteToRelative ( Temp );
    return CGUISize ( Temp.d_width, Temp.d_height );
}


CGUIPosition CGUIElement::RelativeToAbsolute ( const CGUIPosition& Position )
{
    CEGUI::Point Temp = CEGUI::Point ( Position.fX, Position.fY );
    Temp = m_pWindow->relativeToAbsolute ( Temp );
    return CGUIPosition ( Temp.d_x, Temp.d_y );
}


CGUIRect CGUIElement::RelativeToAbsolute ( const CGUIRect& Rect )
{
    CEGUI::Rect Temp = CEGUI::Rect ( Rect.fLeft, Rect.fTop, Rect.fRight, Rect.fBottom );
    Temp = m_pWindow->relativeToAbsolute ( Temp );
    return CGUIRect ( Temp.d_left, Temp.d_top, Temp.d_right, Temp.d_bottom );
}


CGUISize CGUIElement::RelativeToAbsolute ( const CGUISize& Size )
{
    CEGUI::Size Temp = CEGUI::Size ( Size.fWidth, Size.fHeight );
    Temp = m_pWindow->relativeToAbsolute ( Temp );
    return CGUISize ( Temp.d_width, Temp.d_height );
}
