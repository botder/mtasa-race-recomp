/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIButton.h
*  PURPOSE:     Button
*
*****************************************************************************/

#ifndef __CGUIBUTTON_H
#define __CGUIBUTTON_H

#include "CGUIElement.h"

class CGUIButton : public CGUIElement
{
public:
                    CGUIButton              ( CGUI* pGUI, CGUIElement* pParent, const char* szCaption );
                    ~CGUIButton             ( void );

    void            Click                   ( void );

    void            SetClickHandler         ( GUI_CALLBACK Callback );
};

#endif
