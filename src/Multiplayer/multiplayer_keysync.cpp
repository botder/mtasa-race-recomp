/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/multiplayer_keysync.cpp
*  PURPOSE:     Multiplayer module keysync methods
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

extern CMultiplayerSA* pMultiplayer;

DWORD dwCurrentPlayerPed = 0;       // stores the player ped temporarily during hooks
DWORD dwCurrentVehicle = 0;         // stores the current vehicle during the hooks
DWORD dwParameter = 0;
DWORD dwSwitchResult = 0;
BOOL bRadioHackInstalled = FALSE;
DWORD dwContextDepth = 0;           // ProcessControl can call itself for another ped or vehicle
BOOL bNotInLocalContext = FALSE;
DWORD dwContextUnknown = 0;         // only set to zero

VOID ReturnContextToLocalPlayer()
{
    if ( dwContextDepth == 1 && bNotInLocalContext )
    {
        DWORD oldProt, oldProt2;

        pGameInterface->GetPad()->Restore();

        dwContextDepth = 0;
        dwContextUnknown = 0;
        bNotInLocalContext = FALSE;

        // Prevent the game making remote player's weapons get switched by the local player's
        VirtualProtect((LPVOID)0x60D850,3,PAGE_EXECUTE_READWRITE,&oldProt);
        *(BYTE *)0x60D850 = 0x56;
        *(BYTE *)0x60D851 = 0x57;
        *(BYTE *)0x60D852 = 0x8B;
        VirtualProtect((LPVOID)0x60D850,3,oldProt,&oldProt2);

        if ( bRadioHackInstalled )
        {
            // radio change on startup hack
            VirtualProtect((LPVOID)0x50237C,5,PAGE_EXECUTE_READWRITE,&oldProt);
            *(BYTE *)0x50237C = 0xE8;
            *(BYTE *)0x50237D = 0x9F;
            *(BYTE *)0x50237E = 0x37;
            *(BYTE *)0x50237F = 0xFF;
            *(BYTE *)0x502380 = 0xFF;
            VirtualProtect((LPVOID)0x50237C,5,oldProt,&oldProt2);

            // For tanks, to prevent our mouse movement affecting remote tanks
            // 006AEA25   0F85 60010000    JNZ gta_sa.006AEB8B
            VirtualProtect((LPVOID)0x6AEA25,2,PAGE_EXECUTE_READWRITE,&oldProt);
            *(BYTE *)0x6AEA25 = 0x0F;
            *(BYTE *)0x6AEA26 = 0x85;
            VirtualProtect((LPVOID)0x6AEA25,2,oldProt,&oldProt2);

            // Prevent the game making remote players vehicle's audio behave like locals (and deleting
            // radio etc when they are removed) - issue #95
            VirtualProtect((LPVOID)0x50230C,1,PAGE_EXECUTE_READWRITE,&oldProt);
            *(BYTE *)0x50230C = 0x01;
            VirtualProtect((LPVOID)0x50230C,1,oldProt,&oldProt2);

            bRadioHackInstalled = FALSE;
        }
    }
    else if ( dwContextDepth > 0 )
    {
        dwContextDepth--;
    }
}

BOOL SwitchContext ( CPed* thePed )
{
    DWORD oldProt, oldProt2;

    CPed* pLocalPlayerPed = pGameInterface->GetPools ()->GetPedFromRef ( 1 ); // the player
    dwContextDepth++;

    CPad* pLocalPad = pGameInterface->GetPad ();
    CPadSAInterface* pLocalPadInterface = ( (CPadSA*) pLocalPad )->GetInterface ();

    if ( thePed )
    {
        // We're not switching to local player, and are we not already in another context?
        if ( pLocalPlayerPed != thePed && dwContextDepth == 1 )
        {
            // Grab the remote data storage for the player we're context switching to
            CRemoteDataStorageSA* data = (CRemoteDataStorageSA*) pMultiplayer->GetRemoteData ()->Get ( (CPlayerPed*) thePed );

            // Store the local pad
            pLocalPad->Store ();

            // Change the local player's pad to the remote player's
            memcpy ( pLocalPadInterface, &data->m_pad, sizeof ( CPadSAInterface ) );

            // Prevent the game making remote player's weapons get switched by the local player's
            VirtualProtect((LPVOID)0x60D850,3,PAGE_EXECUTE_READWRITE,&oldProt);
            *(BYTE *)0x60D850 = 0xC2;
            *(BYTE *)0x60D851 = 0x04;
            *(BYTE *)0x60D852 = 0x00;
            VirtualProtect((LPVOID)0x60D850,3,oldProt,&oldProt2);

            bNotInLocalContext = TRUE;
        }
    }
    else
    {
        memset ( pLocalPadInterface, 0, sizeof ( CPadSAInterface ) );
    }

    return FALSE;
}

