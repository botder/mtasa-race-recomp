#ifndef __CClientCivilian_H
#define __CClientCivilian_H

class CClientManager;
struct SClientLists;

class CClientCivilian : public CClientStreamElement
{
public:
    float GetDistanceFromCentreOfMassToBaseOfModel ( void );
    void GetMoveSpeed ( CVector& vecMoveSpeed );
    void GetTurnSpeed ( CVector& vecTurnSpeed );

private:
    CPed* m_pCivilian;
};

class CClientCivilianManager
{
public:
    CClientCivilianManager ( CClientManager* pManager, SClientLists* pLists );
    ~CClientCivilianManager ( void );

    void DeleteAll ( void );

private:
    CClientManager* m_pManager;
    SClientLists* m_pLists;
    list < CClientCivilian* >* m_pList;
};

#endif
