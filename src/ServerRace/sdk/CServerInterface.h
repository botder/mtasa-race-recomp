/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        sdk/CServerInterface.h
*  PURPOSE:     Interface of the server core
*
*****************************************************************************/

#ifndef __CSERVERINTERFACE_H
#define __CSERVERINTERFACE_H

class CNetServer;
class CXML;

class CServerInterface
{
public:
    virtual CNetServer*         GetNetwork          ( void ) = 0;
    virtual class CModManager*  GetModManager       ( void ) = 0;
    virtual class CTCP*         GetTCP              ( void ) = 0;
    virtual CXML*               GetXML              ( void ) = 0;
};

#endif
