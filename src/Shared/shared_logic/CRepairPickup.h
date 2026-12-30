#ifndef __CRepairPickup_H
#define __CRepairPickup_H

class CRepairPickup : public CPickup
{
public:
    CRepairPickup ( CClientManager* pManager, list < CPickup* >* pList, unsigned long ulID, const CVector& vecPosition );
    ~CRepairPickup ( void );

    unsigned long GetID ( void ) { return m_ulID; }
    int GetType ( void ) { return PICKUP_REPAIR; }

    bool IsHit ( const CVector& vecPosition ) { return IsPointNearPoint3D ( m_vecPosition, vecPosition, 4.0f ); }
    bool Use ( unsigned char ucPlayerID );

    void SetPosition ( const CVector& vecPosition );
    void GetPosition ( CVector& vecPosition ) { vecPosition = m_vecPosition; }

    void SetVisible ( bool bVisible );
    bool IsVisible ( void ) { return m_bVisible; }

private:
    unsigned long m_ulID;
    CClientManager* m_pManager;
    list < CPickup* >* m_pList;
    CVector m_vecPosition;
    bool m_bVisible;
    CClientModelObject* m_pObject;
    bool m_bUnknown24;
};

#endif
