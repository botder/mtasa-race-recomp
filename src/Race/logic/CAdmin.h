/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CAdmin.h
*  PURPOSE:     Admin commands and messages
*
*****************************************************************************/

#ifndef __CADMIN_H
#define __CADMIN_H

class CAdmin
{
public:
    CAdmin ( void );

    void SendCommand ( const char* szCommand );
    void SendLogin ( const char* szPassword );
    bool ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );

private:
    void Packet_Message ( NetBitStreamInterface& bitStream );
    void Packet_Login ( NetBitStreamInterface& bitStream );
    void Packet_Kick ( NetBitStreamInterface& bitStream );
    void Packet_Ban ( NetBitStreamInterface& bitStream );
    void Packet_Mute ( NetBitStreamInterface& bitStream );
    void Packet_Freeze ( NetBitStreamInterface& bitStream );

    unsigned long m_ulUnknown00;
};

#endif
