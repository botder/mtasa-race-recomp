/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sockets/CTCPClientSocketImpl.h
*  PURPOSE:     TCP client socket class
*
*****************************************************************************/

#ifndef __CTCPCLIENTSOCKETIMPL_H
#define __CTCPCLIENTSOCKETIMPL_H

// The original has a few inline functions in front of the socket interfaces, <exception> has as many
#include <exception>
#include "../sdk/core/CTCPClientSocket.h"

#include <windows.h>
#include <winsock.h>
#include <stdio.h>
#include <string.h>

class CTCPClientSocketImpl : public CTCPClientSocket
{
public:
                    CTCPClientSocketImpl            ( void );
                    ~CTCPClientSocketImpl           ( void );

    bool            Connect                         ( const char* szHost, unsigned short usPort );
    bool            Disconnect                      ( void );
    bool            IsConnected                     ( void );

    const char*     GetLastError                    ( void );

    int             ReadBuffer                      ( void* pOutput, int iSize );
    int             WriteBuffer                     ( const void* pInput, int iSize );

    bool            Initialize                      ( void );

private:
    bool            m_bIsConnected;
    char            m_szLastError [128];

    unsigned int    m_Socket;
};

#endif
