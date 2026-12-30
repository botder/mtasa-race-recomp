/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/CRemoteDataSA.h
*  PURPOSE:     Controller states of the remote players
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CREMOTEDATASA
#define __CREMOTEDATASA

#define MAX_REMOTE_PLAYERS 140

class CRemoteDataStorageSA : public CRemoteDataStorage
{
public:
                                CRemoteDataStorageSA        ( void )
    {
        m_pPlayer = NULL;
        m_dwUnknown = 0;
        memset ( &m_pad, 0, sizeof ( CPadSAInterface ) );
    }

    void                        SetPlayer                   ( CPlayerPed* pPlayer ) { m_pPlayer = pPlayer; };
    CPlayerPed*                 GetPlayer                   ( void ) { return m_pPlayer; };
    CControllerState*           GetCurrentControllerState   ( CControllerState* pState );
    CControllerState*           GetLastControllerState      ( CControllerState* pState );
    void                        SetCurrentControllerState   ( CControllerState* pState );
    void                        SetLastControllerState      ( CControllerState* pState );
    void                        Remove                      ( void );

    // The player's pad
    CPadSAInterface             m_pad;

    // The player that owns this class
    CPlayerPed*                 m_pPlayer;
    DWORD                       m_dwUnknown;    // set to zero and never read
};

class CRemoteDataSA : public CRemoteData
{
public:
                                CRemoteDataSA               ( void ) { };

    CRemoteDataStorage*         Get                         ( CPlayerPed* pPlayer );
    CRemoteDataStorage*         GetByIndex                  ( int iIndex ) { return &m_Players [iIndex]; };

private:
    CRemoteDataStorageSA        m_Players [MAX_REMOTE_PLAYERS];
};

#endif
