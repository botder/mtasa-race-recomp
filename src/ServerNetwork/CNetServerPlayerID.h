/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        CNetServerPlayerID.h
*  PURPOSE:     Net server player ID made from a RakNet player ID
*
*****************************************************************************/

#ifndef __CNETSERVERPLAYERID_H
#define __CNETSERVERPLAYERID_H

#include "sdk/net/ns_playerid.h"
#include "raknet/NetworkTypes.h"

class CNetServerPlayerID : public NetServerPlayerID
{
public:
    CNetServerPlayerID ( const PlayerID& playerID )
    {
        m_uiBinaryAddress = playerID.binaryAddress;
        m_usPort = playerID.port;
    };

    virtual ~CNetServerPlayerID ( void ) {};
};

#endif
