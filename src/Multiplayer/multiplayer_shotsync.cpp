/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/multiplayer_shotsync.cpp
*  PURPOSE:     Multiplayer module shotsync methods
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

// The shot data of one remote player
class CRemoteShotSyncData : public CShotSyncData
{
public:
    CPed*   m_pPed;
};

DWORD vecTargetPosition;
CPedSAInterface* pShootingPed;

char szDebug[255] = {'\0'};

// used to store pointers to these functions
DWORD STORE_CWeapon__Fire = 0;

CShotSyncData LocalShotSyncData;
vector < CRemoteShotSyncData* > ShotSyncData;

CShotSyncData* GetLocalPedShotSyncData ( )
{
    return &LocalShotSyncData;
}

VOID WriteTargetDataForPed ( CPedSAInterface* pPedInterface, DWORD vecTargetPosition )
{
    CPed* pLocalPed = pGameInterface->GetPools ()->GetPedFromRef ( 1 );
    CPed* pPed = pGameInterface->GetPools ()->GetPed ( (DWORD*) pPedInterface );
    if ( pPed != pLocalPed )
    {
        vector < CRemoteShotSyncData* > ::iterator iter;
        for ( iter = ShotSyncData.begin (); iter != ShotSyncData.end (); iter++ )
        {
            if ( *iter && (*iter)->m_pPed == pPed )
            {
                *(CVector **)vecTargetPosition = &(*iter)->m_vecShotTarget;
                return;
            }
        }
    }
}

VOID InitShotsyncHooks()
{
    HookInstall ( HOOKPOS_CWeapon__Fire, (DWORD)HOOK_CWeapon__Fire, &STORE_CWeapon__Fire, 6 );
}

VOID _declspec(naked) HOOK_CWeapon__Fire()
{
    _asm
    {
        push    ebx
        mov     ebx, esp
        add     ebx, 0x18
        mov     vecTargetPosition, ebx
        mov     ebx, [esp+8]
        mov     pShootingPed, ebx
        pop     ebx
        push    ecx
    }

    WriteTargetDataForPed ( pShootingPed, vecTargetPosition );

    _asm
    {
        pop     ecx
        sub     esp, 0x3c
        push    ebx
        push    esi
        push    edi
        mov     esi, HOOKPOS_CWeapon__Fire
        add     esi, 6
        jmp     esi
    }
}

VOID SetShotSyncDataForPed ( CPed* pPed, CShotSyncData* pData )
{
    vector < CRemoteShotSyncData* > ::iterator iter;
    for ( iter = ShotSyncData.begin (); iter != ShotSyncData.end (); iter++ )
    {
        if ( *iter && (*iter)->m_pPed == pPed )
        {
            (*iter)->m_vecShotTarget = pData->m_vecShotTarget;
            return;
        }
    }

    CRemoteShotSyncData* pNew = new CRemoteShotSyncData;
    pNew->m_pPed = pPed;
    pNew->m_vecShotTarget = pData->m_vecShotTarget;
    ShotSyncData.push_back ( pNew );
}
