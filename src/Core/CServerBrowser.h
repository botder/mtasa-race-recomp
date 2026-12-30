/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CServerBrowser.h
*  PURPOSE:     Server browser window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CSERVERBROWSER_H
#define __CSERVERBROWSER_H

#include <gui/CGUI.h>
#include "CSingleton.h"

class CMainMenu;
class CServerList;

class CServerBrowser : public CSingleton < CServerBrowser >
{
public:
                        CServerBrowser          ( CGUI* pManager, CMainMenu* pMainMenu );
                        ~CServerBrowser         ( void );

    void                Update                  ( void );
    void                SetVisible              ( bool bVisible );

private:
    void                UpdateServerList        ( void );

    bool                OnConnectClick          ( const CEGUI::EventArgs& Args );
    bool                OnServerDoubleClick     ( const CEGUI::EventArgs& Args );
    bool                OnRefreshClick          ( const CEGUI::EventArgs& Args );
    bool                OnBackClick             ( const CEGUI::EventArgs& Args );

    CGUI*               m_pManager;             // +0x00
    CMainMenu*          m_pMainMenu;
    CServerList*        m_pServerList;          // +0x08

    int                 m_hLocked;              // +0x0c
    int                 m_hName;
    int                 m_hPing;                // +0x14
    int                 m_hPlayers;
    int                 m_hHost;                // +0x1c

    CGUIStaticImage*    m_pLockedIcon;          // +0x20
    CGUIWindow*         m_pWindow;
    CGUITabPanel*       m_pPanel;               // +0x28
    CGUIGridList*       m_pServerGrid;
    CGUILabel*          m_pStatusLabel;         // +0x30
    CGUIButton*         m_pConnectButton;
    CGUIButton*         m_pRefreshButton;       // +0x38
    CGUIButton*         m_pBackButton;
    CGUILabel*          m_pPasswordLabel;       // +0x40
    CGUIEdit*           m_pPasswordEdit;

    long                m_lLastUpdateTime;      // +0x48
    bool                m_bUpdate;
};

#endif
