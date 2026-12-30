/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CVehiclePickup.h
*  PURPOSE:     Pickup that changes the vehicle
*
*****************************************************************************/

#ifndef __CVEHICLEPICKUP_H
#define __CVEHICLEPICKUP_H

#include "CPickup.h"

class CVehiclePickup : public CPickup
{
public:
                            CVehiclePickup              ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager, unsigned short usVehicle );

    bool                    LoadFromXML                 ( CXMLNode* pNode );
    unsigned int            GetType                     ( void )                                                    { return PICKUP_TYPE_VEHICLE; };
    void                    Use                         ( CPlayer* pPlayer );

    unsigned short          GetVehicleModel             ( void );

private:
    bool                    ReadVehicle                 ( CXMLNode* pNode );

    unsigned short          m_usVehicle;
};

#endif
