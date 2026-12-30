/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/core/CTCPClientSocket.h
*  PURPOSE:     TCP client socket interface
*
*****************************************************************************/

#ifndef __CTCPCLIENTSOCKET_H
#define __CTCPCLIENTSOCKET_H

#include "CTCPSocket.h"

class CTCPClientSocket : public CTCPSocket
{
public:
    virtual bool            Connect                     ( const char* szHost, unsigned short usPort ) = 0;
    virtual bool            Disconnect                  ( void ) = 0;
    virtual bool            IsConnected                 ( void ) = 0;

    virtual const char*     GetLastError                ( void ) = 0;
};

#endif
