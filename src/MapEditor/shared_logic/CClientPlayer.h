#ifndef __CClientPlayer_H
#define __CClientPlayer_H

class CClientManager;
class CClientPlayerModel;

// Only the vtable layout is visible, no class derives from it here
class CClientPlayerAction
{
public:
    virtual bool IsActive ( void ) = 0;
    virtual void Unknown4 ( void ) = 0;
    virtual ~CClientPlayerAction ( void ) {};
    virtual void DoPulse ( void ) = 0;
    virtual bool CanBeDeleted ( void ) = 0;
};

class CClientPlayer
{
public:
    CClientPlayer ( CClientManager* pManager, unsigned long ulID, bool bLocalPlayer );
    virtual ~CClientPlayer ( void );

    virtual void Unknown4 ( void ) {};

    void DeleteActions ( void );
    void DoPulse ( void );

    unsigned long GetID ( void ) { return m_ulID; }
    bool IsLocalPlayer ( void ) { return m_bLocalPlayer; }
    CClientPlayerModel* GetModel ( void ) { return m_pModel; }

private:
    CClientManager* m_pManager;
    unsigned long m_ulID;
    bool m_bLocalPlayer;
    char* m_szNick;
    bool m_bUnknown14;
    CClientPlayerModel* m_pModel;
    bool m_bUnknown1C;
    bool m_bUnknown1D;
    CVector m_vecUnknown20;
    CVector m_vecUnknown2C;
    CVector m_vecUnknown38;
    CVector m_vecUnknown44;
    unsigned long m_ulUnknown50;
    bool m_bUnknown54;
    CVector m_vecUnknown58;
    CVector m_vecUnknown64;
    list < CClientPlayerAction* > m_Actions;
};

#endif
