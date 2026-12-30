/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CLocalGUI.cpp
*  PURPOSE:     The GUI of the core: console, main menu and chat
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

using std::string;

template<> CLocalGUI * CSingleton < CLocalGUI >::m_pSingleton = NULL;


CLocalGUI::CLocalGUI ( void )
{
    m_pGUI = NULL;
    m_pConsole = NULL;
    m_pMainMenu = NULL;
    m_bForceCursorVisible = false;
    m_bGUIHasInput = false;
    m_bVisibleWindows = false;
    m_iVisibleWindows = 0;
}


CD3DMGEng* CLocalGUI::GetRenderingLibrary ( void )
{
    return m_pRendererLibrary;
}


CGUI* CLocalGUI::GetGUI ( void )
{
    return m_pGUI;
}


void CLocalGUI::Invalidate ( void )
{
    // Invalidate the GUI
    if ( m_pGUI )
    {
        m_pGUI->Invalidate ( );
    }

    // Invalidate the renderer library
    if ( m_pRendererLibrary )
    {
        m_pRendererLibrary->OnInvalidateDevice ( );
    }
}


void CLocalGUI::SetConsoleVisible ( bool bVisible )
{
    if ( m_pConsole )
    {
        m_pConsole->SetVisible ( bVisible );
    }
}


bool CLocalGUI::IsConsoleVisible ( void )
{
    if ( m_pConsole )
    {
        return m_pConsole->IsVisible ();
    }

    return false;
}


void CLocalGUI::EchoConsole ( const char* szText )
{
    if ( m_pConsole )
    {
        m_pConsole->Echo ( szText );
    }
}


CMainMenu* CLocalGUI::GetMainMenu ( void )
{
    return m_pMainMenu;
}


void CLocalGUI::SetMainMenuVisible ( bool bVisible )
{
    if ( m_pMainMenu )
    {
        m_pMainMenu->SetVisible ( bVisible );
    }
}


bool CLocalGUI::IsMainMenuVisible ( void )
{
    if ( m_pMainMenu )
    {
        return m_pMainMenu->IsVisible ();
    }

    return false;
}


CChat* CLocalGUI::GetChat ( void )
{
    return m_pChat;
}


void CLocalGUI::SetChatBoxInputEnabled ( bool bInputEnabled )
{
    if ( m_pChat )
    {
        m_pChat->SetInputEnabled ( bInputEnabled );
    }
}


bool CLocalGUI::IsChatBoxInputEnabled ( void )
{
    if ( m_pChat )
    {
        return m_pChat->IsInputEnabled ();
    }

    return false;
}


void CLocalGUI::EchoChat ( const char* szText, bool bKeepColor )
{
    if ( m_pChat )
    {
        m_pChat->Output ( szText, bKeepColor );
    }
}


bool CLocalGUI::ProcessMessage ( HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
    // If we have the focus, we handle the message
    if ( InputGoesToGUI () )
    {
        // Pass the message to the GUI manager
        switch ( uMsg )
        {
            case WM_MOUSEWHEEL:
                m_pGUI->ProcessMouseInput ( CGUI_MI_MOUSEWHEEL, LOWORD ( lParam ) );
                return true;

            case WM_MOUSEMOVE:
                m_pGUI->ProcessMouseInput ( CGUI_MI_MOUSEPOS, LOWORD ( lParam ), HIWORD ( lParam ) );
                return true;

            case WM_LBUTTONDOWN:
                m_pGUI->ProcessMouseInput ( CGUI_MI_MOUSEDOWN, 0, 0, CEGUI::LeftButton );
                return true;

            case WM_RBUTTONDOWN:
                m_pGUI->ProcessMouseInput ( CGUI_MI_MOUSEDOWN, 0, 0, CEGUI::RightButton );
                return true;

            case WM_LBUTTONUP:
                m_pGUI->ProcessMouseInput ( CGUI_MI_MOUSEUP, 0, 0, CEGUI::LeftButton );
                return true;

            case WM_RBUTTONUP:
                m_pGUI->ProcessMouseInput ( CGUI_MI_MOUSEUP, 0, 0, CEGUI::RightButton );
                return true;

            case WM_KEYDOWN:
            {
                DWORD dwTemp = TranslateScanCodeToGUIKey ( wParam );
                if ( dwTemp > 0 )
                {
                    m_pGUI->ProcessKeyboardInput ( dwTemp, true );
                    return true;
                }
                return true;
            }

            case WM_KEYUP:
            {
                DWORD dwTemp = TranslateScanCodeToGUIKey ( wParam );
                if ( dwTemp > 0 )
                {
                    m_pGUI->ProcessKeyboardInput ( dwTemp, false );
                }
                return false;
            }

            case WM_CHAR:
                m_pGUI->ProcessCharacter ( wParam );
                return true;
        }
    }

    // The event wasn't handled
    return false;
}


