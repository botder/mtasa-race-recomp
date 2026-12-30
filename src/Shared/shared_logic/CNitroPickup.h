#ifndef __CNitroPickup_H
#define __CNitroPickup_H

class CNitroPickup : public CPickup
{
public:
    CNitroPickup ( CClientManager* pManager, list < CPickup* >* pList, unsigned long ulID, const CVector& vecPosition, unsigned long ulNitroType );
    ~CNitroPickup ( void );

    unsigned long GetID ( void ) { return m_ulID; }
    int GetType ( void ) { return PICKUP_NITRO; }

    bool IsHit ( const CVector& vecPosition ) { return IsPointNearPoint3D ( m_vecPosition, vecPosition, 4.0f ); }
    bool Use ( unsigned char ucPlayerID );

    void SetPosition ( const CVector& vecPosition );
    void GetPosition ( CVector& vecPosition ) { vecPosition = m_vecPosition; }

    void SetVisible ( bool bVisible );
    bool IsVisible ( void ) { return m_bVisible; }

private:
    CClientManager* m_pManager;
    list < CPickup* >* m_pList;
    unsigned long m_ulID;
    CVector m_vecPosition;
    unsigned long m_ulNitroType;
    bool m_bVisible;
    CClientModelObject* m_pObject;
};

#endif
