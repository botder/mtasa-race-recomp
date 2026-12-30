#ifndef __CClientRadarMarkerManager_H
#define __CClientRadarMarkerManager_H

struct SClientLists;

class CClientRadarMarkerManager
{
public:
    CClientRadarMarkerManager ( SClientLists* pLists );
    ~CClientRadarMarkerManager ( void );

    CClientRadarMarker* Create ( unsigned long ulID );

    CClientRadarMarker* Get ( CClientEntity* pEntity );
    void DoPulse ( void );
    void DeleteAll ( void )
    {
        while ( m_List.size () > 0 )
        {
            delete *m_List.begin ();
        }
    }

    void DeleteByEntity ( CClientEntity* pEntity );

private:
    list < CClientRadarMarker* > m_List;
    CSlotArray < CMarker >* m_pSlots;
};

#endif
