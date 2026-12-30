/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        CServerImpl.cpp
*  PURPOSE:     Server class
*
*****************************************************************************/

#include "CServerImpl.h"
#include "ErrorCodes.h"
#include <conio.h>
#include <stdio.h>
#include <string.h>

// Define libraries
char szNetworkLibName[] = "net.dll";

CServerImpl::CServerImpl ( void )
{
    // Init
    m_pNetwork = NULL;
    m_bRequestedQuit = false;
    memset ( &m_szInputBuffer, 0, sizeof ( m_szInputBuffer ) * sizeof ( char ) );
    memset ( &m_szTag, 0, sizeof ( m_szTag ) * sizeof ( char ) );
    m_uiInputCount = 0;

    // Create the TCP interface
    m_pTCP = new CTCPImpl;
    if ( !m_pTCP->Initialize () )
    {
        printf ( "WARNING: Initializing TCP failed ('%s')\n", m_pTCP->GetLastError () );
    }

    // Create our stuff
    m_pXML = new CXMLImpl;
    m_pModManager = new CModManagerImpl ( this );
}


CServerImpl::~CServerImpl ( void )
{
    // Destroy our stuff
    delete m_pModManager;
    delete m_pTCP;
    delete m_pXML;
}


CNetServer* CServerImpl::GetNetwork ( void )
{
    return m_pNetwork;
}


CModManager* CServerImpl::GetModManager ( void )
{
    return m_pModManager;
}


CTCP* CServerImpl::GetTCP ( void )
{
    return m_pTCP;
}


CXML* CServerImpl::GetXML ( void )
{
    return m_pXML;
}


int CServerImpl::Run ( int iArgumentCount, char* szArguments [] )
{
    // Get the console handle
    m_hConsole = GetStdHandle ( STD_OUTPUT_HANDLE );

    // Enable the default grey color with a black background
    SetConsoleTextAttribute ( m_hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE );

    // Get the console's width
    CONSOLE_SCREEN_BUFFER_INFO ScrnBufferInfo;
    GetConsoleScreenBufferInfo ( m_hConsole, &ScrnBufferInfo );

    // Adjust the console's screenbuffer so we can disable a bar at the top
    ScrnBufferInfo.dwSize.Y = ScrnBufferInfo.srWindow.Bottom + 1;

    SetConsoleWindowInfo ( m_hConsole, TRUE, &ScrnBufferInfo.srWindow );
    SetConsoleScreenBufferSize ( m_hConsole, ScrnBufferInfo.dwSize );

    // Welcome text
    printf ( "MTA:BLUE Server for MTA:SA\n\n" );

    // Load the network DLL
    if ( m_NetworkLibrary.Load ( szNetworkLibName ) )
    {
        // Grab the network interface
        InitNetServerInterface pfnInitNetServerInterface = (InitNetServerInterface) ( m_NetworkLibrary.GetProcedureAddress ( "InitNetServerInterface" ) );
        if ( pfnInitNetServerInterface )
        {
            // Call it to grab the network interface class
            m_pNetwork = pfnInitNetServerInterface ();
            if ( m_pNetwork )
            {
                // Make the modmanager load our mod
                if ( m_pModManager->Load ( "race" ) )   // Hardcoded for now
                {
                    // Enter our mainloop
                    MainLoop ();
                }
                else
                {
                    // Couldn't load our mod
                    printf ( "Press Q to shut down the server!\n" );
                    WaitForKey ( 'q' );
                    return ERROR_LOADING_MOD;
                }
            }
            else
            {
                // The initialization function failed
                printf ( "ERROR: Initialization function in '%s' failed!\n", szNetworkLibName );
                printf ( "Press Q to shut down the server!\n" );
                WaitForKey ( 'q' );
                return ERROR_NETWORK_LIBRARY_FAILED;
            }
        }
        else
        {
            // Couldn't find the InitNetServerInterface func
            printf ( "ERROR: No initialization function in '%s'!\n", szNetworkLibName );
            printf ( "Press Q to shut down the server!\n" );
            WaitForKey ( 'q' );
            return ERROR_NETWORK_LIBRARY_FAILED;
        }
    }
    else
    {
        // Couldn't load it
        printf ( "ERROR: Loading network library (%s) failed!\n", szNetworkLibName );
        printf ( "Press Q to shut down the server!\n" );
        WaitForKey ( 'q' );
        return ERROR_NO_NETWORK_LIBRARY;
    }

    // Normal termination
    return ERROR_NO_ERROR;
}


