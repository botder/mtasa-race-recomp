/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CRepairPickup.h
*  PURPOSE:     Pickup that repairs the vehicle
*
*****************************************************************************/

#ifndef __CREPAIRPICKUP_H
#define __CREPAIRPICKUP_H

#include "CPickup.h"

class CRepairPickup : public CPickup
{
public:
                            CRepairPickup               ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager );

    bool                    LoadFromXML                 ( CXMLNode* pNode )                                         { return true; };
    unsigned int            GetType                     ( void )                                                    { return PICKUP_TYPE_REPAIR; };
    void                    Use                         ( CPlayer* pPlayer );
};

#endif
