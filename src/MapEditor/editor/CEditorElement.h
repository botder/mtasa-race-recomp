#ifndef __CEditorElement_H
#define __CEditorElement_H

class CClientEntity;
class CXMLNode;

enum
{
    ELEMENT_NONE = 0,
    ELEMENT_CHECKPOINT = 1,
    ELEMENT_OBJECT = 2,
    ELEMENT_PICKUP = 3,
    ELEMENT_SPAWNPOINT = 4
};

class CEditorElement
{
public:
    CEditorElement ( void );
    virtual ~CEditorElement ( void );

    virtual int GetType ( void ) { return m_iType; }
    virtual CClientEntity* GetEntity ( void ) = 0;

    virtual char* GetName ( char* szBuffer, unsigned int uiSize );
    virtual void SetName ( const char* szName );

    virtual void GetPosition ( CVector& vecPosition ) = 0;
    virtual void GetRotation ( CVector& vecRotation ) = 0;
    virtual void SetPosition ( const CVector& vecPosition ) = 0;
    virtual void SetRotation ( const CVector& vecRotation ) = 0;

    virtual void SetVisible ( bool bVisible ) = 0;

    virtual bool Load ( CXMLNode* pNode ) = 0;
    virtual void Save ( CXMLNode* pNode ) = 0;

protected:
    int m_iType;
    char* m_szName;
};

#endif
