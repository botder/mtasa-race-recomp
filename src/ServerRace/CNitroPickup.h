/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CNitroPickup.h
*  PURPOSE:     Pickup that gives nitro
*
*****************************************************************************/

#ifndef __CNITROPICKUP_H
#define __CNITROPICKUP_H

#include "CPickup.h"

class CNitroPickup : public CPickup
{
public:
                            CNitroPickup                ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager );

    bool                    LoadFromXML                 ( CXMLNode* pNode )                                         { return true; };
    unsigned int            GetType                     ( void )                                                    { return PICKUP_TYPE_NITRO; };
    void                    Use                         ( CPlayer* pPlayer );
};

#endif
