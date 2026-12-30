#ifndef __CClientCheckpoint_H
#define __CClientCheckpoint_H

class CClientManager;

inline bool IsPointNearPoint2D ( const CVector& vecPosition1, const CVector& vecPosition2, float fDistance )
{
    float fDistanceX = vecPosition2.fX - vecPosition1.fX;
    float fDistanceY = vecPosition2.fY - vecPosition1.fY;
    return ( fDistanceX * fDistanceX + fDistanceY * fDistanceY <= fDistance * fDistance );
}

bool IsPointNearPoint3D ( const CVector& vecPosition1, const CVector& vecPosition2, float fDistance );

class CClientCheckpoint : public CClientStreamElement
{
public:
    enum
    {
        TYPE_NORMAL = 0,
        TYPE_CORONA,
        TYPE_ICON,
        TYPE_3,
        TYPE_NONE = 99
    };

    CClientCheckpoint ( CClientManager* pManager, CSlotArray < CCheckpoint >* pSlots, list < CClientCheckpoint* >* pList, unsigned long ulID, bool bStreamed );
    ~CClientCheckpoint ( void );

    int GetType ( void ) { return CCLIENTCHECKPOINT; }
    void GetPosition ( CVector& vecPosition ) { vecPosition = m_vecPosition; }
    void SetPosition ( const CVector& vecPosition );

    unsigned long GetCheckpointType ( void );
    void SetCheckpointType ( unsigned long ulType );
    void SetIcon ( bool bIcon );

    bool IsHit ( const CVector& vecPosition );
    bool IsHit ( CClientEntity* pEntity );

    void SetNextPosition ( const CVector& vecPosition );
    bool IsVisible ( void ) { return m_bVisible; }
    void SetVisible ( bool bVisible );

    void GetColor ( unsigned char& ucRed, unsigned char& ucGreen, unsigned char& ucBlue, unsigned char& ucAlpha );
    void SetColor ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned char ucAlpha );
    float GetSize ( void ) { return m_fSize; }
    void SetSize ( float fSize );

    void StreamIn ( void );
    void StreamOut ( void );

private:
    void Create ( unsigned long ulIdentifier = 0 );
    void ReCreate ( void );

    void Destroy ( void );

    CClientManager* m_pManager;
    CSlotArray < CCheckpoint >* m_pSlots;
    list < CClientCheckpoint* >* m_pList;
    unsigned long m_ulID;
    CVector m_vecPosition;
    CVector m_vecDirection;
    CVector m_vecNextPosition;
    bool m_bVisible;
    unsigned long m_ulType;
    float m_fSize;
    unsigned long m_ulColor;
    CCheckpoint* m_pCheckpoint;
    unsigned long m_ulIdentifier;
    bool m_bIcon;

    static unsigned long m_ulLastIdentifier;
};

#endif
