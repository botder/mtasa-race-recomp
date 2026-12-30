/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CLocalGUI.h
*  PURPOSE:     The GUI of the core: console, main menu and chat
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CLOCALGUI_H
#define __CLOCALGUI_H

#include <windows.h>
#include "CSingleton.h"

namespace CEGUI { class EventArgs; }

// The Direct3D 8 files include this too, so the header of the renderer is not included here
class CD3DMGEng;
class CGUI;
class CChat;
class CConsole;
class CMainMenu;

class CLocalGUI : public CSingleton < CLocalGUI >
{
public:
                        CLocalGUI                   ( void );
                        ~CLocalGUI                  ( void );

    void                CreateObjects               ( CGUI* pGUI );
    void                DestroyObjects              ( void );

    CD3DMGEng*          GetRenderingLibrary         ( void );
    CGUI*               GetGUI                      ( void );

    void                Draw                        ( void );
    void                Invalidate                  ( void );
    void                Restore                     ( void );

    CConsole*           GetConsole                  ( void );
    void                SetConsoleVisible           ( bool bVisible );
    bool                IsConsoleVisible            ( void );
    void                EchoConsole                 ( const char* szText );

    CMainMenu*          GetMainMenu                 ( void );
    void                SetMainMenuVisible          ( bool bVisible );
    bool                IsMainMenuVisible           ( void );

    CChat*              GetChat                     ( void );
    void                SetChatBoxInputEnabled      ( bool bInputEnabled );
    bool                IsChatBoxInputEnabled       ( void );
    void                EchoChat                    ( const char* szText, bool bKeepColor );

    bool                ProcessMessage              ( HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam );
    bool                InputGoesToGUI              ( void );

    void                ForceCursorVisible          ( bool bVisible );

    int                 GetVisibleWindows           ( void );
    void                SetVisibleWindows           ( bool bEnable );

private:
    void                UpdateCursor                ( void );

    DWORD               TranslateScanCodeToGUIKey   ( DWORD dwCharacter );

    bool                HiddenHandler               ( const CEGUI::EventArgs& Args );
    bool                ShownHandler                ( const CEGUI::EventArgs& Args );
    bool                KeyDownHandler              ( const CEGUI::EventArgs& Args );

    CGUI*               m_pGUI;                     // +0x00
    CConsole*           m_pConsole;                 // +0x04
    CMainMenu*          m_pMainMenu;                // +0x08
    CChat*              m_pChat;                    // +0x0c
    CD3DMGEng*          m_pRendererLibrary;         // +0x10
    int                 m_iVisibleWindows;          // +0x14
    bool                m_bVisibleWindows;          // +0x18
    bool                m_bForceCursorVisible;      // +0x19
    bool                m_bGUIHasInput;             // +0x1a
};

#endif
