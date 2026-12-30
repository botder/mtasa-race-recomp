#include "StdInc.h"

CClientCheckpoint* CClientCheckpointManager::Create ( unsigned long ulType, unsigned long ulID )
{
    CClientCheckpoint* pCheckpoint = new CClientCheckpoint ( m_pManager, m_pSlots, &m_List, ulID, m_bStreamed );
    pCheckpoint->SetCheckpointType ( ulType );
    return pCheckpoint;
}


void CClientCheckpointManager::SetStreamed ( bool bStreamed )
{
    m_bStreamed = bStreamed;
}


CClientCheckpoint* CClientCheckpointManager::Get ( unsigned long ulID )
{
    list < CClientCheckpoint* > ::iterator iter = m_List.begin ();
    for ( ; iter != m_List.end (); iter++ )
    {
        CClientCheckpoint* pCheckpoint = *iter;
        if ( pCheckpoint && pCheckpoint->GetID () == ulID )
        {
            return pCheckpoint;
        }
    }

    return NULL;
}


void CClientCheckpointManager::DeleteAll ( void )
{
    while ( m_List.size () > 0 )
    {
        delete *m_List.begin ();
    }
}


CClientCheckpointManager::CClientCheckpointManager ( CClientManager* pManager )
{
    m_pManager = pManager;
    m_bStreamed = true;
    m_pSlots = new CSlotArray < CCheckpoint > ( 32, false );
}


CClientCheckpointManager::~CClientCheckpointManager ( void )
{
    DeleteAll ();
    delete m_pSlots;
}
