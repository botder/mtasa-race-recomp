/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CMainMenu.h
*  PURPOSE:     Main menu
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMAINMENU_H
#define __CMAINMENU_H

#include <gui/CGUI.h>

class CCredits;
class CQuickConnect;
class CServerBrowser;
class CSettings;

class CMainMenu
{
public:
                        CMainMenu                   ( CGUI* pManager );
                        ~CMainMenu                  ( void );

    void                Update                      ( void );

    void                SetVisible                  ( bool bVisible );
    bool                IsVisible                   ( void );

    void                SetIsIngame                 ( bool bIsIngame );
    bool                GetIsIngame                 ( void );

    void                SetServerBrowserVisible     ( bool bVisible );
    inline void         SetSubmenuOpen              ( bool bOpen )              { m_bSubmenuOpen = bOpen; };

    CSettings*          GetSettings                 ( void );

private:
    bool                OnQuickConnectButtonClick   ( const CEGUI::EventArgs& Args );
    bool                OnBrowseServersButtonClick  ( const CEGUI::EventArgs& Args );
    bool                OnSettingsButtonClick       ( const CEGUI::EventArgs& Args );
    bool                OnAboutButtonClick          ( const CEGUI::EventArgs& Args );
    bool                OnResumeButtonClick         ( const CEGUI::EventArgs& Args );
    bool                OnDisconnectButtonClick     ( const CEGUI::EventArgs& Args );
    bool                OnMapEditorButtonClick      ( const CEGUI::EventArgs& Args );
    bool                OnQuitButtonClick           ( const CEGUI::EventArgs& Args );

    CGUI*               m_pManager;                 // +0x00

    CGUIStaticImage*    m_pBackground;
    CGUIWindow*         m_pWindow;                  // +0x08
    CGUIButton*         m_pQuickConnectButton;
    CGUIButton*         m_pResumeButton;            // +0x10
    CGUIButton*         m_pBrowseServersButton;
    CGUIButton*         m_pDisconnectButton;        // +0x18
    CGUIButton*         m_pSettingsButton;
    CGUIButton*         m_pQuitButton;              // +0x20
    CGUIButton*         m_pAboutButton;
    CGUIButton*         m_pMapEditorButton;         // +0x28

    CQuickConnect*      m_pQuickConnect;
    CServerBrowser*     m_pServerBrowser;           // +0x30
    CSettings*          m_pSettings;
    CCredits*           m_pCredits;                 // +0x38

    bool                m_bIsIngame;                // +0x3c
    bool                m_bIsVisible;
    bool                m_bSubmenuOpen;             // +0x3e
};

#endif
