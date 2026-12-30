#ifndef __CClientObject_H
#define __CClientObject_H

class CClientManager;
struct SClientLists;

class CClientObject : public CClientStreamElement
{
public:
    CClientObject ( CClientManager* pManager, SClientLists* pLists, unsigned short usModelID, unsigned long ulID );
    ~CClientObject ( void );

    int GetType ( void ) { return CCLIENTOBJECT; }
    void GetPosition ( CVector& vecPosition ) { vecPosition = m_vecPosition; }
    void SetPosition ( const CVector& vecPosition );
    void ModelRequestCallback ( unsigned short usModelID );

    unsigned long GetID ( void ) { return m_ulID; }
    CObject* GetGameObject ( void ) { return m_pObject; }
    unsigned short GetModel ( void ) { return m_usModelID; }
    void SetModel ( unsigned short usModelID );

    void GetRotationRadians ( CVector& vecRotation ) { vecRotation = m_vecRotation; }
    void SetRotationDegrees ( int iX, int iY, int iZ );
    void SetRotationRadians ( const CVector& vecRotation );
    void SetOrientation ( const CVector& vecPosition, const CVector& vecRotation );

    float GetDistanceFromCentreOfMassToBaseOfModel ( void );
    CBoundingBox* GetBoundingBox ( void ) { return m_pBoundingBox; }

    void SetVisible ( bool bVisible );
    void SetScale ( float fScale );
    void SetCollisionEnabled ( bool bCollisionEnabled );

    void StreamIn ( void );
    void StreamOut ( void );

    bool Create ( bool bBlocking );
    void ReCreate ( void );

private:
    void RequestLoad ( void );

    void Destroy ( void )
    {
        if ( m_pObject )
        {
            InvalidateInManager ();
            g_pGame->GetPools ()->RemoveObject ( m_pObject );
            m_pObject = NULL;
            NotifyDestroy ();
        }
    }

    inline void InvalidateInManager ( void );

    CClientManager* m_pManager;
    SClientLists* m_pLists;
    unsigned short m_usModelID;
    unsigned long m_ulID;
    unsigned short m_usOriginalModelID;
    CVector m_vecPosition;
    CVector m_vecRotation;
    bool m_bVisible;
    bool m_bUnknown45;
    bool m_bCollisionEnabled;
    int m_iUnknown48;
    float m_fScale;
    CModelInfo* m_pModelInfo;
    CBoundingBox* m_pBoundingBox;
    CObject* m_pObject;
};

#endif