void CServerImpl::MainLoop ( void )
{
    // Loop until a termination is requested
    while ( !m_bRequestedQuit )
    {
        // Show the info tag, 80 is a fixed length
        char szInfoTag [80] = { '\0' };
        m_pModManager->GetTag ( &szInfoTag [0], 80 );
        ShowInfoTag ( szInfoTag );

        // Handle the interpreter input
        HandleInput ();

        // Pulse the modmanager
        m_pModManager->DoPulse ();

        if ( m_pModManager->IsFinished () )
        {
            m_bRequestedQuit = true;
        }

        // Limit the pulses to avoid heavy CPU usage
        Sleep ( 10 );
    }

    // Unload the current mod
    m_pModManager->Unload ();
}

/*************************/
/* Tag color interpreter */
/* --------------------- */
/* 128 | white           */
/* 129 | grey            */
/* 130 | red             */
/* 131 | green           */
/* 132 | blue            */
/* 133 | light red       */
/* 134 | light green     */
/* 135 | light blue      */
/*************************/
void CServerImpl::ShowInfoTag ( char* szTag )
{
    // Get the console's width
    CONSOLE_SCREEN_BUFFER_INFO ScrnBufferInfo;
    GetConsoleScreenBufferInfo ( m_hConsole, &ScrnBufferInfo );

    COORD BufferSize = { ScrnBufferInfo.dwSize.X, 1 };
    COORD TopLeft = { 0, ScrnBufferInfo.srWindow.Top };
    SMALL_RECT Region = { 0, ScrnBufferInfo.srWindow.Top, ScrnBufferInfo.dwSize.X, 1 };

    // If the screenbuffer doesn't exist yet, or if the tag is changed
    if ( m_ScrnBuffer == NULL || strcmp ( szTag, m_szTag ) )
    {
        int ScrnBufferCount = 0;
        strcpy ( m_szTag, szTag );

        // Construct the screenbuffer
        for ( int i = 0 ; i < ScrnBufferInfo.dwSize.X ; i++ )
        {
            if ( szTag [i] == NULL )
            {
                // No more tag data, so fill it up with spaces and break the loop
                for ( int j = ScrnBufferCount ; j < ScrnBufferInfo.dwSize.X ; j++ )
                {
                    m_ScrnBuffer [j].Char.AsciiChar = ' ';
                    m_ScrnBuffer [j].Attributes = BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE;
                }
                break;
            }
            else
            {
                // The color interpreter
                switch ( ( unsigned char ) ( szTag [i] ) )
                {
                    case 128: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE; break;
                    case 129: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE; break;
                    case 130: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_RED; break;
                    case 131: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_GREEN; break;
                    case 132: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_BLUE; break;
                    case 133: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_INTENSITY | FOREGROUND_RED; break;
                    case 134: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_INTENSITY | FOREGROUND_GREEN; break;
                    case 135: m_ScrnBuffer [ScrnBufferCount].Attributes = FOREGROUND_INTENSITY | FOREGROUND_BLUE; break;
                    default: m_ScrnBuffer [ScrnBufferCount].Attributes = 0; break;
                }

                if ( (unsigned char)szTag [i] > 127 )
                {
                    // If this is a color code, skip to the next character, so we can color that one
                    i++;
                }
                m_ScrnBuffer [ScrnBufferCount].Char.AsciiChar = szTag [i];

                // Enable a grey background
                m_ScrnBuffer [ScrnBufferCount++].Attributes |= ( BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE );
            }
        }
    }
    WriteConsoleOutput ( m_hConsole, m_ScrnBuffer, BufferSize, TopLeft, &Region );
}


