/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CSettings.h
*  PURPOSE:     Settings window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CSETTINGS_H
#define __CSETTINGS_H

#include <gui/CGUI.h>

class CMainMenu;

class CSettings
{
public:
                        CSettings               ( CGUI* pManager, CMainMenu* pMainMenu );
                        ~CSettings              ( void );

    void                SetVisible              ( bool bVisible );
    void                LoadNick                ( void );

private:
    void                SaveNick                ( void );

    bool                OnOKButtonClick         ( const CEGUI::EventArgs& Args );
    bool                OnCancelButtonClick     ( const CEGUI::EventArgs& Args );

    CGUI*               m_pManager;             // +0x00
    CMainMenu*          m_pMainMenu;
    CGUIWindow*         m_pWindow;              // +0x08
    CGUITabPanel*       m_pTabs;
    CGUIButton*         m_pButtonOK;            // +0x10
    CGUIButton*         m_pButtonCancel;
    CGUILabel*          m_pLabelNick;           // +0x18
    CGUIEdit*           m_pEditNick;
};

#endif