bool CLocalGUI::InputGoesToGUI ( void )
{
    // Here we're supposed to check if things like menues are up, console is up or the chatbox is expecting input
    // If the console is visible OR the chat is expecting input OR the mainmenu is visible
    return ( IsConsoleVisible () || IsMainMenuVisible () || IsChatBoxInputEnabled () );
}


void CLocalGUI::ForceCursorVisible ( bool bVisible )
{
    m_bForceCursorVisible = bVisible;
}


DWORD CLocalGUI::TranslateScanCodeToGUIKey ( DWORD dwCharacter )
{
    // The following switch case is necessary to convert input WM_KEY* messages
    // to corresponding DirectInput key messages.  CEGUI needs these.
    switch ( dwCharacter )
    {
        case VK_HOME:       return DIK_HOME;
        case VK_END:        return DIK_END;
        case VK_RETURN:     return DIK_RETURN;
        case VK_TAB:        return DIK_TAB;
        case VK_BACK:       return DIK_BACK;
        case VK_LEFT:       return DIK_LEFTARROW;
        case VK_RIGHT:      return DIK_RIGHTARROW;
        case VK_UP:         return DIK_UPARROW;
        case VK_DOWN:       return DIK_DOWNARROW;
        case VK_LSHIFT:     return DIK_LSHIFT;
        case VK_RSHIFT:     return DIK_RSHIFT;
        case VK_CONTROL:    return DIK_LCONTROL;
        case VK_DELETE:     return DIK_DELETE;
        case 0x56:          return DIK_V;           // V
        case 0x43:          return DIK_C;           // C
        case 0x58:          return DIK_X;           // X
        case 0x41:          return DIK_A;           // A
        default:            return 0;
    }
}


int CLocalGUI::GetVisibleWindows ( void )
{
    // By calling SetVisibleWindows( true ) a counter will be activated.
    // This VisibleWindows counter will increase/decrease on any
    // window show/hide event. By calling GetVisibleWindows( ) you can
    // determine how many windows are currently visible.

    // Return the VisibleWindows counter value
    return m_iVisibleWindows;
}


void CLocalGUI::SetVisibleWindows ( bool bEnable )
{
    // This function can be used to enable or disable the VisibleWindows
    // counter. Use 'true' to enable. Use 'false' to disable.

    // Reset the counter in any case
    m_iVisibleWindows = 0;
    m_bVisibleWindows = bEnable;
}


bool CLocalGUI::HiddenHandler ( const CEGUI::EventArgs& Args )
{
    const CEGUI::WindowEventArgs& WindowArgs = reinterpret_cast < const CEGUI::WindowEventArgs& > ( Args );
    // Check if the counter is enabled, and the window's a FrameWindow
    if ( m_bVisibleWindows && WindowArgs.window->getType( ) == "SharpHour/FrameWindow" ) {
        // Decrement the VisibleWindows counter
        m_iVisibleWindows--;
    }
    return true;
}


bool CLocalGUI::ShownHandler ( const CEGUI::EventArgs& Args )
{
    const CEGUI::WindowEventArgs& WindowArgs = reinterpret_cast < const CEGUI::WindowEventArgs& > ( Args );
    // Check if the counter is enabled, and the window's a FrameWindow
    if ( m_bVisibleWindows && WindowArgs.window->getType( ) == "SharpHour/FrameWindow" ) {
        // Increment the VisibleWindows counter
        m_iVisibleWindows++;
    }
    return true;
}


