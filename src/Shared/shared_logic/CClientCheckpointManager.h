#ifndef __CClientCheckpointManager_H
#define __CClientCheckpointManager_H

class CClientCheckpointManager
{
public:
    CClientCheckpointManager ( CClientManager* pManager );
    ~CClientCheckpointManager ( void );

    CClientCheckpoint* Create ( unsigned long ulType, unsigned long ulID );
    CClientCheckpoint* Get ( unsigned long ulID );
    void DeleteAll ( void );

    list < CClientCheckpoint* > ::const_iterator IterBegin ( void ) { return m_List.begin (); }
    list < CClientCheckpoint* > ::const_iterator IterEnd ( void ) { return m_List.end (); }

    void SetStreamed ( bool bStreamed );

private:
    CClientManager* m_pManager;
    list < CClientCheckpoint* > m_List;
    CSlotArray < CCheckpoint >* m_pSlots;
    bool m_bStreamed;
};

#endif
