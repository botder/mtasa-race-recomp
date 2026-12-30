#ifndef __CEditorObject_H
#define __CEditorObject_H

class CEditorObject : public CEditorElement
{
public:
    CEditorObject ( CClientManager* pManager, list < CEditorElement* >* pList, unsigned short usModelID );
    ~CEditorObject ( void );

    CClientEntity* GetEntity ( void ) { return m_pObject; }

    void GetPosition ( CVector& vecPosition ) { m_pObject->GetPosition ( vecPosition ); }
    void GetRotation ( CVector& vecRotation ) { m_pObject->GetRotationRadians ( vecRotation ); }
    void SetPosition ( const CVector& vecPosition );
    void SetRotation ( const CVector& vecRotation );

    void SetVisible ( bool bVisible ) { m_pObject->SetVisible ( bVisible ); }

    void SetModel ( unsigned long ulModelID );

    void ReCreate ( void );

    bool Load ( CXMLNode* pNode );
    void Save ( CXMLNode* pNode );

    static void ResetNames ( void );

private:
    bool LoadPosition ( CXMLNode* pNode );
    bool LoadRotation ( CXMLNode* pNode );
    bool LoadModel ( CXMLNode* pNode );

    CClientManager* m_pManager;
    list < CEditorElement* >* m_pList;
    CClientObject* m_pObject;

    static unsigned int m_uiCount;
};

#endif
