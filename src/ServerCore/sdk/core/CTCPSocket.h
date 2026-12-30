/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/core/CTCPSocket.h
*  PURPOSE:     TCP socket interface
*
*****************************************************************************/

#ifndef __CTCPSOCKET_H
#define __CTCPSOCKET_H

class CTCPSocket
{
public:
    virtual             ~CTCPSocket         ( void ) {};

    virtual int         ReadBuffer          ( void* pOutput, int iSize ) = 0;
    virtual int         WriteBuffer         ( const void* pInput, int iSize ) = 0;
};

#endif
