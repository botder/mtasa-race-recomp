/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CNetAPI.h
*  PURPOSE:     Player synchronization
*
*****************************************************************************/

#ifndef __CNETAPI_H
#define __CNETAPI_H

class CNetAPI
{
public:
    CNetAPI ( CClientManager* pManager );

    void DoPulse ( void );
    bool ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );

private:
    bool HasControllerStateChanged ( CClientPlayerModel* pModel );
    bool IsFullSyncNeeded ( void );

    void ReadFullKeySync ( CClientPlayer* pPlayer, NetBitStreamInterface& bitStream );
    void WriteFullKeySync ( NetBitStreamInterface& bitStream );
    void WriteVehicleSync ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream );
    void ReadSmallKeySync ( CClientPlayer* pPlayer, NetBitStreamInterface& bitStream );
    void WriteSmallKeySync ( NetBitStreamInterface& bitStream );
    void ReadFullVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream );
    void ReadSmallVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream );
    void WriteFullVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream );
    void WriteSmallVehicleSpecific ( CClientVehicle* pVehicle, NetBitStreamInterface& bitStream );
    void ReadVehicleSync ( CClientPlayer* pPlayer, CClientVehicle* pVehicle, NetBitStreamInterface& bitStream );

    CClientManager* m_pManager;
    CClientPlayerManager* m_pPlayerManager;
    CClientVehicleManager* m_pVehicleManager;
    unsigned long m_ulLastSyncTime;
};

#endif
