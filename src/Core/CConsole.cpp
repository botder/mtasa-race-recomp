/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CConsole.cpp
*  PURPOSE:     Console window
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

using std::string;

CConsole::CConsole ( CGUI* pManager, CGUIElement* pParent )
{
    // Store the GUI manager pointer.
    m_pManager = pManager;

    // Allocate a console history manager.
    m_pConsoleHistory = new CConsoleHistory ( CONSOLE_HISTORY_LENGTH );

    // Initialize the history index.
    m_iHistoryIndex = -1;

    // Create GUI elements.
    CreateElements ();

    // Add the events
    m_pWindow->SetCloseClickHandler ( GUI_CALLBACK ( &CConsole::OnCloseButtonClick, this ) );
    m_pInput->SetTextAcceptedHandler ( GUI_CALLBACK ( &CConsole::Edit_OnTextAccepted, this ) );
    m_pHistory->SetTextChangedHandler ( GUI_CALLBACK ( &CConsole::History_OnTextChanged, this ) );
}


CConsole::~CConsole ( void )
{
    // Destroy the window
    if ( m_pWindow )
        delete m_pWindow;

    // Delete the console history
    if ( m_pConsoleHistory )
        delete m_pConsoleHistory;
}


void CConsole::Echo ( const char* szText )
{
    // Append the text
    CEGUI::String strBuffer = m_pHistory->GetText ();
    strBuffer += CEGUI::String ( szText );

    // Only keep the end of it
    size_t sizeLength = strBuffer.length ();
    if ( sizeLength > CONSOLE_SIZE )
    {
        m_pHistory->SetText ( CEGUI::String ( strBuffer.c_str () + sizeLength - CONSOLE_SIZE ) );
    }
    else
    {
        m_pHistory->SetText ( strBuffer );
    }
}


void CConsole::Print ( const char* szText )
{
    Echo ( szText );
}


void CConsole::Printf ( const char* szFormat, ... )
{
    char szBuffer [1024];
    va_list ap;

    va_start ( ap, szFormat );
    _vsnprintf ( szBuffer, 1024, szFormat, ap );
    va_end ( ap );

    Echo ( szBuffer );
}


void CConsole::Clear ( void )
{
    // Clear the entire history box
    if ( m_pHistory )
    {
        m_pHistory->SetText ( "" );
    }
}


bool CConsole::IsVisible ( void )
{
    return m_pWindow->IsVisible ();
}


void CConsole::SetVisible ( bool bVisible )
{
    CCore::GetSingleton ().GetMultiplayer ()->DisablePadHandler ( bVisible );

    m_pWindow->SetVisible ( bVisible );

    // Focus the editbox if we're being shown, otherwise remove the focus
    if ( bVisible )
    {
        m_pInput->Activate ();
    }
    else
    {
        m_pInput->Deactivate ();
    }
}


void CConsole::Show ( void )
{
    SetVisible ( true );
}


void CConsole::Hide ( void )
{
    SetVisible ( false );
}


bool CConsole::OnCloseButtonClick ( const CEGUI::EventArgs& Args )
{
    // Hide ourselves
    SetVisible ( false );
    return true;
}


bool CConsole::Edit_OnTextAccepted ( const CEGUI::EventArgs& Args )
{
    CEGUI::String strInput;
    CEGUI::String strUnused;
    string strCmd;
    string strCmdLine;

    // Get the text out of the editbox and save it in the console history
    strInput = m_pInput->GetText ();
    m_pConsoleHistory->Add ( strInput.c_str () );

    // Clear the editbox
    m_pInput->SetText ( CEGUI::String ( "", 0 ) );

    // Reset the history index
    m_iHistoryIndex = -1;

    // Add the text to the history buffer
    Echo ( strInput.c_str () );

    // Get the command and its parameters
    GetCommandInfo ( strInput.c_str (), strCmd, strCmdLine );

    // Execute the command
    CCommands::GetSingleton ().Execute ( strCmd.c_str (), strCmdLine.c_str () );

    // Success
    return true;
}


bool CConsole::History_OnTextChanged ( const CEGUI::EventArgs& Args )
{
    // Make the console scroll
    m_pHistory->SetCaratAtEnd ();
    return true;
}


void CConsole::SetNextHistoryText ( void )
{
    // If we're at the end of our list
    if ( m_iHistoryIndex == CONSOLE_HISTORY_LENGTH )
        return;

    if ( m_iHistoryIndex < 0 )
        m_iHistoryIndex = 0;
    else
        m_iHistoryIndex++;

    const char* szItem = m_pConsoleHistory->Get ( m_iHistoryIndex );
    if ( szItem )
    {
        // Set the text to the current selected history text and move the carat to the end
        m_pInput->SetText ( szItem );
        m_pInput->SetCaratAtEnd ();
    }
    else
    {
        m_iHistoryIndex--;
    }
}


void CConsole::SetPreviousHistoryText ( void )
{
    if ( m_iHistoryIndex > 0 )
    {
        const char* szItem = m_pConsoleHistory->Get ( m_iHistoryIndex - 1 );
        if ( szItem )
        {
            // Set the text to the current selected history text and move the carat to the end
            m_pInput->SetText ( szItem );
            m_pInput->SetCaratAtEnd ();

            m_iHistoryIndex--;
        }
    }
}


void CConsole::GetCommandInfo ( const string& strIn, string& strCmdOut, string& strCmdLineOut )
{
    // Find the first space
    int iSpace = strIn.find ( ' ' );
    if ( iSpace > 0 )
    {
        // Copy the command and the parameters into our buffers
        strCmdOut = strIn.substr ( 0, iSpace ).c_str ();
        strCmdLineOut = strIn.substr ( iSpace + 1, strIn.length () - 1 ).c_str ();
    }
    else
    {
        strCmdOut = strIn.c_str ();
        strCmdLineOut = "";
    }
}


void CConsole::CreateElements ( CGUIElement* pParent )
{
    // Create window
    m_pWindow = m_pManager->CreateWnd ( pParent, "Console" );
    m_pWindow->SetAlwaysOnTop ( true );
    m_pWindow->SetPosition ( 0.55f, 0.45f );
    m_pWindow->SetSize ( 0.4f, 0.5f );
    m_pWindow->SetSizingEnabled ( false );

    // Create the history widget
    m_pHistory = m_pManager->CreateMemo ( m_pWindow );
    m_pHistory->SetPosition ( 0.02f, 0.08f );
    m_pHistory->SetSize ( 0.96f, 0.79f );
    m_pHistory->SetReadOnly ( true );

    // Create the text accept widget
    m_pInput = m_pManager->CreateEdit ( m_pWindow );
    m_pInput->SetPosition ( 0.02f, 0.88f );
    m_pInput->SetSize ( 0.96f, 0.1f );
}
