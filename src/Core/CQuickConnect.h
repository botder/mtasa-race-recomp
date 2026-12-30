/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CQuickConnect.h
*  PURPOSE:     Quick connect window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CQUICKCONNECT_H
#define __CQUICKCONNECT_H

#include <gui/CGUI.h>

class CMainMenu;

class CQuickConnect
{
public:
                        CQuickConnect           ( CGUI* pManager, CMainMenu* pMainMenu );
                        ~CQuickConnect          ( void );

    void                SetVisible              ( bool bVisible );

private:
    bool                OnConnectButtonClick    ( const CEGUI::EventArgs& Args );
    bool                OnBackButtonClick       ( const CEGUI::EventArgs& Args );

    void                LoadSettings            ( void );
    void                SaveSettings            ( void );

    CMainMenu*          m_pMainMenu;            // +0x00
    CGUIWindow*         m_pWindow;
    CGUIEdit*           m_pEditHost;            // +0x08
    CGUIEdit*           m_pEditPort;
    CGUIEdit*           m_pEditPassword;        // +0x10
    CGUILabel*          m_pLabelHost;
    CGUILabel*          m_pLabelColon;          // +0x18
    CGUILabel*          m_pLabelPassword;
    CGUIButton*         m_pButtonConnect;       // +0x20
    CGUIButton*         m_pButtonBack;
    CGUI*               m_pManager;             // +0x28
};

#endif
