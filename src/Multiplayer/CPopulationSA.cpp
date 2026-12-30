/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/CPopulationSA.cpp
*  PURPOSE:     Ped world population class
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CPedSAInterface*        pPedStorage;
CPopulationSA*          pSingleton;
DWORD                   pedVtable;

VOID HOOK_EndOf_CPopulation__Add();
VOID HOOK_CPopulation__RemovePed();

DWORD STORE_EndOf_CPopulation__Add = 0;
DWORD STORE_CPopulation__RemovePed = 0;

CivilianAddHandler*     m_pCivilianAddHandler;
CivilianRemoveHandler*  m_pCivilianRemoveHandler;

VOID CPopulationSA::AddPed ( CPedSAInterface * ped )
{
    list < CCivilianPedSA* > ::iterator iter;
    for ( iter = peds.begin (); iter != peds.end (); iter++ )
    {
        if ( ((CPedSA *)(*iter))->GetInterface() == ped )
        {
            return;
        }
    }

    CCivilianPedSA * pedVC = (CCivilianPedSA *)(CPedSA *)pGameInterface->GetPools()->CreateCivilianPed((DWORD *)ped );

    char szDebug[255] = {'\0'};
    DWORD dwPedInterface = (DWORD)pedVC->GetInterface();
    sprintf ( szDebug, "Civ ped added (%d) (0x%X -> 0x%X)\n", dwPedCount+1, (unsigned int)ped, dwPedInterface);

    if ( m_pCivilianAddHandler )
        m_pCivilianAddHandler ( pedVC );

    peds.push_back (pedVC);
    dwPedCount ++;
}

VOID CPopulationSA::RemovePed ( CPedSAInterface * ped )
{
    list < CCivilianPedSA* > ::iterator iter;
    for ( iter = peds.begin (); iter != peds.end (); iter++ )
    {
        if ( (*iter)->GetInterface() == ped )
        {
            char szDebug[255] = {'\0'};
            sprintf ( szDebug, "Civ ped removed (%d)\n", dwPedCount - 1);

            pGameInterface->GetPools()->RemovePed ( (CPed *)(CCivilianPed *)(*iter), false );

            if ( m_pCivilianRemoveHandler )
                m_pCivilianRemoveHandler ( (*iter) );

            peds.remove ( *iter );
            dwPedCount--;
            return;
        }
    }
}

DWORD CPopulationSA::GetPedCount ( )
{
    return dwPedCount;
}

CCivilianPed * CPopulationSA::GetFirstPed ()
{
    if ( peds.size () > 0 )
    {
        pedIter = peds.begin ();
        return *peds.begin ();
    }
    else
    {
        return NULL;
    }
}

CCivilianPed * CPopulationSA::GetNextPed ()
{
    ( pedIter )++;
    if ( pedIter != peds.end () )
    {
        return *pedIter;
    }
    else
    {
        return NULL;
    }
}

void CPopulationSA::SetCivilianAddHandler ( CivilianAddHandler * pCivilianAddHandler )
{
    m_pCivilianAddHandler = pCivilianAddHandler;
}

void CPopulationSA::SetCivilianRemoveHandler ( CivilianRemoveHandler * pCivilianRemoveHandler )
{
    m_pCivilianRemoveHandler = pCivilianRemoveHandler;
}

VOID _declspec(naked) HOOK_EndOf_CPopulation__Add()
{
    _asm
    {
        mov     pPedStorage, eax
        pushad
    }

    pSingleton->AddPed ( pPedStorage );

    _asm
    {
        popad
        add     esp, 0x3C
        retn
    }
}

VOID _declspec(naked) HOOK_CPopulation__RemovePed()
{
    /*
    00610F20  /$ 56             PUSH ESI
    00610F21  |. 8B7424 08      MOV ESI,DWORD PTR SS:[ESP+8]
    00610F25  |. 56             PUSH ESI
    */
    _asm
    {
        push    esi
        mov     esi, [esp+8]
        push    esi
        mov     pPedStorage, esi
        mov     ecx, [esi]
        mov     pedVtable, ecx
        pushad
    }

    if ( pedVtable == VTBL_CPlayerPed )
    {
        _asm
        {
            popad
            pop     esi
            pop     esi
            retn
        }
    }

    pSingleton->RemovePed(pPedStorage);

    _asm
    {
        popad
        mov     ecx, HOOKPOS_CPopulation__RemovePed
        add     ecx, 6
        jmp     ecx
    }
}

CPopulationSA::CPopulationSA()
{
    dwPedCount = 0;

    HookInstall(HOOKPOS_EndOf_CPopulation__Add, (DWORD)HOOK_EndOf_CPopulation__Add, &STORE_EndOf_CPopulation__Add, 6);
    HookInstall(HOOKPOS_CPopulation__RemovePed, (DWORD)HOOK_CPopulation__RemovePed, &STORE_CPopulation__RemovePed, 6);

    pSingleton = this;
    m_pCivilianRemoveHandler = NULL;
    m_pCivilianAddHandler = NULL;
}
