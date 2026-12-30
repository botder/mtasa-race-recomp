/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUILabel.h
*  PURPOSE:     Static text
*
*****************************************************************************/

#ifndef __CGUILABEL_H
#define __CGUILABEL_H

#include "CGUIElement.h"

class CGUILabel : public CGUIElement
{
public:
                    CGUILabel               ( CGUI* pGUI, CGUIElement* pParent, const char* szText );
                    ~CGUILabel              ( void );

    // Not virtual. This one also sizes the label to the text
    void            SetText                 ( CEGUI::String Text );

    void            SetVerticalAlign        ( CGUIVerticalAlign eAlign );
    void            SetHorizontalAlign      ( CGUIHorizontalAlign eAlign );

    void            SetTextColor            ( CGUIColor Color );
    void            SetTextColor            ( int iRed, int iGreen, int iBlue );

private:
    int             m_iUnused;              // +0x08, never accessed by the class
};

#endif
