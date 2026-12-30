#ifndef __CTestPickups_H
#define __CTestPickups_H

class CTestPickups
{
public:
    CTestPickups ( CClientManager* pManager, CEditorData* pData );
    ~CTestPickups ( void );

    void DoPulse ( void );
    void Reset ( void );
    void Start ( void );

private:
    void Use ( CEditorPickup* pPickup );

    CClientManager* m_pManager;
    CEditorData* m_pData;
    list < CEditorPickup* > m_List;
    CEditorPickup* m_pLastUsed;
};

#endif
