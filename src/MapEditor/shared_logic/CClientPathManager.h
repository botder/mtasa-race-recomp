#ifndef __CClientPathManager_H
#define __CClientPathManager_H

class CClientManager;

class CClientPathManager
{
public:
    CClientPathManager ( CClientManager* pManager );
    ~CClientPathManager ( void );

    void DeleteAll ( void );

private:
    CClientManager* m_pManager;
    list < CClientEntity* > m_List;
    bool m_bRemovingAll;
    bool m_bUnknown11;
};

#endif
