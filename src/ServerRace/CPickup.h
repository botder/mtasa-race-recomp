/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CPickup.h
*  PURPOSE:     Base class of pickups
*
*****************************************************************************/

#ifndef __CPICKUP_H
#define __CPICKUP_H

#include "CVector.h"
#include "sdk/xml/CXMLNode.h"

class CPlayer;

enum ePickupType
{
    PICKUP_TYPE_NITRO = 1,
    PICKUP_TYPE_REPAIR = 0,
    PICKUP_TYPE_VEHICLE = 3,
};

class CPickup
{
public:
                            CPickup                     ( void );
    virtual                 ~CPickup                    ( void );

    virtual bool            LoadFromXML                 ( CXMLNode* pNode ) = 0;
    virtual unsigned int    GetType                     ( void ) = 0;
    virtual void            Use                         ( CPlayer* pPlayer ) = 0;

    unsigned short          GetID                       ( void );
    void                    SetID                       ( unsigned short usID );

    const CVector&          GetPosition                 ( void );
    void                    SetPosition                 ( const CVector& vecPosition );

    unsigned long           GetRespawnTime              ( void );
    void                    SetRespawnTime              ( unsigned long ulRespawnTime );

    unsigned long           GetNextSpawnTime            ( void );
    void                    SetNextSpawnTime            ( unsigned long ulTime );

protected:
    class CPlayerManager*   m_pPlayerManager;
    class CVehicleManager*  m_pVehicleManager;
    unsigned int            m_uiHitType;
    unsigned short          m_usID;
    CVector                 m_vecPosition;
    bool                    m_bUnknown20;
    unsigned long           m_ulRespawnTime;
    unsigned long           m_ulNextSpawnTime;
};

#endif
