/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCommandFuncs.h
*  PURPOSE:     Handlers of the commands
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCOMMANDFUNCS_H
#define __CCOMMANDFUNCS_H

class CCommandFuncs
{
public:
    static void         Help                ( const char* szParameters );
    static void         Exit                ( const char* szParameters );
    static void         Ver                 ( const char* szParameters );
    static void         Time                ( const char* szParameters );
    static void         Load                ( const char* szParameters );
    static void         Unload              ( const char* szParameters );
};

#endif
