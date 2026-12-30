#ifndef __CPickup_H
#define __CPickup_H

class CClientManager;

enum
{
    PICKUP_REPAIR = 0,
    PICKUP_NITRO = 1,
    PICKUP_VEHICLECHANGE = 3
};

class CPickup
{
public:
    virtual ~CPickup ( void ) {};

    virtual unsigned long GetID ( void ) = 0;
    virtual int GetType ( void ) = 0;

    virtual void Draw ( void ) {};

    virtual bool IsHit ( const CVector& vecPosition ) = 0;
    virtual bool Use ( unsigned char ucPlayerID ) = 0;

    virtual void SetPosition ( const CVector& vecPosition ) = 0;
    virtual void GetPosition ( CVector& vecPosition ) = 0;

    virtual void SetVisible ( bool bVisible ) = 0;
    virtual bool IsVisible ( void ) = 0;
};

#endif
