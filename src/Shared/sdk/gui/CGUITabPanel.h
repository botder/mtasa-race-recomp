/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUITabPanel.h
*  PURPOSE:     Tab panel
*
*****************************************************************************/

#ifndef __CGUITABPANEL_H
#define __CGUITABPANEL_H

#include "CGUIElement.h"

#define CGUI_MAX_TABS 64

class CGUITab;

class CGUITabPanel : public CGUIElement
{
public:
                    CGUITabPanel            ( CGUI* pGUI, CGUIElement* pParent );
                    ~CGUITabPanel           ( void );

    CGUITab*        CreateTab               ( const char* szCaption );

private:
    CGUITab*        m_pTabs [ CGUI_MAX_TABS ];
    CGUI*           m_pGUI;                 // +0x108
};

#endif
