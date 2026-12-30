#ifndef __CClientVehicleManager_H
#define __CClientVehicleManager_H

class CClientVehicleManager
{
public:
    CClientVehicleManager ( CClientManager* pManager, SClientLists* pLists );
    ~CClientVehicleManager ( void );

    CClientVehicle* Create ( unsigned short usModelID, unsigned long ulID );
    list < CClientVehicle* > ::iterator IterBegin ( void ) { return m_pList->begin (); }
    list < CClientVehicle* > ::iterator IterEnd ( void ) { return m_pList->end (); }

    static bool IsValidModel ( unsigned long ulModelID );
    static eClientVehicleType GetVehicleType ( unsigned long ulModelID );
    static unsigned char GetMaxPassengerCount ( unsigned long ulModelID );
    static unsigned char ConvertIndexToGameSeat ( unsigned long ulModelID, unsigned char ucIndex );
    static bool HasLandingGear ( unsigned long ulModelID );
    static bool HasAdjustableProperty ( unsigned long ulModelID );

    void DoPulse ( void );
    void DeleteAll ( void );

private:
    CClientManager* m_pManager;
    SClientLists* m_pLists;
    list < CClientVehicle* >* m_pList;
};

#endif
