/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CLogger.cpp
*  PURPOSE:     Log file
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"
#include <iomanip>

using namespace std;

#define vsnprintf _vsnprintf
#define MAX_STRING_LENGTH 2048

template<> CLogger * CSingleton< CLogger >::m_pSingleton = NULL;

CLogger::CLogger ( )
{
}


CLogger::~CLogger ( )
{
}


// Nothing calls the functions below, so the linker drops them. The original must have had functions like these:
// its string::append comes from this file. WriteDebugEventInt of v1.0 is left out, because its string stream changes other functions.
void CLogger::WriteEvent ( string EventDescription )
{
    SYSTEMTIME SystemTime;

    // Ask windows for the system time.
    GetLocalTime ( &SystemTime );

    // Add a log entry.
    File << "[EVENT] " << setw ( 2 )           << setfill ( '0' )
                       << SystemTime.wMonth    << "-"
                       << setw ( 2 )           << setfill ( '0' )
                       << SystemTime.wDay      << "-"
                       << setw ( 4 )           << setfill ( '0' )
                       << SystemTime.wYear     << " @ "
                       << setw ( 2 )           << setfill ( '0' )
                       << SystemTime.wHour     << ":"
                       << setw ( 2 )           << setfill ( '0' )
                       << SystemTime.wMinute   << ":"
                       << setw ( 2 )           << setfill ( '0' )
                       << SystemTime.wSecond   << " # "
                       << EventDescription     << endl;
}


void CLogger::OutputDebugMessage ( string DebugMessage )
{
    #ifdef MTA_DEBUG
        WriteEvent ( DebugMessage );
        OutputDebugString ( DebugMessage.c_str ( ) );
    #endif
}


void CLogger::WriteErrorEventInt ( string ErrorMessage )
{
    // Show user an error message box.
    MessageBox ( 0, ErrorMessage.c_str ( ), "[ERROR EVENT]", MB_ICONEXCLAMATION );

    // Write this event to the event log.
    WriteEvent ( ErrorMessage );
}


void CLogger::ErrorPrintf ( const char* szFormat, ... )
{
    // Put the timestamp at the beginning of the string
    char szBuffer [MAX_STRING_LENGTH];

    // Convert it to a string
    va_list marker;
    va_start ( marker, szFormat );
    vsnprintf ( szBuffer, MAX_STRING_LENGTH, szFormat, marker );
    va_end ( marker );

    // Print it to the console
    WriteEvent ( szBuffer );
}