BOOL SwitchContext ( CVehicleSAInterface* pVehicleInterface )
{
    // Grab the vehicle and its driver
    CVehicle* pVehicle = pGameInterface->GetPools ()->GetVehicle ( pVehicleInterface );
    if ( pVehicle )
    {
        CPed* pDriver = pVehicle->GetDriver ();
        if ( pDriver )
        {
            SwitchContext ( pDriver );
            if ( bNotInLocalContext )
            {
                DWORD oldProt, oldProt2;

                // radio change on startup hack
                VirtualProtect((LPVOID)0x50237C,5,PAGE_EXECUTE_READWRITE,&oldProt);
                memset ( (void *)0x50237C, 0x90, 5 );
                VirtualProtect((LPVOID)0x50237C,5,oldProt,&oldProt2);

                // Prevent the game making remote players vehicle's audio behave like locals (and deleting
                // radio etc when they are removed) - issue #95
                VirtualProtect((LPVOID)0x50230C,1,PAGE_EXECUTE_READWRITE,&oldProt);
                *(BYTE *)0x50230C = 0x00;
                VirtualProtect((LPVOID)0x50230C,1,oldProt,&oldProt2);

                // This field is in the audio entity of the vehicle, its meaning is not known
                *((BYTE *)pVehicleInterface + 0x1DD) = 0;

                // For tanks, to prevent our mouse movement affecting remote tanks
                // 006AEA25   90               NOP
                // 006AEA26   E9 60010000      JMP gta_sa.006AEB8B
                VirtualProtect((LPVOID)0x6AEA25,2,PAGE_EXECUTE_READWRITE,&oldProt);
                *(BYTE *)0x6AEA25 = 0x90;
                *(BYTE *)0x6AEA26 = 0xE9;
                VirtualProtect((LPVOID)0x6AEA25,2,oldProt,&oldProt2);

                bRadioHackInstalled = TRUE;
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL SwitchContext ( CPedSAInterface* pPedInterface )
{
    CPed* pLocalPlayerPed = pGameInterface->GetPools ()->GetPedFromRef ( 1 );
    CPed* pPed = pGameInterface->GetPools ()->GetPed ( (DWORD*) pPedInterface );
    return SwitchContext ( pPed );
}

VOID _declspec(naked) HOOK_CPlayerPed__ProcessControl()
{
    _asm
    {
        mov     dwCurrentPlayerPed, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CPedSAInterface *)dwCurrentPlayerPed);

    _asm
    {
        popad
        mov     edx, FUNC_CPlayerPed__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CAutomobile__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CAutomobile__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CMonsterTruck__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CMonsterTruck__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CTrailer__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CTrailer__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CQuadBike__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CQuadBike__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CPlane__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CPlane__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CBmx__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CBmx__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CTrain__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CTrain__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CBoat__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CBoat__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CBike__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CBike__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID _declspec(naked) HOOK_CHeli__ProcessControl()
{
    _asm
    {
        mov     dwCurrentVehicle, ecx
        pushad
    }

    dwSwitchResult = SwitchContext((CVehicleSAInterface *)dwCurrentVehicle);

    _asm
    {
        popad
        mov     edx, FUNC_CHeli__ProcessControl
        call    edx
        pushad
    }

    ReturnContextToLocalPlayer ();

    _asm
    {
        popad
        retn
    }
}

VOID InitKeysyncHooks()
{
    HookInstallMethod(VTBL_CPlayerPed__ProcessControl,      (DWORD)HOOK_CPlayerPed__ProcessControl);
    HookInstallMethod(VTBL_CAutomobile__ProcessControl,     (DWORD)HOOK_CAutomobile__ProcessControl);
    HookInstallMethod(VTBL_CMonsterTruck__ProcessControl,   (DWORD)HOOK_CMonsterTruck__ProcessControl);
    HookInstallMethod(VTBL_CTrailer__ProcessControl,        (DWORD)HOOK_CTrailer__ProcessControl);
    HookInstallMethod(VTBL_CQuadBike__ProcessControl,       (DWORD)HOOK_CQuadBike__ProcessControl);
    HookInstallMethod(VTBL_CPlane__ProcessControl,          (DWORD)HOOK_CPlane__ProcessControl);
    HookInstallMethod(VTBL_CBmx__ProcessControl,            (DWORD)HOOK_CBmx__ProcessControl);
    HookInstallMethod(VTBL_CTrain__ProcessControl,          (DWORD)HOOK_CTrain__ProcessControl);
    HookInstallMethod(VTBL_CBoat__ProcessControl,           (DWORD)HOOK_CBoat__ProcessControl);
    HookInstallMethod(VTBL_CBike__ProcessControl,           (DWORD)HOOK_CBike__ProcessControl);
    HookInstallMethod(VTBL_CHeli__ProcessControl,           (DWORD)HOOK_CHeli__ProcessControl);
    HookInstallMethod(VTBL_CHeli__ProcessControl,           (DWORD)HOOK_CHeli__ProcessControl);

    // not strictly for keysync, to make CPlayerPed::GetPlayerInfoForThisPlayerPed always return the local playerinfo
    // 00609FF2     EB 1F          JMP SHORT gta_sa_u.0060A013
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x609FF2,5,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x609FF2, 0xEB, 1);
    memset((void *)0x609FF3, 0x1F, 1);
    memset((void *)0x609FF4, 0x90, 1);
    memset((void *)0x609FF5, 0x90, 1);
    memset((void *)0x609FF6, 0x90, 1);
    VirtualProtect((LPVOID)0x609FF2,5,oldProt,&oldProt2);

    // and this is to fix bike sync (I hope)
    // 006BC9EB   9090               NOP NOP
    VirtualProtect((LPVOID)0x6BC9EB,2,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x6BC9EB, 0x90, 2);
    VirtualProtect((LPVOID)0x6BC9EB,2,oldProt,&oldProt2);
}
