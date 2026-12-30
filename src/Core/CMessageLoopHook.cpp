/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CMessageLoopHook.cpp
*  PURPOSE:     Hook of the window procedure
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

// First of the messages that the asynchronous sockets send, see CTCPManager
#ifndef WM_ASYNCTRAP
    #define WM_ASYNCTRAP        ( WM_USER + 5 )
#endif

template<> CMessageLoopHook * CSingleton< CMessageLoopHook >::m_pSingleton = NULL;

CMessageLoopHook::CMessageLoopHook ( )
{
    m_HookedWindowProc      = NULL;
    m_HookedWindowHandle    = NULL;
}


CMessageLoopHook::~CMessageLoopHook ( )
{
    m_HookedWindowProc      = NULL;
    m_HookedWindowHandle    = NULL;
}


void CMessageLoopHook::ApplyHook ( HWND hFocusWindow )
{
    if ( m_HookedWindowHandle == NULL && m_HookedWindowProc == NULL )
    {
        // Save the hooked window handle.
        m_HookedWindowHandle = hFocusWindow;

        // Subclass the window procedure.
        m_HookedWindowProc = SubclassWindow ( hFocusWindow, ProcessMessage );
    }
}


void CMessageLoopHook::RemoveHook ( )
{
    if ( m_HookedWindowProc != NULL && m_HookedWindowHandle != NULL )
    {
        // Restore the hooked window procedure.
        SubclassWindow ( m_HookedWindowHandle, m_HookedWindowProc );

        // Reset the window handle and procedure variables.
        m_HookedWindowProc      = NULL;
        m_HookedWindowHandle    = NULL;
    }
}


LRESULT CALLBACK CMessageLoopHook::ProcessMessage ( HWND hwnd,
                                                    UINT uMsg,
                                                    WPARAM wParam,
                                                    LPARAM lParam )
{
    CMessageLoopHook *  pThis;

    // Get a pointer to ourself.
    pThis = CMessageLoopHook::GetSingletonPtr ( );

    // Make sure our pointers are valid.
    if ( pThis != NULL && CLocalGUI::GetSingletonPtr ( ) != NULL && CCore::GetSingleton ().GetGame () )
    {
        // Don't let the game know about the escape key
        if ( uMsg == WM_KEYUP && wParam == VK_ESCAPE )
            return true;

        // See if this is message was caused by our asynchronous sockets
        if ( uMsg >= WM_ASYNCTRAP && uMsg <= ( WM_ASYNCTRAP + 255 ) )
        {
            // Let the CTCPManager handle it
            CTCPManager::GetSingletonPtr ()->HandleEvent ( ( uMsg - WM_ASYNCTRAP ), lParam );
        }

        // If Escape is pressed, we hide the console or the chat input or show/hide the menu
        if ( uMsg == WM_KEYDOWN && wParam == VK_ESCAPE )
        {
            // Hide the console
            CConsoleInterface* pConsole = CCore::GetSingleton ().GetConsole ();
            if ( pConsole->IsVisible () )
            {
                CLocalGUI::GetSingleton ().SetMainMenuVisible ( false );
                CLocalGUI::GetSingleton ().SetChatBoxInputEnabled ( false );
                pConsole->SetVisible ( false );
                return true;
            }

            if ( !CCore::GetSingleton ().IsOfflineMod () )
            {
                // Stop chat input
                if ( CLocalGUI::GetSingleton ().IsChatBoxInputEnabled () )
                {
                    CLocalGUI::GetSingleton ().SetChatBoxInputEnabled ( false );
                    CLocalGUI::GetSingleton ().SetMainMenuVisible ( false );
                    return true;
                }

                CLocalGUI::GetSingleton ().SetMainMenuVisible ( !CLocalGUI::GetSingleton ().IsMainMenuVisible () );
                return true;
            }
        }

        // If F8 is pressed, we show/hide the console
        if ( ( uMsg == WM_KEYDOWN && wParam == VK_F8 ) || ( uMsg == WM_CHAR && wParam == '`' ) )
        {
            CLocalGUI::GetSingleton ().SetConsoleVisible ( !CLocalGUI::GetSingleton ().IsConsoleVisible () );
            return true;
        }

        // If the console is visible, and we pressed down/up, scroll the console history
        if ( CLocalGUI::GetSingleton ().IsConsoleVisible () )
        {
            if ( uMsg == WM_KEYDOWN )
            {
                if ( wParam == VK_DOWN )
                {
                    CLocalGUI::GetSingleton ().GetConsole ()->SetPreviousHistoryText ();
                }

                if ( wParam == VK_UP )
                {
                    CLocalGUI::GetSingleton ().GetConsole ()->SetNextHistoryText ();
                }
            }
        }

        // If T is pressed ingame and nothing else is open, we start the chat input
        if ( uMsg == WM_CHAR && ( wParam == 't' || wParam == 'T' ) )
        {
            if ( CCore::GetSingleton ().GetGame ()->GetSystemState () == GS_PLAYING_GAME &&
                 CModManager::GetSingleton ().GetCurrentMod () &&
                 !CCore::GetSingleton ().IsOfflineMod () &&
                 !CCore::GetSingleton ().GetGame ()->IsAtMenu () &&
                 !CLocalGUI::GetSingleton ().GetMainMenu ()->IsVisible () &&
                 !CLocalGUI::GetSingleton ().GetConsole ()->IsVisible () &&
                 !CLocalGUI::GetSingleton ().IsChatBoxInputEnabled () )
            {
                CLocalGUI::GetSingleton ().SetChatBoxInputEnabled ( true );
                CLocalGUI::GetSingleton ().SetVisibleWindows ( true );
                return true;
            }
        }

        // Lead the message through the GUI message handler. If the GUI didn't process it, let the mod handle it, unless
        // we're in the menu of the game. Windows gets the messages that one of them processed.
        if ( !CLocalGUI::GetSingleton ().ProcessMessage ( hwnd, uMsg, wParam, lParam ) &&
             ( CCore::GetSingleton ().GetGame ()->IsAtMenu () ||
               !CCore::GetSingleton ().GetClientMessageProcessor () ||
               !CCore::GetSingleton ().GetClientMessageProcessor () ( hwnd, uMsg, wParam, lParam ) ) )
        {
            // ALWAYS return true on escape to stop us getting to GTA's menu
            if ( uMsg == WM_KEYDOWN && wParam == VK_ESCAPE )
            {
                return true;
            }

            // Prevent alt-tabbing
            if ( uMsg == WM_ACTIVATE ||
                 uMsg == WM_ACTIVATEAPP ||
                 uMsg == WM_NCACTIVATE ||
                 uMsg == WM_SETFOCUS ||
                 uMsg == WM_KILLFOCUS )
            {
                return true;
            }

            // Call GTA's window procedure.
            return CallWindowProc ( pThis->m_HookedWindowProc, hwnd, uMsg, wParam, lParam );
        }
    }

    // Tell windows to handle this message.
    return DefWindowProc ( hwnd, uMsg, wParam, lParam );
}
