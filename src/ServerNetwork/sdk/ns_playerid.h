/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        sdk/ns_playerid.h
*  PURPOSE:     Net server player ID
*
*****************************************************************************/

#ifndef __NS_PLAYERID_H
#define __NS_PLAYERID_H

class NetServerPlayerID
{
public:
    unsigned long   m_uiBinaryAddress;
    unsigned short  m_usPort;

public:
    NetServerPlayerID ( void )
    {
        m_uiBinaryAddress = 0xFFFFFFFF;
        m_usPort = 0xFFFF;
    };

    ~NetServerPlayerID ( void ) {};

    unsigned long   GetBinaryAddress    ( void ) const  { return m_uiBinaryAddress; };
    unsigned short  GetPort             ( void ) const  { return m_usPort; };
};

#endif
