#ifndef __CClientVehicle_H
#define __CClientVehicle_H

class CClientManager;
class CClientPlayerModel;
struct SClientLists;

enum eClientVehicleType
{
    CLIENTVEHICLE_NONE = 0,
    CLIENTVEHICLE_CAR,
    CLIENTVEHICLE_BOAT,
    CLIENTVEHICLE_TRAIN,
    CLIENTVEHICLE_HELI,
    CLIENTVEHICLE_PLANE,
    CLIENTVEHICLE_BIKE,
    CLIENTVEHICLE_MONSTERTRUCK,
    CLIENTVEHICLE_QUADBIKE,
    CLIENTVEHICLE_BMX,
    CLIENTVEHICLE_TRAILER
};

class CClientVehicle : public CClientStreamElement
{
    friend class CClientPlayerModel;

public:
    CClientVehicle ( CClientManager* pManager, unsigned short usModelID, unsigned long ulID );
    ~CClientVehicle ( void );

    int GetType ( void ) { return CCLIENTVEHICLE; }
    void GetPosition ( CVector& vecPosition );
    void SetPosition ( const CVector& vecPosition );

    void GetRotationDegrees ( CVector& vecRotation );
    void SetRotationDegrees ( const CVector& vecRotation );
    void GetRotationRadians ( CVector& vecRotation );
    void SetRotationRadians ( const CVector& vecRotation );

    unsigned long GetID ( void ) { return m_ulID; }
    CBoundingBox* GetBoundingBox ( void ) { return m_pBoundingBox; }
    CVehicle* GetGameVehicle ( void ) { return m_pVehicle; }

    unsigned short GetModel ( void ) { return m_usModelID; }
    void SetModel ( unsigned short usModelID, bool bBlocking );
    eClientVehicleType GetVehicleType ( void ) { return m_eVehicleType; }

    float GetDistanceFromCentreOfMassToBaseOfModel ( void );
    void SetRoll ( const CVector& vecRoll );
    void SetDirection ( const CVector& vecDirection );
    void SetWas ( const CVector& vecWas );
    void GetMatrix ( CMatrix& Matrix );
    void SetMatrix ( const CMatrix& Matrix );
    void GetMoveSpeed ( CVector& vecMoveSpeed );
    void SetMoveSpeed ( const CVector& vecMoveSpeed );
    void GetTurnSpeed ( CVector& vecTurnSpeed );
    void SetHealth ( float fHealth, bool bUnknown );
    void GetTurretRotation ( float& fHorizontal, float& fVertical );
    void SetTurretRotation ( float fHorizontal, float fVertical );
    bool IsSirenOrAlarmActive ( void );
    void SetSirenOrAlarmActive ( bool bActive );
    void SetTurnSpeed ( const CVector& vecTurnSpeed );
    float GetHealth ( void );
    void Fix ( void );
    void SetColor ( unsigned char ucColor1, unsigned char ucColor2, unsigned char ucColor3, unsigned char ucColor4 );
    bool IsInWater ( void );
    bool IsEngineBroken ( void );
    void SetHelicopterRotorSpeed ( float fSpeed );
    void SetCollisionEnabled ( bool bCollisionEnabled );
    void SetCanShootPetrolTank ( bool bCanShoot );
    void SetCanBeTargettedByHeatSeekingMissiles ( bool bEnabled );
    void PlaceProperlyOnGround ( void );
    unsigned long GetMemoryValue ( unsigned long ulOffset );
    void SetIgnored ( bool bIgnored );

    bool IsUpgradeCompatible ( int iUpgrade );
    void AddUpgrade ( int iUpgrade );

    unsigned short GetAdjustablePropertyValue ( void );

    void SetAdjustablePropertyValue ( unsigned short usValue );

    bool IsLandingGearDown ( void );

    void SetLandingGearDown ( bool bLandingGearDown );

    bool HasLandingGear ( void ) { return m_bHasLandingGear; }
    bool HasAdjustableProperty ( void ) { return m_bHasAdjustableProperty; }
    bool HasTurret ( void ) { return m_eVehicleType == CLIENTVEHICLE_CAR || m_eVehicleType == CLIENTVEHICLE_PLANE || m_eVehicleType == CLIENTVEHICLE_QUADBIKE; }

    void SetFrozen ( bool bFrozen );
    void SetStreamable ( bool bStreamable );

    void StreamedInPulse ( void );
    void StreamIn ( void );
    void StreamOut ( void );

private:
    static bool HasLandingGear ( unsigned short usModelID )
    {
        return ( usModelID == 592 || usModelID == 577 || usModelID == 553 || usModelID == 476 ||
                 usModelID == 519 || usModelID == 520 || usModelID == 513 );
    }

    void Create ( void );
    void Destroy ( void );

    void ReCreate ( void )
    {
        if ( m_pVehicle )
        {
            Destroy ();
            Create ();
        }
    }

    bool LoadModel ( bool bBlocking );
    void AddModelRef ( void )
    {
        if ( !m_bModelReferenced )
        {
            m_pModelInfo->AddRef ();
            m_pBoundingBox = m_pModelInfo->GetBoundingBox ();
            m_bModelReferenced = true;
        }
    }

    void RemoveModelRef ( void )
    {
        if ( m_bModelReferenced )
        {
            m_pModelInfo->RemoveRef ();
            m_pBoundingBox = NULL;
            m_bModelReferenced = false;
        }
    }

    CClientManager* m_pManager;
    SClientLists* m_pLists;
    unsigned short m_usModelID;
    unsigned long m_ulID;
    bool m_bHasLandingGear;
    CModelInfo* m_pModelInfo;
    CBoundingBox* m_pBoundingBox;
    eClientVehicleType m_eVehicleType;
    unsigned char m_ucMaxPassengers;
    CVehicle* m_pVehicle;
    CClientPlayerModel* m_pDriver;
    CClientPlayerModel* m_pPassengers [ 8 ];
    CMatrix m_Matrix;
    CVector m_vecMoveSpeed;
    CVector m_vecTurnSpeed;
    float m_fHealth;
    float m_fTurretHorizontal;
    float m_fTurretVertical;
    float m_fSteerAngle;
    bool m_bVisible;
    bool m_bCollisionEnabled;
    bool m_bUnknownBE;
    bool m_bScriptLocked;
    bool m_bSirenOrAlarmActive;
    bool m_bLandingGearDown;
    bool m_bHasAdjustableProperty;
    unsigned short m_usAdjustablePropertyValue;
    bool m_bCanShootPetrolTank;
    bool m_bCanBeTargettedByHeatSeekingMissiles;
    bool m_bColorSaved;
    unsigned char m_ucColor1;
    unsigned char m_ucColor2;
    unsigned char m_ucColor3;
    unsigned char m_ucColor4;
    bool m_bFrozen;
    CMatrix m_matFrozen;
    bool m_bModelReferenced;
    bool m_bLoadPending;
    unsigned long m_ulLastRequestTime;
};

#endif
