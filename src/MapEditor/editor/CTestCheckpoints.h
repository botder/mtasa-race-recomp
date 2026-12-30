#ifndef __CTestCheckpoints_H
#define __CTestCheckpoints_H

// The checkpoints that are still ahead during a test race
class CTestCheckpoints
{
public:
    CTestCheckpoints ( CClientManager* pManager, CEditorData* pData );
    ~CTestCheckpoints ( void );

    void DoPulse ( void );
    void Reset ( void );
    void Start ( int iFirst );

private:
    void SetVehicle ( unsigned short usVehicleID );

    CClientManager* m_pManager;
    CEditorData* m_pData;
    CEditorCheckpoint* m_pCurrent;
    list < CEditorCheckpoint* > m_List;
};

#endif
