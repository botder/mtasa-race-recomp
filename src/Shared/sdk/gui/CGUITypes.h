/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUITypes.h
*  PURPOSE:     Types used by the GUI classes
*
*****************************************************************************/

#ifndef __CGUITYPES_H
#define __CGUITYPES_H

// Longest unique window name, see CGUI::GetUniqueName
#define CGUI_CHAR_SIZE 8

// Callbacks are plain CEGUI subscribers. They are passed on by value
#define GUI_CALLBACK CEGUI::Event::Subscriber

enum CGUIMouseInput
{
    CGUI_MI_MOUSEMOVE,
    CGUI_MI_MOUSEPOS,
    CGUI_MI_MOUSEDOWN,
    CGUI_MI_MOUSEUP,
    CGUI_MI_MOUSEWHEEL
};

enum CGUIVerticalAlign
{
    CGUI_ALIGN_TOP = 0,
    CGUI_ALIGN_BOTTOM = 1,
    CGUI_ALIGN_VERTICALCENTER = 2
};

enum CGUIHorizontalAlign
{
    CGUI_ALIGN_LEFT = 0,
    CGUI_ALIGN_RIGHT = 1,
    CGUI_ALIGN_HORIZONTALCENTER = 2,
    CGUI_ALIGN_LEFT_WORDWRAP = 4,
    CGUI_ALIGN_RIGHT_WORDWRAP = 5,
    CGUI_ALIGN_HORIZONTALCENTER_WORDWRAP = 6
};

class CGUIPosition
{
public:
    CGUIPosition    ( void )
    {
    }

    CGUIPosition    ( float _fX, float _fY )
    {
        fX = _fX;
        fY = _fY;
    }

    float           fX;
    float           fY;
};

class CGUISize
{
public:
    CGUISize        ( void )
    {
    }

    CGUISize        ( float _fWidth, float _fHeight )
    {
        fWidth = _fWidth;
        fHeight = _fHeight;
    }

    float           fWidth;
    float           fHeight;
};

// The order of the members is the same as in CEGUI::Rect
class CGUIRect
{
public:
    CGUIRect        ( void )
    {
    }

    CGUIRect        ( float _fLeft, float _fTop, float _fRight, float _fBottom )
    {
        fLeft = _fLeft;
        fTop = _fTop;
        fRight = _fRight;
        fBottom = _fBottom;
    }

    float           fTop;
    float           fBottom;
    float           fLeft;
    float           fRight;
};

class CGUIColor
{
public:
    CGUIColor       ( void )
    {
    }

    CGUIColor       ( unsigned char _R, unsigned char _G, unsigned char _B )
    {
        R = _R;
        G = _G;
        B = _B;
    }

    unsigned char   R;
    unsigned char   G;
    unsigned char   B;
};

#endif
