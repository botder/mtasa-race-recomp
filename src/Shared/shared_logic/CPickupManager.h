#ifndef __CPickupManager_H
#define __CPickupManager_H

class CPickupManager
{
public:
    CPickupManager ( CClientManager* pManager );
    ~CPickupManager ( void );

    CPickup* AddNitro ( unsigned long ulID, const CVector& vecPosition );
    CPickup* AddRepair ( unsigned long ulID, const CVector& vecPosition );
    CPickup* AddVehicleChange ( unsigned long ulID, const CVector& vecPosition );

    CPickup* Get ( unsigned long ulID );
    CPickup* IterFirst ( list < CPickup* > ::const_iterator& iter );
    CPickup* IterNext ( list < CPickup* > ::const_iterator& iter );
    void Delete ( unsigned long ulID );
    void Draw ( void );

    void DeleteAll ( void );

private:
    CClientManager* m_pManager;
    list < CPickup* > m_List;
};

#endif
