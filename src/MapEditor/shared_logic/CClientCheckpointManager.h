#ifndef __CClientCheckpointManager_H
#define __CClientCheckpointManager_H

class CClientCheckpointManager
{
public:
    CClientCheckpointManager ( CClientManager* pManager );
    ~CClientCheckpointManager ( void );

    CClientCheckpoint* Create ( unsigned long ulType, unsigned long ulID );
    void DeleteAll ( void )
    {
        while ( m_List.size () > 0 )
        {
            delete *m_List.begin ();
        }
    }

    void SetStreamed ( bool bStreamed ) { m_bStreamed = bStreamed; }

private:
    CClientManager* m_pManager;
    list < CClientCheckpoint* > m_List;
    CSlotArray < CCheckpoint >* m_pSlots;
    bool m_bStreamed;
};

#endif