bool CLocalGUI::KeyDownHandler ( const CEGUI::EventArgs& Args )
{
    // Cast it to a set of keyboard arguments
    const CEGUI::KeyEventArgs& KeyboardArgs = reinterpret_cast < const CEGUI::KeyEventArgs& > ( Args );
    switch ( KeyboardArgs.scancode )
    {
        // Cut/Copy keys
        case CEGUI::Key::X:
        case CEGUI::Key::C:
        {
            if ( KeyboardArgs.sysKeys & CEGUI::Control )
            {
                // Data to copy
                CEGUI::String strTemp;

                // Edit boxes
                CEGUI::Window* Wnd = reinterpret_cast < CEGUI::Window* > ( KeyboardArgs.window );
                if ( Wnd->getType () == "SharpHour/Editbox" )
                {
                    // Turn our event window into an editbox
                    CEGUI::Editbox* WndEdit = reinterpret_cast < CEGUI::Editbox* > ( Wnd );

                    // Get the text from the editbox
                    size_t sizeSelectionStart = WndEdit->getSelectionStartIndex ();
                    size_t sizeSelectionLength = WndEdit->getSelectionLength ();
                    strTemp = WndEdit->getText ().substr ( sizeSelectionStart, sizeSelectionLength );

                    // If the user cut, remove the text too
                    if ( KeyboardArgs.scancode == CEGUI::Key::X )
                    {
                        // Read only?
                        if ( !WndEdit->isReadOnly () )
                        {
                            // Remove the text from the source
                            CEGUI::String strTemp2 = WndEdit->getText ();
                            strTemp2.replace ( sizeSelectionStart, sizeSelectionLength, "", 0 );
                            WndEdit->setText ( strTemp2 );
                        }
                    }
                }

                // Multiline editboxes
                if ( Wnd->getType () == "SharpHour/MultiLineEditbox" )
                {
                    // Turn our event window into an editbox
                    CEGUI::MultiLineEditbox* WndEdit = reinterpret_cast < CEGUI::MultiLineEditbox* > ( Wnd );

                    // Get the text from the editbox
                    size_t sizeSelectionStart = WndEdit->getSelectionStartIndex ();
                    size_t sizeSelectionLength = WndEdit->getSelectionLength ();
                    strTemp = WndEdit->getText ().substr ( sizeSelectionStart, sizeSelectionLength );

                    // If the user cut, remove the text too
                    if ( KeyboardArgs.scancode == CEGUI::Key::X )
                    {
                        // Read only?
                        if ( !WndEdit->isReadOnly () )
                        {
                            // Remove the text from the source
                            CEGUI::String strTemp2 = WndEdit->getText ();
                            strTemp2.replace ( sizeSelectionStart, sizeSelectionLength, "", 0 );
                            WndEdit->setText ( strTemp2 );
                        }
                    }
                }

                // If we got something to copy
                if ( strTemp.length () > 0 )
                {
                    // Open and empty the clipboard
                    OpenClipboard ( NULL );
                    EmptyClipboard ();

                    // Allocate the clipboard buffer and copy the data
                    HGLOBAL hBuf = GlobalAlloc ( GMEM_DDESHARE, strTemp.length () + 1 );
                    char* buf = reinterpret_cast < char* > ( GlobalLock ( hBuf ) );
                    strcpy ( buf , strTemp.c_str () );
                    GlobalUnlock ( hBuf );

                    // Copy the data into the clipboard
                    SetClipboardData ( CF_TEXT , hBuf );

                    // Close the clipboard
                    CloseClipboard( );
                }
            }

            break;
        }

        // Paste keys
        case CEGUI::Key::V:
        {
            if ( KeyboardArgs.sysKeys & CEGUI::Control )
            {
                CEGUI::Window* Wnd = reinterpret_cast < CEGUI::Window* > ( KeyboardArgs.window );
                if ( Wnd->getType ( ) == "SharpHour/Editbox" )
                {
                    // Open the clipboard
                    OpenClipboard( NULL );

                    // Turn our event window into an editbox
                    CEGUI::Editbox* WndEdit = reinterpret_cast < CEGUI::Editbox* > ( Wnd );

                    // Get the clipboard's data and put it into a char array
                    const char * ClipboardBuffer = reinterpret_cast < const char* > ( GetClipboardData ( CF_TEXT ) );

                    // Check to make sure we have valid data.
                    if ( ClipboardBuffer )
                    {
                        // Put the editbox's data into a string and insert the data if it has not reached it's maximum text length
                        CEGUI::String tmp = WndEdit->getText ();
                        if ( ( strlen ( ClipboardBuffer ) + tmp.length () ) < WndEdit->getMaxTextLength( ) )
                        {
                            // Are there characters selected?
                            size_t sizeCaratIndex = 0;
                            if ( WndEdit->getSelectionLength () > 0 )
                            {
                                // Replace what's selected with the pasted buffer and set the new carat index
                                tmp.replace ( WndEdit->getSelectionStartIndex (), WndEdit->getSelectionLength (), ClipboardBuffer, strlen ( ClipboardBuffer ) );
                                sizeCaratIndex = WndEdit->getSelectionStartIndex () + strlen ( ClipboardBuffer );
                            }
                            else
                            {
                                // If not, insert the clipboard buffer where we were and set the new carat index
                                tmp.insert ( WndEdit->getSelectionStartIndex (), ClipboardBuffer , strlen ( ClipboardBuffer ) );
                                sizeCaratIndex = WndEdit->getCaratIndex () + strlen ( ClipboardBuffer );
                            }

                            // Set the new text and move the carat at the end of what we pasted
                            WndEdit->setText ( tmp );
                            WndEdit->setCaratIndex ( sizeCaratIndex );
                        }
                        else
                        {
                            // Fire an event if the editbox is full
                            WndEdit->fireEvent ( CEGUI::Editbox::EventEditboxFull , CEGUI::WindowEventArgs ( WndEdit ) );
                        }
                    }

                    // Close the clipboard
                    CloseClipboard( );
                }
            }

            break;
        }

        // Select all key
        case CEGUI::Key::A:
        {
            if ( KeyboardArgs.sysKeys & CEGUI::Control )
            {
                // Edit boxes
                CEGUI::Window* Wnd = reinterpret_cast < CEGUI::Window* > ( KeyboardArgs.window );
                if ( Wnd->getType () == "SharpHour/Editbox" )
                {
                    // Turn our event window into an editbox
                    CEGUI::Editbox* WndEdit = reinterpret_cast < CEGUI::Editbox* > ( Wnd );
                    WndEdit->setSelection ( 0, WndEdit->getText ().size () );
                }
                else if ( Wnd->getType () == "SharpHour/MultiLineEditbox" )
                {
                    // Turn our event window into a multiline editbox
                    CEGUI::MultiLineEditbox* WndEdit = reinterpret_cast < CEGUI::MultiLineEditbox* > ( Wnd );
                    WndEdit->setSelection ( 0, WndEdit->getText ().size () );
                }
            }

            break;
        }
    }

    return true;
}


