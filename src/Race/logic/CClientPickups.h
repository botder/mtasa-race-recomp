/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CClientPickups.h
*  PURPOSE:     Race pickups
*
*****************************************************************************/

#ifndef __CCLIENTPICKUPS_H
#define __CCLIENTPICKUPS_H

class CClientPickups
{
public:
    CClientPickups ( CClientManager* pManager, CPickupManager* pPickupManager );
    ~CClientPickups ( void );

    void DoPulse ( void );
    bool ProcessPacket ( unsigned char ucPacketID, NetBitStreamInterface& bitStream );
    void ResetCurrent ( void ) { m_pCurrent = NULL; }

private:
    CPickup* Create ( unsigned char ucType, unsigned short usID, const CVector& vecPosition );
    void Packet_PickupList ( NetBitStreamInterface& bitStream );
    void Packet_PickupHit ( NetBitStreamInterface& bitStream );

    CClientManager* m_pManager;
    CPickupManager* m_pPickupManager;
    CPickup* m_pCurrent;
};

#endif
