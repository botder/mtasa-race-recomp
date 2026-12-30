/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CServer.h
*  PURPOSE:     The mod as the server core sees it
*
*****************************************************************************/

#ifndef __CSERVER_H
#define __CSERVER_H

#include "sdk/core/CServerInterface.h"

class CGame;

class CServerBase
{
public:
    virtual void            ServerInitialize            ( CServerInterface* pServerInterface ) = 0;
    virtual bool            ServerStartup               ( void ) = 0;
    virtual void            ServerShutdown              ( void ) = 0;
    virtual void            DoPulse                     ( void ) = 0;
    virtual void            HandleInput                 ( char* szText ) = 0;
    virtual void            GetTag                      ( char* szBuffer, int iLength ) = 0;
    virtual bool            IsFinished                  ( void ) = 0;
};

class CServer : public CServerBase
{
public:
                            CServer                     ( void ) throw ();
    virtual                 ~CServer                    ( void );

    void                    ServerInitialize            ( CServerInterface* pServerInterface );
    bool                    ServerStartup               ( void );
    void                    ServerShutdown              ( void );
    void                    DoPulse                     ( void );
    void                    HandleInput                 ( char* szText );
    void                    GetTag                      ( char* szBuffer, int iLength );
    bool                    IsFinished                  ( void );

private:
    CGame*                  m_pGame;
};

#endif
