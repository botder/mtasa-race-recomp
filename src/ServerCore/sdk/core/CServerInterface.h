/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/core/CServerInterface.h
*  PURPOSE:     Server core interface
*
*****************************************************************************/

#ifndef __CSERVERINTERFACE_H
#define __CSERVERINTERFACE_H

#include "../net/CNetServer.h"
#include "CTCP.h"
#include "CModManager.h"
#include "../xml/CXML.h"

class CServerInterface
{
public:
    virtual CNetServer*     GetNetwork          ( void ) = 0;
    virtual CModManager*    GetModManager       ( void ) = 0;
    virtual CTCP*           GetTCP              ( void ) = 0;
    virtual CXML*           GetXML              ( void ) = 0;
};

#endif
