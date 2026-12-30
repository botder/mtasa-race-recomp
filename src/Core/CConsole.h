/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CConsole.h
*  PURPOSE:     Console window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCONSOLE_H
#define __CCONSOLE_H

#include <string>
#include <core/CConsoleInterface.h>
#include <gui/CGUI.h>

#define CONSOLE_SIZE            2048
#define CONSOLE_HISTORY_LENGTH  50

class CConsoleHistory;

class CConsole : public CConsoleInterface
{
public:
                        CConsole                ( CGUI* pManager, CGUIElement* pParent = NULL );
                        ~CConsole               ( void );

    void                Echo                    ( const char* szText );
    void                Print                   ( const char* szText );
    void                Printf                  ( const char* szFormat, ... );

    void                Clear                   ( void );

    bool                IsVisible               ( void );
    void                SetVisible              ( bool bVisible );
    void                Show                    ( void );
    void                Hide                    ( void );

    void                SetNextHistoryText      ( void );
    void                SetPreviousHistoryText  ( void );

    void                GetCommandInfo          ( const std::string& strIn, std::string& strCmdOut, std::string& strCmdLineOut );

private:
    bool                OnCloseButtonClick      ( const CEGUI::EventArgs& Args );
    bool                Edit_OnTextAccepted     ( const CEGUI::EventArgs& Args );
    bool                History_OnTextChanged   ( const CEGUI::EventArgs& Args );

    void                CreateElements          ( CGUIElement* pParent = NULL );

    CGUI*               m_pManager;             // +0x04
    CConsoleHistory*    m_pConsoleHistory;      // +0x08
    int                 m_iHistoryIndex;        // +0x0c
    CGUIWindow*         m_pWindow;              // +0x10
    CGUIEdit*           m_pInput;               // +0x14
    CGUIMemo*           m_pHistory;             // +0x18
};

#endif
