/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/CRemoteDataSA.cpp
*  PURPOSE:     Controller states of the remote players
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CControllerState* CRemoteDataStorageSA::GetCurrentControllerState ( CControllerState* pState )
{
    memcpy ( pState, &m_pad.NewState, sizeof ( CControllerState ) );
    return pState;
}


CControllerState* CRemoteDataStorageSA::GetLastControllerState ( CControllerState* pState )
{
    memcpy ( pState, &m_pad.OldState, sizeof ( CControllerState ) );
    return pState;
}


void CRemoteDataStorageSA::SetCurrentControllerState ( CControllerState* pState )
{
    memcpy ( &m_pad.NewState, pState, sizeof ( CControllerState ) );
}


void CRemoteDataStorageSA::SetLastControllerState ( CControllerState* pState )
{
    memcpy ( &m_pad.OldState, pState, sizeof ( CControllerState ) );
}


void CRemoteDataStorageSA::Remove ( void )
{
    m_pPlayer = NULL;
}


CRemoteDataStorage* CRemoteDataSA::Get ( CPlayerPed* pPlayer )
{
    // Find the entry of this player, or else take the first free one
    CRemoteDataStorage* pFree = NULL;
    for ( int i = 0; i < MAX_REMOTE_PLAYERS; i++ )
    {
        CRemoteDataStorage* pData = GetByIndex ( i );
        CPlayerPed* pOwner = pData->GetPlayer ();
        if ( pOwner == pPlayer )
        {
            return GetByIndex ( i );
        }
        if ( pOwner == NULL && pFree == NULL )
        {
            pFree = pData;
        }
    }

    if ( pFree )
    {
        pFree->SetPlayer ( pPlayer );
        return pFree;
    }

    return NULL;
}
