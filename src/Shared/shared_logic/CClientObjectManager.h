#ifndef __CClientObjectManager_H
#define __CClientObjectManager_H

class CClientObjectManager
{
public:
    CClientObjectManager ( CClientManager* pManager, SClientLists* pLists );
    ~CClientObjectManager ( void );

    CClientObject* Create ( unsigned long ulModelID, unsigned long ulID );
    static bool IsValidModel ( unsigned long ulModelID );

    void DeleteAll ( void );
    void LoadInRange ( const CVector& vecPosition, float fRange );

private:
    CClientManager* m_pManager;
    SClientLists* m_pLists;
    list < CClientObject* >* m_pList;
};

#endif
