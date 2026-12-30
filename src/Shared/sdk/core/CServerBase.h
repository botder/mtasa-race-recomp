/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/core/CServerBase.h
*  PURPOSE:     Server mod base interface
*
*****************************************************************************/

#ifndef __CSERVERBASE_H
#define __CSERVERBASE_H

#include "CServerInterface.h"

class CServerBase
{
public:
    virtual void        ServerInitialize            ( CServerInterface* pServer ) = 0;
    virtual bool        ServerStartup               ( void ) = 0;
    virtual void        ServerShutdown              ( void ) = 0;

    virtual void        DoPulse                     ( void ) = 0;
    virtual void        HandleInput                 ( char* szCommand ) = 0;
    virtual void        GetTag                      ( char* szInfoTag, int iInfoTag ) = 0;

    virtual bool        IsFinished                  ( void ) = 0;
};

#endif
