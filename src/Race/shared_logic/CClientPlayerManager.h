#ifndef __CClientPlayerManager_H
#define __CClientPlayerManager_H

class CClientPlayerManager
{
    friend class CClientPlayer;

public:
    CClientPlayerManager ( CClientManager* pManager, SClientLists* pLists );
    ~CClientPlayerManager ( void );

    CClientPlayer* Get ( unsigned long ulID );
    CClientPlayer* Get ( const char* szNick, bool bCaseSensitive );
    list < CClientPlayer* > ::const_iterator IterGet ( CClientPlayer* pPlayer );
    list < CClientPlayer* > ::const_reverse_iterator IterGetReverse ( CClientPlayer* pPlayer );
    list < CClientPlayer* > ::const_reverse_iterator IterReverseBegin ( void ) { return m_pList->rbegin (); }
    list < CClientPlayer* > ::const_reverse_iterator IterReverseEnd ( void ) { return m_pList->rend (); }
    unsigned int Count ( void ) { return m_pList->size (); }
    list < CClientPlayer* > ::const_iterator IterBegin ( void ) { return m_pList->begin (); }
    list < CClientPlayer* > ::const_iterator IterEnd ( void ) { return m_pList->end (); }
    CClientPlayer* GetLocalPlayer ( void ) { return m_pLocalPlayer; }
    void SetLocalPlayer ( CClientPlayer* pPlayer ) { m_pLocalPlayer = pPlayer; }

    void DoPulse ( void );
    void DeleteAll ( void );

private:
    void AddToList ( CClientPlayer* pPlayer ) { m_pList->push_back ( pPlayer ); }
    void RemoveFromList ( CClientPlayer* pPlayer ) { m_pList->remove ( pPlayer ); }

    CClientManager* m_pManager;
    SClientLists* m_pLists;
    list < CClientPlayer* >* m_pList;
    CClientPlayer* m_pLocalPlayer;
};

#endif
