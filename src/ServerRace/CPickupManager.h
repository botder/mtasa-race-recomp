/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPickupManager.h
*  PURPOSE:     Holds all pickups
*
*****************************************************************************/

#ifndef __CPICKUPMANAGER_H
#define __CPICKUPMANAGER_H

#include "CPickup.h"

#include <list>

class CPickupManager
{
public:
                                        CPickupManager              ( CPlayerManager* pPlayerManager, CVehicleManager* pVehicleManager );
                                        ~CPickupManager             ( void );

    CPickup*                            Create                      ( CXMLNode* pNode );
    bool                                Load                        ( CXMLNode* pNode );
    void                                Delete                      ( CPickup* pPickup );
    void                                DeleteAll                   ( void );

    void                                Clear                       ( void );

    CPickup*                            Get                         ( unsigned short usID );

    unsigned int                        Count                       ( void );

    list < CPickup* > ::iterator        IterBegin                   ( void );
    list < CPickup* > ::iterator        IterEnd                     ( void );

private:
    CPickup*                            Add                         ( CPickup* pPickup );
    bool                                ReadPosition                ( CXMLNode* pNode, CPickup* pPickup );
    bool                                ReadRespawn                 ( CXMLNode* pNode, CPickup* pPickup );

    CPlayerManager*                     m_pPlayerManager;
    CVehicleManager*                    m_pVehicleManager;
    list < CPickup* >                   m_List;
    unsigned short                      m_usNextID;
};

#endif
