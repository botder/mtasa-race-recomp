#ifndef __CClientRadarMarker_H
#define __CClientRadarMarker_H

class CClientRadarMarker : public CClientEntity
{
public:
    CClientRadarMarker ( list < CClientRadarMarker* >* pList, CSlotArray < CMarker >* pSlots, unsigned long ulID );
    ~CClientRadarMarker ( void );

    void DoPulse ( void );

    int GetType ( void ) { return CCLIENTRADARMARKER; }
    void SetPosition ( const CVector& vecPosition );
    void GetPosition ( CVector& vecPosition );

    void SetColor ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue, unsigned char ucAlpha );

    bool Create ( void );
    void Destroy ( void )
    {
        if ( m_pMarker )
        {
            m_pSlots->Remove ( m_pMarker, false );
            m_pMarker->Remove ();
            m_pMarker = NULL;
        }
    }

    void SetVisible ( bool bVisible );

    CClientEntity* GetAttachedTo ( void ) { return m_pAttachedTo; }
    void AttachTo ( CClientEntity* pEntity ) { m_pAttachedTo = pEntity; }

private:
    list < CClientRadarMarker* >* m_pList;
    CSlotArray < CMarker >* m_pSlots;
    unsigned long m_ulID;
    CMarker* m_pMarker;
    CVector m_vecPosition;
    unsigned long m_ulColor;
    CClientEntity* m_pAttachedTo;
};

#endif
