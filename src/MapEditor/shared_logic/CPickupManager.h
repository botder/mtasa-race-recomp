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

    void Draw ( void );

    void DeleteAll ( void )
    {
        while ( m_List.size () > 0 )
        {
            delete *m_List.begin ();
        }
    }

private:
    CClientManager* m_pManager;
    list < CPickup* > m_List;
};

#endif
