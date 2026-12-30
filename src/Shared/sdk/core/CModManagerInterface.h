/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/core/CModManagerInterface.h
*  PURPOSE:     Mod manager interface
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMODMANAGERINTERFACE_H
#define __CMODMANAGERINTERFACE_H

class CModManagerInterface
{
public:
    virtual void            RequestLoad         ( const char* szModName, const char* szArguments ) = 0;
    virtual void            RequestLoadDefault  ( const char* szArguments ) = 0;
    virtual void            RequestUnload       ( void ) = 0;
};

#endif
