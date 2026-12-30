#ifndef __CTestObjects_H
#define __CTestObjects_H

class CTestObjects
{
public:
    CTestObjects ( CClientManager* pManager, CEditorData* pData );
    ~CTestObjects ( void );

    void DoPulse ( void );
    void Reset ( void );
    void Start ( void );

private:
    CClientManager* m_pManager;
    CEditorData* m_pData;
    list < CEditorObject* > m_List;
};

#endif
