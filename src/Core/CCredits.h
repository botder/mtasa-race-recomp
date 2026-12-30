/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCredits.h
*  PURPOSE:     The window with the credits
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCREDITS_H
#define __CCREDITS_H

#include <gui/CGUI.h>

class CMainMenu;

class CCredits
{
public:
                        CCredits                ( CGUI* pManager, CMainMenu* pMainMenu );
                        ~CCredits               ( void );

    void                Update                  ( void );
    void                SetVisible              ( bool bVisible );

private:
    bool                OnOKButtonClick         ( const CEGUI::EventArgs& Args );

    CGUI*               m_pManager;             // +0x00
    CMainMenu*          m_pMainMenu;
    CGUIWindow*         m_pWindow;              // +0x08
    CGUILabel*          m_pLabels [ 3 ];
    CGUIButton*         m_pButtonOK;            // +0x18
    long                m_lStartTime;
};

#endif
