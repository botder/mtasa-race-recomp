#ifndef __CEditorPickup_H
#define __CEditorPickup_H

class CEditorPickup : public CEditorElement
{
public:
    CEditorPickup ( CClientManager* pManager, CPickupManager* pPickupManager, list < CEditorElement* >* pList, CPickup* pPickup );
    ~CEditorPickup ( void );

    CClientEntity* GetEntity ( void ) { return NULL; }
    CPickup* GetPickup ( void );

    void GetPosition ( CVector& vecPosition ) { m_pPickup->GetPosition ( vecPosition ); }
    void GetRotation ( CVector& vecRotation ) { vecRotation = CVector (); }
    void SetPosition ( const CVector& vecPosition );
    void SetRotation ( const CVector& vecRotation ) {};

    bool IsVisible ( void );
    void SetVisible ( bool bVisible ) { m_pPickup->SetVisible ( bVisible ); }

    bool IsHit ( const CVector& vecPosition );
    void Use ( void );

    unsigned long GetRespawnTime ( void );
    void SetRespawnTime ( unsigned long ulRespawnTime );

    long GetHiddenUntil ( void );
    void SetHiddenUntil ( long lHiddenUntil );

    bool Load ( CXMLNode* pNode );
    void Save ( CXMLNode* pNode );

    static void ResetNames ( void );

private:
    bool LoadType ( CXMLNode* pNode );
    bool LoadPosition ( CXMLNode* pNode );
    bool LoadRespawnTime ( CXMLNode* pNode );
    bool LoadData ( CXMLNode* pNode );
    void SaveData ( CXMLNode* pNode );

    CClientManager* m_pManager;
    CPickupManager* m_pPickupManager;
    list < CEditorElement* >* m_pList;
    CPickup* m_pPickup;
    unsigned long m_ulRespawnTime;
    long m_lHiddenUntil;

    static unsigned int m_uiVehicleChangeCount;
    static unsigned int m_uiNitroCount;
    static unsigned int m_uiRepairCount;
};

#endif