void CLocalGUI::UpdateCursor ( void )
{
    static DWORD dwWidth = CDirect3DData::GetSingleton().GetViewportWidth();
    static DWORD dwHeight = CDirect3DData::GetSingleton().GetViewportHeight();

    static POINT pointStoredPosition;
    static bool bFirstRun = true;
    if ( bFirstRun )
    {
        pointStoredPosition.x = dwWidth / 2;
        pointStoredPosition.y = dwHeight / 2;
        bFirstRun = false;
    }

    // Called in each frame to make sure the mouse is only visible when a GUI control that uses the
    // mouse requires it.
    if ( InputGoesToGUI () || m_bForceCursorVisible )
    {
        // We didn't have focus last pulse?
        if ( !m_bGUIHasInput )
        {
            // Disable the controller
            CCore::GetSingleton ().GetGame ()->GetPad ()->Disable ( true );
            CCore::GetSingleton ().GetGame ()->GetPad ()->Clear ();

            // Restore the mouse cursor to its old position
            SetCursorPos ( pointStoredPosition.x, pointStoredPosition.y );

            // Enable our mouse cursor
            CSetCursorPosHook::GetSingleton ( ).DisableSetCursorPos ();
            m_pGUI->SetCursorEnabled ( true );

            m_bGUIHasInput = true;
        }
    }
    else
    {
        // We had focus last frame?
        if ( m_bGUIHasInput )
        {
            // Restore the controller state
            CCore::GetSingleton ().GetGame ()->GetPad ()->Disable ( false );
            CCore::GetSingleton ().GetGame ()->GetPad ()->Clear ();

            // Save the mouse cursor position
            GetCursorPos ( &pointStoredPosition );

            // Set the mouse back to the center of the screen (to prevent the game from reacting to its movement)
            SetCursorPos ( dwWidth / 2, dwHeight / 2 );

            // Disable our mouse cursor
            CSetCursorPosHook::GetSingleton ( ).EnableSetCursorPos ();
            m_pGUI->SetCursorEnabled ( false );

            m_bGUIHasInput = false;
        }
    }
}


void CLocalGUI::DestroyObjects ( void )
{
    SAFE_DELETE ( m_pConsole );
    SAFE_DELETE ( m_pMainMenu );
    SAFE_DELETE ( m_pChat );
    SAFE_DELETE ( m_pRendererLibrary );
    m_pGUI = NULL;
}


void CLocalGUI::Draw ( void )
{
    // Get the game interface
    CGame* pGame = CCore::GetSingleton ().GetGame ();
    eSystemState SystemState = pGame->GetSystemState ();

    // Update mainmenu stuff
    m_pMainMenu->Update ();

    // If we're ingame, make sure the chatbox is drawn
    if ( SystemState == GS_PLAYING_GAME )
    {
        m_pChat->DoPulse ();
    }
    m_pChat->SetVisible ( SystemState == GS_PLAYING_GAME && m_pMainMenu->GetIsIngame () && !CCore::GetSingleton ().IsOfflineMod () );

    // Make sure the cursor is displayed only when needed
    UpdateCursor ();

    // If we're not at the loadingscreen
    static bool bDelayedFrame = false;
    if ( SystemState != GS_INIT_PLAYING_GAME || !bDelayedFrame )
    {
        // If we have a GUI manager, draw the GUI
        if ( m_pGUI )
        {
            m_pGUI->Draw ( );
        }

        // If the system state was 8, make sure we don't do another delayed frame
        if ( SystemState == GS_INIT_PLAYING_GAME )
        {
            bDelayedFrame = true;
        }
    }
}


