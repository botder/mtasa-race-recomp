/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CPacketHandlers.h
*  PURPOSE:     Handlers of packets 57 and 65
*
*****************************************************************************/

#ifndef __CPACKETHANDLERS_H
#define __CPACKETHANDLERS_H

class CPacketHandler57
{
public:
    CPacketHandler57 ( void );
    ~CPacketHandler57 ( void );

    void ProcessPacket ( NetBitStreamInterface& bitStream );

private:
    unsigned int m_uiUnknown [ 4 ];
};

// Answers checks of the server: memory values, checksums of memory and loaded modules.
// ProcessPacket is still obfuscated in the unpacked file (0x10002bc0) and was recreated from its behaviour
class CPacketHandler65
{
public:
    CPacketHandler65 ( CClientManager* pManager ) { m_pManager = pManager; }

    bool ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );

private:
    CClientManager* m_pManager;
};

#endif
