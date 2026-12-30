/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CLogger.h
*  PURPOSE:     Log file
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CLOGGER_H
#define __CLOGGER_H

#include "CSingleton.h"
#include <fstream>
#include <string>

// Nothing opens the file, and nothing calls the functions that write to it.
class CLogger : public CSingleton < CLogger >
{
public:
                        CLogger             ( );
                       ~CLogger             ( );

    void                WriteEvent          ( std::string EventDescription );
    void                OutputDebugMessage  ( std::string DebugMessage );
    void                WriteErrorEventInt  ( std::string ErrorMessage );
    void                ErrorPrintf         ( const char* szFormat, ... );

private:
    std::fstream        File;
};

#endif
