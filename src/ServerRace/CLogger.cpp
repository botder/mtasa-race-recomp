/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CLogger.cpp
*  PURPOSE:     Prints to the console and to a log file
*
*****************************************************************************/

#include "StdInc.h"

using namespace std;

FILE* CLogger::m_pLogFile = NULL;

#define MAX_STRING_LENGTH 2048
void CLogger::LogPrintf ( const char* szFormat, ... )
{
    // Put the timestamp at the beginning of the string
    char szBuffer [MAX_STRING_LENGTH];
    time_t timeNow;
    time ( &timeNow );
    tm* pCurrentTime = localtime ( &timeNow );
    strftime ( szBuffer, 32, "[%H:%M:%S] ", pCurrentTime );

    // Put the rest of the string sent to us into the rest of the buffer
    va_list marker;
    va_start ( marker, szFormat );
    _vsnprintf ( szBuffer + 11, MAX_STRING_LENGTH - 11, szFormat, marker );
    va_end ( marker );

    // Print it in the console
    printf ( "%s", szBuffer );

    // If we got a file, print it to that too
    if ( m_pLogFile )
    {
        fprintf ( m_pLogFile, "%s", szBuffer );
        fflush ( m_pLogFile );
    }
}


void CLogger::LogPrint ( const char* szText )
{
    // Send it to LogPrintf as a non-format string
    LogPrintf ( "%s", szText );
}


void CLogger::LogPrintfNoStamp ( const char* szFormat, ... )
{
    // Convert to a printable string
    char szBuffer [MAX_STRING_LENGTH];
    va_list marker;
    va_start ( marker, szFormat );
    _vsnprintf ( szBuffer, MAX_STRING_LENGTH, szFormat, marker );
    va_end ( marker );

    // Print it in the console
    printf ( "%s", szBuffer );

    // If we got a file, print it to that too
    if ( m_pLogFile )
    {
        fprintf ( m_pLogFile, "%s", szBuffer );
        fflush ( m_pLogFile );
    }
}


void CLogger::LogPrintNoStamp ( const char* szText )
{
    LogPrintfNoStamp ( "%s", szText );
}


void CLogger::ErrorPrintf ( const char* szFormat, ... )
{
    // Put the timestamp at the beginning of the string
    char szBuffer [MAX_STRING_LENGTH];
    time_t timeNow;
    time ( &timeNow );
    tm* pCurrentTime = localtime ( &timeNow );
    strftime ( szBuffer, 32, "[%H:%M:%S] ERROR: ", pCurrentTime );

    // Convert it to a string
    va_list marker;
    va_start ( marker, szFormat );
    _vsnprintf ( szBuffer + 18, MAX_STRING_LENGTH - 18, szFormat, marker );
    va_end ( marker );

    // Print it to the console
    printf ( "%s", szBuffer );

    // If we got a file, print it to that too
    if ( m_pLogFile )   
    {
        fprintf ( m_pLogFile, "%s", szBuffer );
        fflush ( m_pLogFile );
    }
}


void CLogger::DebugPrintf ( const char* szFormat, ... )
{
}


void CLogger::SetLogFile ( const char* szLogFile )
{
    // Eventually delete our current file
    if ( m_pLogFile )
    {
        fclose ( m_pLogFile );
        m_pLogFile = NULL;
    }

    // Got a new filename?
    if ( szLogFile )
    {
        m_pLogFile = fopen ( szLogFile, "a+" );
    }
}
