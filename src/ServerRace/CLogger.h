/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CLogger.h
*  PURPOSE:     Prints to the console and to a log file
*
*****************************************************************************/

#ifndef __CLOGGER_H
#define __CLOGGER_H

#include <stdio.h>

class CLogger
{
public:
    static void         LogPrintf           ( const char* szFormat, ... );
    static void         LogPrint            ( const char* szText );

    static void         LogPrintfNoStamp    ( const char* szFormat, ... );
    static void         LogPrintNoStamp     ( const char* szText );

    static void         ErrorPrintf         ( const char* szFormat, ... );
    static void         DebugPrintf         ( const char* szFormat, ... );

    static void         SetLogFile          ( const char* szLogFile );

private:
    static FILE*        m_pLogFile;
};

#endif
