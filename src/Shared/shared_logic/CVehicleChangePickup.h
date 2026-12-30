#ifndef __CVehicleChangePickup_H
#define __CVehicleChangePickup_H

class CVehicleChangePickup : public CPickup
{
public:
    CVehicleChangePickup ( CClientManager* pManager, list < CPickup* >* pList, unsigned long ulID, const CVector& vecPosition, unsigned long ulVehicleID );
    ~CVehicleChangePickup ( void );

    unsigned long GetID ( void ) { return m_ulID; }
    int GetType ( void ) { return PICKUP_VEHICLECHANGE; }

    void Draw ( void );

    bool IsHit ( const CVector& vecPosition ) { return IsPointNearPoint3D ( m_vecPosition, vecPosition, 4.0f ); }
    bool Use ( unsigned char ucPlayerID );

    void SetPosition ( const CVector& vecPosition );
    void GetPosition ( CVector& vecPosition ) { vecPosition = m_vecPosition; }

    void SetVisible ( bool bVisible );
    bool IsVisible ( void ) { return m_bVisible; }

    unsigned long GetVehicle ( void ) { return m_ulVehicleID; }
    void SetVehicle ( unsigned long ulVehicleID );
    void SetColor ( unsigned char ucColor1, unsigned char ucColor2, unsigned char ucColor3, unsigned char ucColor4 );

private:
    void UpdateName ( void )
    {
        CModelInfo* pModelInfo = g_pGame->GetModelInfo ( m_ulVehicleID );
        if ( pModelInfo )
        {
            char* szName = pModelInfo->GetNameIfVehicle ();
            if ( szName )
            {
                sprintf ( m_szName, "%s", szName );
                return;
            }
        }

        m_szName [ 0 ] = 0;
    }

    CClientManager* m_pManager;
    list < CPickup* >* m_pList;
    unsigned long m_ulID;
    unsigned long m_ulVehicleID;
    bool m_bHasColor;
    unsigned char m_ucColor1;
    unsigned char m_ucColor2;
    unsigned char m_ucColor3;
    unsigned char m_ucColor4;
    CClientModelObject* m_pObject;
    CVector m_vecPosition;
    bool m_bVisible;
    char m_szName [ 64 ];
};

#endif
