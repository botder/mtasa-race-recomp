#include "StdInc.h"

CClientRadarMarkerManager::CClientRadarMarkerManager ( SClientLists* pLists )
{
    m_pSlots = new CSlotArray < CMarker > ( 175, false );
}


CClientRadarMarkerManager::~CClientRadarMarkerManager ( void )
{
    DeleteAll ();
    delete m_pSlots;
}


CClientRadarMarker* CClientRadarMarkerManager::Create ( unsigned long ulID )
{
    return new CClientRadarMarker ( &m_List, m_pSlots, ulID );
}


void CClientRadarMarkerManager::DoPulse ( void )
{
    list < CClientRadarMarker* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        (*iter)->DoPulse ();
    }
}


void CClientRadarMarkerManager::DeleteByEntity ( CClientEntity* pEntity )
{
    list < CClientRadarMarker* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        CClientRadarMarker* pMarker = *iter;
        if ( pMarker && pMarker->GetAttachedTo () == pEntity )
        {
            delete pMarker;
            return;
        }
    }
}
