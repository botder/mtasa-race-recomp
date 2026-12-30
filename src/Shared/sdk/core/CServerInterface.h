/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server
*  FILE:        sdk/core/CServerInterface.h
*  PURPOSE:     Server core interface
*
*****************************************************************************/

#ifndef __CSERVERINTERFACE_H
#define __CSERVERINTERFACE_H

// Forward declarations only: race.dll has its own CTCP classes.
class CModManager;
class CNetServer;
class CTCP;
class CXML;

class CServerInterface
{
public:
    virtual CNetServer*     GetNetwork          ( void ) = 0;
    virtual CModManager*    GetModManager       ( void ) = 0;
    virtual CTCP*           GetTCP              ( void ) = 0;
    virtual CXML*           GetXML              ( void ) = 0;
};

#endif
