#ifndef __CClientObjectManager_H
#define __CClientObjectManager_H

class CClientObjectManager
{
public:
    CClientObjectManager ( CClientManager* pManager, SClientLists* pLists );
    ~CClientObjectManager ( void );

    CClientObject* Create ( unsigned short usModelID, unsigned long ulID );
    static bool IsValidModel ( unsigned long ulModelID );

    void DeleteAll ( void );

private:
    CClientManager* m_pManager;
    SClientLists* m_pLists;
    list < CClientObject* >* m_pList;
};

#endif
