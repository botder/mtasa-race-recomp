#include "StdInc.h"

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


CClientCheckpoint* CClientCheckpointManager::Create ( unsigned long ulType, unsigned long ulID )
{
    CClientCheckpoint* pCheckpoint = new CClientCheckpoint ( m_pManager, m_pSlots, &m_List, ulID, m_bStreamed );
    pCheckpoint->SetCheckpointType ( ulType );
    return pCheckpoint;
}
