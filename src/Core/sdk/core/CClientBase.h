/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        sdk/core/CClientBase.h
*  PURPOSE:     Interface of the client module of a mod
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCLIENTBASE_H
#define __CCLIENTBASE_H

class CCoreInterface;
class CExceptionInformation;

class CClientBase
{
public:
    virtual int             ClientInitialize            ( const char* szArguments, CCoreInterface* pCore ) = 0;
    virtual void            ClientShutdown              ( void ) = 0;
    virtual void            PreFrameExecutionHandler    ( void ) = 0;
    virtual void            PostFrameExecutionHandler   ( void ) = 0;
    virtual bool            ProcessCommand              ( const char* szCommandLine ) = 0;
    virtual bool            HandleException             ( CExceptionInformation* pExceptionInformation ) = 0;
};

#endif
