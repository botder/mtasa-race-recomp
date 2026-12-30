#ifndef __CEditorCheckpoint_H
#define __CEditorCheckpoint_H

class CEditorData;

class CEditorCheckpoint : public CEditorElement
{
public:
    CEditorCheckpoint ( CClientManager* pManager, CEditorData* pData );
    ~CEditorCheckpoint ( void );

    CClientEntity* GetEntity ( void ) { return m_pCheckpoint; }

    void GetPosition ( CVector& vecPosition ) { m_pCheckpoint->GetPosition ( vecPosition ); }
    void GetRotation ( CVector& vecRotation ) { vecRotation = CVector (); }
    void SetPosition ( const CVector& vecPosition );
    void SetRotation ( const CVector& vecRotation ) {};

    bool IsVisible ( void );
    void SetVisible ( bool bVisible );
    void SetMarkerVisible ( bool bVisible );

    CClientCheckpoint* GetCheckpoint ( void );
    unsigned long GetCheckpointType ( void );
    void SetCheckpointType ( unsigned long ulType );

    unsigned short GetVehicle ( void );
    void SetVehicle ( unsigned short usVehicleID );

    float GetSize ( void );
    void SetSize ( float fSize );

    void GetColor ( unsigned char& ucRed, unsigned char& ucGreen, unsigned char& ucBlue );
    void SetColor ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue );

    void SetIcon ( bool bIcon );

    CEditorCheckpoint* GetNext ( void );
    void SetNext ( CEditorCheckpoint* pNext );
    void SetNextPosition ( const CVector& vecPosition );

    bool Load ( CXMLNode* pNode );
    void Save ( CXMLNode* pNode );

    static void ResetNames ( void );

private:
    bool LoadPosition ( CXMLNode* pNode );
    bool LoadType ( CXMLNode* pNode );
    bool LoadSize ( CXMLNode* pNode );
    bool LoadVehicle ( CXMLNode* pNode );
    bool LoadColor ( CXMLNode* pNode );

    CClientManager* m_pManager;
    CEditorData* m_pData;
    CClientCheckpoint* m_pCheckpoint;
    CEditorCheckpoint* m_pPrevious;
    CEditorCheckpoint* m_pNext;
    CClientRadarMarker* m_pMarker;
    bool m_bMarkerVisible;
    unsigned short m_usVehicleID;

    static unsigned int m_uiCount;
};

#endif
