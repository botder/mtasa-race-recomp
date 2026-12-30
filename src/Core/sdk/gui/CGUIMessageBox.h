/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        sdk/gui/CGUIMessageBox.h
*  PURPOSE:     Message box
*
*****************************************************************************/

#ifndef __CGUIMESSAGEBOX_H
#define __CGUIMESSAGEBOX_H

#include "CGUITypes.h"

class CGUI;
class CGUIButton;
class CGUIElement;
class CGUILabel;
class CGUIStaticImage;
class CGUIWindow;

enum CMessageBoxFlag
{
    MB_BUTTON_OK = 1,
    MB_BUTTON_CANCEL = 2,
    MB_BUTTON_YES = 4,
    MB_ICON_INFO = 16,
    MB_ICON_QUESTION = 32,
    MB_ICON_WARNING = 64,
    MB_ICON_ERROR = 128
};

class CGUIMessageBox
{
public:
                        CGUIMessageBox      ( CGUI* pGUI, const char* szTitle, const char* szCaption, unsigned int uiFlags, GUI_CALLBACK* pResponseHandler = NULL, CGUIElement* pParent = NULL );
                        ~CGUIMessageBox     ( void );

    void                SetAutoDestroy      ( bool bAutoDestroy );

private:
    bool                Event_OnKeyDown     ( const CEGUI::EventArgs& Args );
    bool                Event_OnClick       ( const CEGUI::EventArgs& Args );

    CGUIWindow*         m_pWindow;
    CGUIStaticImage*    m_pIcon;
    CGUILabel*          m_pCaption;
    CGUIButton*         m_pButton;
    bool                m_bAutoDestroy;     // +0x10
};

#endif
