/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIWindow.h
*  PURPOSE:     Frame window
*
*****************************************************************************/

#ifndef __CGUIWINDOW_H
#define __CGUIWINDOW_H

#include "CGUIElement.h"

class CGUIWindow : public CGUIElement
{
public:
                    CGUIWindow              ( CGUI* pGUI, CGUIElement* pParent, const char* szCaption );
                    ~CGUIWindow             ( void );

    void            SetMovable              ( bool bMovable );
    void            SetSizingEnabled        ( bool bSizingEnabled );
    void            SetCloseButtonEnabled   ( bool bCloseButtonEnabled );

    void            SetCloseClickHandler    ( GUI_CALLBACK Callback );
    void            SetKeyDownHandler       ( GUI_CALLBACK Callback );
};

#endif