CLocalGUI::~CLocalGUI ( void )
{
    // Destroy all GUI elements
    DestroyObjects ();
}


void CLocalGUI::CreateObjects ( CGUI* pGUI )
{
    CFilePathTranslator     FileTranslator;
    string                  WorkingDirectory;
    char                    szCurDir [ 1024 ];

    // Store the GUI manager pointer
    m_pGUI = pGUI;

    // Set the current directory.
    FileTranslator.SetCurrentWorkingDirectory ( "MTA" );
    FileTranslator.GetCurrentWorkingDirectory ( WorkingDirectory );
    GetCurrentDirectory ( sizeof ( szCurDir ), szCurDir );
    SetCurrentDirectory ( WorkingDirectory.c_str ( ) );

    // Set up CEGUI
    CEGUI::Logger::getSingleton ().setLoggingLevel ( CEGUI::Standard );
    CEGUI::Logger::getSingleton ().setLogFilename ( "CEGUI.log" );
    CEGUI::SchemeManager::getSingleton ().loadScheme ( "datafiles/schemes/SharpHour.scheme" );
    CEGUI::System::getSingleton ().setDefaultMouseCursor ( "SharpHour-Images", "MouseArrow" );

    // Create graphical wrapper object and load its font
    m_pRendererLibrary = new CD3DMGEng ( pGUI->GetDevice () );
    m_pRendererLibrary->LoadFontTextureFromFile ( "datafiles\\fonts\\defaultfont.png" );
    m_pRendererLibrary->LoadFontInfoFromFile ( "datafiles\\fonts\\defaultfont.dat" );

    // Load the default font
    CEGUI::Font* pFont = CEGUI::FontManager::getSingleton ().createFont ( "datafiles/fonts/defaultfont.font" );
    pFont->defineFontGlyphs ( ( CEGUI::utf8* ) " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~" );
    pFont->setAutoScalingEnabled ( true );
    CEGUI::System::getSingleton ().setDefaultFont ( pFont );

    // Create chatbox
    m_pChat = new CChat ( m_pGUI, 0.015f, 0.01f );
    m_pChat->SetVisible ( false );

    // Create mainmenu
    m_pMainMenu = new CMainMenu ( m_pGUI );
    m_pMainMenu->SetVisible ( false );

    // Create console
    m_pConsole = new CConsole ( m_pGUI );
    m_pConsole->SetVisible ( false );

    // Return the old current dir.
    SetCurrentDirectory ( szCurDir );

    // Register the global events
    CEGUI::GlobalEventSet::getSingleton ().subscribeEvent ( "Window/KeyDown", CEGUI::Event::Subscriber ( &CLocalGUI::KeyDownHandler, this ) );
    CEGUI::GlobalEventSet::getSingleton ().subscribeEvent ( "Window/Shown", CEGUI::Event::Subscriber ( &CLocalGUI::ShownHandler, this ) );
    CEGUI::GlobalEventSet::getSingleton ().subscribeEvent ( "Window/Hidden", CEGUI::Event::Subscriber ( &CLocalGUI::HiddenHandler, this ) );
}


void CLocalGUI::Restore ( void )
{
    if ( m_pGUI )
    {
        CFilePathTranslator     FileTranslator;
        string                  WorkingDirectory;
        char                    szCurDir [ 1024 ];

        // We must change the current directory here!
        // This is necessary because if we don't, CLocalGUI will try to load
        // files from the wrong path!

        // Set the current directory.
        FileTranslator.SetCurrentWorkingDirectory ( "MTA" );
        FileTranslator.GetCurrentWorkingDirectory ( WorkingDirectory );
        GetCurrentDirectory ( sizeof ( szCurDir ), szCurDir );
        SetCurrentDirectory ( WorkingDirectory.c_str ( ) );

        // Restore the GUI
        m_pGUI->Restore ();

        // Restore our renderer.
        if ( m_pRendererLibrary )
        {
            m_pRendererLibrary->OnRestoreDevice ( );
        }

        // Restore the current directory to default.
        SetCurrentDirectory ( szCurDir );
    }
}


CConsole* CLocalGUI::GetConsole ( void )
{
    return m_pConsole;
}
