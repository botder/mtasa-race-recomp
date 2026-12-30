#ifndef __CClientPlayerModel_H
#define __CClientPlayerModel_H

class CClientManager;
class CClientVehicle;

class CClientPlayerModel : public CClientEntity
{
    friend class CClientVehicle;

public:
    CClientPlayerModel ( CClientManager* pManager, unsigned long ulModelID, bool bLocalPlayer );
    ~CClientPlayerModel ( void );

    int GetType ( void ) { return CCLIENTPLAYERMODEL; }
    void GetPosition ( CVector& vecPosition );
    void SetPosition ( const CVector& vecPosition );

    CPlayerPed* GetGamePlayer ( void ) { return m_pPlayerPed; }
    unsigned long GetMemoryValue ( unsigned long ulOffset ) { return *m_pPlayerPed->GetMemoryValue ( ulOffset ); }

    CClientVehicle* GetRealOccupiedVehicle ( void );
    CClientVehicle* GetOccupiedVehicle ( void ) { return m_pOccupiedVehicle; }
    void RemoveFromVehicle ( void );
    void WarpIntoVehicle ( CClientVehicle* pVehicle, unsigned int uiSeat );

    void SetHealth ( float fHealth, bool bRespawn = false );
    void GetControllerState ( CControllerState& ControllerState );
    void GetLastControllerState ( CControllerState& ControllerState );
    void SetControllerState ( const CControllerState& ControllerState );
    void SetFrozen ( bool bFrozen );
    long GetLastSeenTime ( void ) { return m_ulUnknown38; }
    void SetLastSeenTime ( long lTime ) { m_ulUnknown38 = lTime; }
    void SetHealthLocked ( bool bLocked ) { m_bHealthLocked = bLocked; }

    void StreamedInPulse ( void );

private:
    void Create ( void );
    void CreateLocal ( void );
    void Destroy ( void );

    void InternalWarpIntoVehicle ( CVehicle* pGameVehicle );
    void InternalRemoveFromVehicle ( CVehicle* pGameVehicle );

    CClientManager* m_pManager;
    unsigned long m_ulModelID;
    unsigned long m_ulUnknownC;
    CPlayerPed* m_pPlayerPed;
    CTaskManager* m_pTaskManager;
    bool m_bLocalPlayer;
    unsigned long m_ulUnknown1C;
    bool m_bFrozen;
    CVector m_vecFrozenPosition;
    float m_fHealth;
    bool m_bHealthLocked;
    unsigned long m_ulUnknown38;
    CVector m_vecUnknown3C;
    CClientVehicle* m_pOccupiedVehicle;
    unsigned int m_uiOccupiedVehicleSeat;
};

#endif
