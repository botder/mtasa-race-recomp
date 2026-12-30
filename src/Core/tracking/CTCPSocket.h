/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		core/tracking/CTCPSocket.h
*  PURPOSE:		Interface for TCP socket
*  DEVELOPERS:  Cecill Etheredge <ijsf@gmx.net>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CTCPSOCKET_H
#define __CTCPSOCKET_H

#include <windows.h>
#include <winsock.h>

// Custom async-related window message define
#ifndef WM_ASYNCTRAP
    #define WM_ASYNCTRAP        ( WM_USER )
#endif

typedef void (*PFNEVENT) ( void *, void * );

class CTCPSocket
{
public:
    virtual					~CTCPSocket         ( void ) {};

    virtual int				ReadBuffer          ( void* pOutput, int iSize ) = 0;
    virtual int				WriteBuffer         ( const void* pInput, int iSize ) = 0;

    virtual bool            Initialize			( unsigned int uiID ) = 0;

    virtual const char*     GetLastError		( void ) = 0;
	virtual void			FireEvent			( LPARAM lType ) = 0;

	virtual void			SetEventClass		( void* pClass ) = 0;
	virtual void			SetEventRead		( PFNEVENT pEvent ) = 0;
	virtual void			SetEventWrite		( PFNEVENT pEvent ) = 0;
	virtual void			SetEventConnect		( PFNEVENT pEvent ) = 0;
	virtual void			SetEventClose		( PFNEVENT pEvent ) = 0;
};

#endif
