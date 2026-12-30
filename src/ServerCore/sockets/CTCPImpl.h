/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sockets/CTCPImpl.h
*  PURPOSE:     TCP class
*
*****************************************************************************/

#ifndef __CTCPIMPL_H
#define __CTCPIMPL_H

#include "../sdk/core/CTCP.h"
#include "CTCPClientSocketImpl.h"

class CTCPImpl : public CTCP
{
public:
                                            CTCPImpl            ( void );
                                            ~CTCPImpl           ( void );

    CTCPClientSocket*                       CreateClient        ( void );
    CTCPServerSocket*                       CreateServer        ( void );

    void                                    DestroyClient       ( CTCPClientSocket* pClient );
    void                                    DestroyServer       ( CTCPServerSocket* pServer );

    const char*                             GetLastError        ( void );

    bool                                    Initialize          ( void );

private:
    bool                                    m_bInitialized;
    char                                    m_szLastError       [128];
};

#endif