void CServerImpl::HandleInput ( void )
{
    int iStdIn = 0;

    // Get the STDIN input
    if ( kbhit () )
    {
        iStdIn = getch ();
    }

    if ( iStdIn == NULL )
        return;

    // Add the character to the buffer
    if ( m_uiInputCount >= sizeof ( m_szInputBuffer ) )
    {
        memset ( &m_szInputBuffer, 0, sizeof ( m_szInputBuffer ) );
        m_uiInputCount = 0;
    }

    switch ( iStdIn )
    {
        case '\n':  // Newlines and carriage returns
        case '\r':
            // Echo a newline
            printf ( "\n" );

            if ( m_uiInputCount > 0 )
            {
                // Check for the most important command: quit
                if ( !stricmp ( m_szInputBuffer, "quit" ) || !stricmp ( m_szInputBuffer, "exit" ) )
                {
                    m_bRequestedQuit = true;
                }
                else
                {
                    // Otherwise, pass the command to the mod's input handler
                    m_pModManager->HandleInput ( m_szInputBuffer );
                }
            }

            memset ( &m_szInputBuffer, 0, sizeof ( m_szInputBuffer ) );
            m_uiInputCount = 0;
        break;

        case KEY_BACKSPACE: // Backspace
            // Insert a blank space + backspace
            printf ( "%c %c", 0x08, 0x08 );
            m_uiInputCount--;
            m_szInputBuffer [m_uiInputCount] = 0;
        break;

        case KEY_EXTENDED:  // We have to use a prefix code, this routine opens an extra switch
            // Color the text
            SetConsoleTextAttribute ( m_hConsole, FOREGROUND_GREEN | FOREGROUND_RED );
            if ( kbhit () )
            {
                iStdIn = getch ();
            }
            switch ( iStdIn )
            {
                case KEY_LEFT:
                {
                    char szBuffer [255];
                    memset ( szBuffer, 0, sizeof ( szBuffer ) );

                    if ( m_uiInputCount > 0 )
                    {
                        m_uiInputCount--;
                    }
                    strncpy ( &szBuffer [0], &m_szInputBuffer [0], m_uiInputCount );
                    szBuffer [m_uiInputCount] = 0;
                    printf ( "\r%s", szBuffer );
                    break;
                }

                case KEY_RIGHT:
                {
                    char szBuffer [255];
                    memset ( szBuffer, 0, sizeof ( szBuffer ) );

                    if ( m_uiInputCount < strlen ( m_szInputBuffer ) )
                    {
                        m_uiInputCount++;
                    }
                    strncpy ( &szBuffer [0], &m_szInputBuffer [0], m_uiInputCount );
                    szBuffer [m_uiInputCount] = 0;
                    printf ( "\r%s", szBuffer );
                    break;
                }
            }
            // Restore the color
            SetConsoleTextAttribute ( m_hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE );
        break;

        default:
            // Color the text
            SetConsoleTextAttribute ( m_hConsole, FOREGROUND_GREEN | FOREGROUND_RED );

            // Echo the input
            printf ( "%c", iStdIn );

            m_szInputBuffer [m_uiInputCount++] = iStdIn;

            // Restore the color
            SetConsoleTextAttribute ( m_hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE );
        break;
    }
}


void CServerImpl::WaitForKey ( int iKey )
{
    for ( ;; )
    {
        // Is the key pressed?
        if ( IsKeyPressed ( iKey ) )
        {
            return;
        }

        // Limit the looping a little to prevent heavy CPU usage
        Sleep ( 10 );
    }
}


bool CServerImpl::IsKeyPressed ( int iKey )
{
    // Is the key pressed?
    if ( kbhit () )
    {
        return getch () == iKey;
    }

    // Not pressed
    return false;
}
