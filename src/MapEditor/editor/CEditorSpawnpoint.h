#ifndef __CEditorSpawnpoint_H
#define __CEditorSpawnpoint_H

class CEditorSpawnpoint : public CEditorElement
{
public:
    CEditorSpawnpoint ( CClientManager* pManager, list < CEditorElement* >* pList, unsigned long ulVehicleID );
    ~CEditorSpawnpoint ( void );

    CClientEntity* GetEntity ( void ) { return m_pVehicle; }

    void GetPosition ( CVector& vecPosition ) { m_pVehicle->GetPosition ( vecPosition ); }
    void GetRotation ( CVector& vecRotation );
    void SetPosition ( const CVector& vecPosition );
    void SetRotation ( const CVector& vecRotation );

    int GetRotationDegrees ( void );
    void SetRotationDegrees ( int iRotation );

    unsigned long GetVehicle ( void );
    void SetVehicle ( unsigned long ulVehicleID );

    void SetVisible ( bool bVisible ) {};

    bool Load ( CXMLNode* pNode );
    void Save ( CXMLNode* pNode );

    static void ResetNames ( void );

private:
    bool LoadPosition ( CXMLNode* pNode );
    bool LoadRotation ( CXMLNode* pNode );
    bool LoadVehicle ( CXMLNode* pNode );

    CClientManager* m_pManager;
    list < CEditorElement* >* m_pList;
    CClientVehicle* m_pVehicle;

    static unsigned int m_uiCount;
};

#endif
