/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/CMultiplayerSA.cpp
*  PURPOSE:     Multiplayer module class
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

DWORD STORE_Unknown1 = 0;
DWORD STORE_Unknown2 = 0;
DWORD STORE_FindPlayerCoors = 0;
DWORD STORE_FindPlayerCentreOfWorld = 0;
DWORD STORE_FindPlayerHeading = 0;
DWORD STORE_CStreaming_Update_Caller = 0;
DWORD STORE_CHook_Draw_Caller = 0;
DWORD STORE_CRunningScript_Process = 0;
DWORD STORE_CExplosion_AddExplosion = 0;
DWORD STORE_CRealTimeShadowManager__ReturnRealTimeShadow = 0;
DWORD STORE_CCustomRoadsignMgr__RenderRoadsignAtomic = 0;

CEntitySAInterface* dwSavedPlayerPointer = 0;
CEntitySAInterface* activeEntityForStreaming = 0; // the entity that the streaming system considers active

CVector vecCenterOfWorld;
CVector vecExplosionLocation;
FLOAT fFalseHeading;
bool bSetCenterOfWorld;
bool bInStreamingUpdate;
bool bHideRadar;
bool bHasProcessedScript;
float fX, fY, fZ;
DWORD dwFunc;
char szModelName [255];
eExplosionType explosionType;
CPlayerInfo* pPlayerInfo;
DWORD bUnused; // not used by any code. The original has four such bytes here, the name is made up

ExplosionHandler* m_pExplosionHandler; // stores our handler

VOID HOOK_FindPlayerCoors();
VOID HOOK_FindPlayerCentreOfWorld();
VOID HOOK_FindPlayerHeading();
VOID HOOK_CStreaming_Update_Caller();
VOID HOOK_CHud_Draw_Caller();
VOID HOOK_CRunningScript_Process();
VOID HOOK_CExplosion_AddExplosion();
VOID HOOK_CRealTimeShadowManager__ReturnRealTimeShadow();
VOID HOOK_CCustomRoadsignMgr__RenderRoadsignAtomic();

void CMultiplayerSA::SetShotSyncDataForPed ( CPed* pPed, CShotSyncData* pData )
{
    ::SetShotSyncDataForPed ( pPed, pData );
}

CShotSyncData* CMultiplayerSA::GetLocalShotSyncData ( void )
{
    return GetLocalPedShotSyncData ( );
}

void CMultiplayerSA::DisablePadHandler ( bool bDisabled )
{
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x7449F0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bDisabled )
        *(BYTE *)0x7449F0 = 0xC3;
    else
        *(BYTE *)0x7449F0 = 0x8B;
    VirtualProtect((LPVOID)0x7449F0,1,oldProt,&oldProt2);
}

void CMultiplayerSA::DisableHeatHazeEffect ( bool bDisable )
{
    *(bool *)0xC402BA = bDisable;
}

void CMultiplayerSA::DisableAllVehicleWeapons ( bool bDisable )
{
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x6E3950,1,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bDisable )
        *(BYTE *)0x6E3950 = 0xC3;
    else
        *(BYTE *)0x6E3950 = 0x83;
    VirtualProtect((LPVOID)0x6E3950,1,oldProt,&oldProt2);
}

void CMultiplayerSA::DisableZoneNames ( bool bDisabled )
{
    pGameInterface->GetHud()->DisableAreaName ( bDisabled );
}

void CMultiplayerSA::DisableBirds ( bool bDisabled )
{
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x712330,1,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bDisabled )
        *(BYTE *)0x712330 = 0xC3;
    else
        *(BYTE *)0x712330 = 0xA1;
    VirtualProtect((LPVOID)0x712330,1,oldProt,&oldProt2);
}

void CMultiplayerSA::DisableClouds ( bool bDisabled )
{
    DWORD oldProt, oldProt2;

    // volumetric clouds
    VirtualProtect((LPVOID)0x716380,1,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bDisabled )
        *(BYTE *)0x716380 = 0xC3;
    else
        *(BYTE *)0x716380 = 0xA1;
    VirtualProtect((LPVOID)0x716380,1,oldProt,&oldProt2);

    // normal clouds
    VirtualProtect((LPVOID)0x713950,1,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bDisabled )
        *(BYTE *)0x713950 = 0xC3;
    else
        *(BYTE *)0x713950 = 0x83;
    VirtualProtect((LPVOID)0x713950,1,oldProt,&oldProt2);

    // plane trails (not really clouds, but they're sort of vapour)
    VirtualProtect((LPVOID)0x717180,3,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bDisabled )
    {
        *(BYTE *)0x717180 = 0xC2;
        *(BYTE *)0x717181 = 0x04;
        *(BYTE *)0x717182 = 0x00;
    }
    else
    {
        *(BYTE *)0x717180 = 0x83;
        *(BYTE *)0x717181 = 0xEC;
        *(BYTE *)0x717182 = 0x08;
    }
    VirtualProtect((LPVOID)0x717180,3,oldProt,&oldProt2);
}

void CMultiplayerSA::SetSkyColor ( unsigned char TopRed, unsigned char TopGreen, unsigned char TopBlue, unsigned char BottomRed, unsigned char BottomGreen, unsigned char BottomBlue )
{
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x561760,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x561760 = 0xC3;
    VirtualProtect((LPVOID)0x561760,1,oldProt,&oldProt2);

    *(BYTE *)0xB7C4C4 = TopRed;
    *(BYTE *)0xB7C4C6 = TopGreen;
    *(BYTE *)0xB7C4C8 = TopBlue;
    *(BYTE *)0xB7C4CA = BottomRed;
    *(BYTE *)0xB7C4CC = BottomGreen;
    *(BYTE *)0xB7C4CE = BottomBlue;
}

void CMultiplayerSA::ResetSky ( void )
{
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x561760,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x561760 = 0xA1;
    VirtualProtect((LPVOID)0x561760,1,oldProt,&oldProt2);
}

void CMultiplayerSA::SetExplosionHandler ( ExplosionHandler* pExplosionHandler )
{
    m_pExplosionHandler = pExplosionHandler;
}

void CMultiplayerSA::HideRadar ( bool bHide )
{
    bHideRadar = bHide;
}

void CMultiplayerSA::AllowMouseMovement ( bool bAllow )
{
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x6194A0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bAllow )
        *(BYTE *)0x6194A0 = 0xC3;
    else
        *(BYTE *)0x6194A0 = 0xE9;
    VirtualProtect((LPVOID)0x6194A0,1,oldProt,&oldProt2);
}

void CMultiplayerSA::DoSoundHacksOnLostFocus ( bool bLostFocus )
{
    DWORD oldProt, oldProt2;
    VirtualProtect((LPVOID)0x4D9888,5,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( bLostFocus )
        memset ( (void *)0x4D9888, 0x90, 5 );
    else
    {
        // 004D9888   . E8 03 F1 FF FF    CALL gta_sa_u.004D8990
        *(BYTE *)0x4D9888 = 0xE8;
        *(BYTE *)0x4D9889 = 0x03;
        *(BYTE *)0x4D988A = 0xF1;
        *(BYTE *)0x4D988B = 0xFF;
        *(BYTE *)0x4D988C = 0xFF;
    }
    VirtualProtect((LPVOID)0x4D9888,5,oldProt,&oldProt2);
}

void CMultiplayerSA::Unknown10 ( bool bUnknown )
{
}

VOID _declspec(naked) HOOK_FindPlayerCoors()
{
    /*
    0056E010   8B4424 08        MOV EAX,DWORD PTR SS:[ESP+8]
    0056E014   33D2             XOR EDX,EDX
    */
    if ( bSetCenterOfWorld && bInStreamingUpdate )
    {
        // Move our center of world into gta's center of world when it requests so
        _asm
        {
            lea     esi, vecCenterOfWorld
            mov     edi, [esp+4]
            mov     eax, edi
            movsd
            movsd
            movsd
            retn
        }
    }
    else
    {
        _asm
        {
            mov     eax, [esp+8]
            xor     edx, edx
            mov     ecx, HOOKPOS_FindPlayerCoors
            add     ecx, 6
            jmp     ecx
        }
    }
}

VOID _declspec(naked) HOOK_CStreaming_Update_Caller()
{
    /*
    0053BF09   8BF8             MOV EDI,EAX
    0053BF0B   E8 6027EDFF      CALL gta_sa.0040E670
    */
    bInStreamingUpdate = true;
    if ( activeEntityForStreaming )
    {
        _asm
        {
            mov     edi, FUNC_CPlayerInfoBase
            mov     ebx, [edi]
            mov     dwSavedPlayerPointer, ebx
            mov     ebx, activeEntityForStreaming
            mov     [edi], ebx
        }
    }

    _asm
    {
        mov     edi, eax
        mov     eax, FUNC_CStreaming_Update
        call    eax
    }

    if ( activeEntityForStreaming )
    {
        _asm
        {
            mov     edi, FUNC_CPlayerInfoBase
            mov     ebx, dwSavedPlayerPointer
            mov     [edi], ebx
        }
    }
    bInStreamingUpdate = false;

    _asm
    {
        mov     eax, HOOKPOS_CStreaming_Update_Caller
        add     eax, 7
        jmp     eax
    }
}

VOID _declspec(naked) HOOK_CHud_Draw_Caller()
{
    /*
    0053E4FA   . E8 318BFCFF                          CALL gta_sa_u.00507030
    0053E4FF   . E8 DC150500                          CALL gta_sa_u.0058FAE0
    */
    _asm
    {
        mov     edx, FUNC_CAudioEngine__DisplayRadioStationName
        call    edx
    }

    if ( !bSetCenterOfWorld )
    {
        _asm
        {
            mov     edx, FUNC_CHud_Draw
            call    edx
        }
    }
    else
    {
        if ( !bHideRadar )
        {
            _asm
            {
                mov     edx, 0x58A330
                call    edx
            }
        }
    }

    _asm
    {
        mov     eax, HOOKPOS_CHud_Draw_Caller
        add     eax, 10
        jmp     eax
    }
}

VOID _declspec(naked) HOOK_FindPlayerCentreOfWorld()
{
    /*
    0056E250  /$ 8B4424 04      MOV EAX,DWORD PTR SS:[ESP+4]
    0056E254  |. 85C0           TEST EAX,EAX
    */
    if ( !bSetCenterOfWorld )
    {
        _asm
        {
            mov     eax, [esp+4]
            test    eax, eax
            mov     edx, HOOKPOS_FindPlayerCentreOfWorld
            add     edx, 6
            jmp     edx
        }
    }
    else
    {
        _asm
        {
            lea     eax, vecCenterOfWorld
            retn
        }
    }
}

VOID _declspec(naked) HOOK_FindPlayerHeading()
{
    /*
    0056E450  /$ 8B4C24 04      MOV ECX,DWORD PTR SS:[ESP+4]
    0056E454  |. 8BD1           MOV EDX,ECX
    */
    if ( !bSetCenterOfWorld )
    {
        _asm
        {
            mov     ecx, [esp+4]
            mov     edx, ecx
            mov     eax, HOOKPOS_FindPlayerHeading
            add     eax, 6
            jmp     eax
        }
    }
    else
    {
        _asm
        {
            fld     fFalseHeading
            retn
        }
    }
}

// this hook adds a null check to prevent the game crashing when objects are placed really high up (issue 517)
VOID _declspec(naked) HOOK_CCustomRoadsignMgr__RenderRoadsignAtomic()
{
    _asm
    {
        cmp     esi, 0
        jz      no_render

        // original code
        mov     eax, dword ptr[esi+4]
        fsub    [eax+64]
        mov     edx, HOOKPOS_CCustomRoadsignMgr__RenderRoadsignAtomic
        add     edx, 6
        jmp     edx
no_render:
        mov     edx, 0x6FF40B
        jmp     edx
    }
}

VOID _declspec(naked) HOOK_CExplosion_AddExplosion()
{
    if ( m_pExplosionHandler )
    {
        _asm
        {
            push    esi
            push    edi

            mov     esi, [esp+20]
            mov     explosionType, esi

            lea     edi, vecExplosionLocation
            mov     esi, esp
            add     esi, 24 // 3 DWORDS and RETURN address and 2 STORED REGISTERS
            movsd
            movsd
            movsd

            pop     edi
            pop     esi

            pushad
        }

        if ( !m_pExplosionHandler ( vecExplosionLocation, explosionType ) )
        {
            _asm    popad
            _asm    retn // if they return false from the handler, they don't want the explosion to show
        }
        else
        {
            _asm    popad
        }
    }

    _asm
    {
        // Replaced code
        sub     esp, 0x1C
        push    ebx
        push    ebp
        push    esi

        // Return to the calling function and resume (do the explosion)
        mov     edx, HOOKPOS_CExplosion_AddExplosion
        add     edx, 6
        jmp     edx
    }
}

VOID _declspec(naked) HOOK_CRealTimeShadowManager__ReturnRealTimeShadow()
{
    _asm
    {
        cmp     ecx, 0
        jz      dontclear
        mov     [ecx+308], 0
        mov     [eax], 0
dontclear:
        retn    4
    }
}

VOID _declspec(naked) HOOK_CRunningScript_Process()
{
    if ( !bHasProcessedScript )
    {
        CCamera* pCamera;
        pCamera = pGameInterface->GetCamera();
        pCamera->SetFadeColor ( 0, 0, 0 );
        pCamera->Fade ( 0.0f, FADE_OUT );

        dwFunc = 0x409D10; // RequestSpecialModel
        strcpy ( szModelName, "player" );
        _asm
        {
            push    26
            lea     eax, szModelName
            push    eax
            push    0
            call    dwFunc
            add     esp, 12
        }
        dwFunc = 0x40EA10; // load all requested models
        _asm
        {
            push    1
            call    dwFunc
            add     esp, 4
        }
        dwFunc = 0x60D790; // setup player ped
        _asm
        {
            push    0
            call    dwFunc
            add     esp, 4
        }

        pPlayerInfo = pGameInterface->GetPlayerInfo ();
        if ( pPlayerInfo )
        {
            pPlayerInfo->SetClothesTextureAndModel ( "VEST", "VEST", 0 );
            pPlayerInfo->SetClothesTextureAndModel ( "JEANSDENIM", "JEANS", 2 );
            pPlayerInfo->SetClothesTextureAndModel ( "SNEAKERBINCBLK", "SNEAKER", 3 );
            pPlayerInfo->SetClothesTextureAndModel ( "PLAYER_FACE", "HEAD", 1 );
            pPlayerInfo->RebuildPlayer ();
        }

        dwFunc = 0x420B80; // set position
        fX = 2488.562f;
        fY = -1666.864f;
        fZ = 12.8757f;
        _asm
        {
            mov     edi, 0xB7CD98
            push    fZ
            push    fY
            push    fX
            mov     ecx, [edi]
            call    dwFunc
        }

        bHasProcessedScript = true;
    }

    _asm    retn
}

void CMultiplayerSA::DisableEnterExitVehicleKey ( bool bDisabled )
{
    DWORD oldProt, oldProt2;

    // PREVENT THE PLAYER LEAVING THEIR VEHICLE
    //  005400D0     32C0           XOR AL,AL
    //  005400D2     C3             RETN
    VirtualProtect((LPVOID)0x5400D0,3,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( !bDisabled )
    {
        memset((VOID *)0x5400D0, 0x66, 1);
        memset((VOID *)0x5400D1, 0x83, 1);
        memset((VOID *)0x5400D2, 0xB9, 1);
    }
    else
    {
        memset((VOID *)0x5400D0, 0x32, 1);
        memset((VOID *)0x5400D1, 0xC0, 1);
        memset((VOID *)0x5400D2, 0xC3, 1);
    }
    VirtualProtect((LPVOID)0x5400D0,3,oldProt,&oldProt2);

    // CPad__ExitVehicleJustDown
    VirtualProtect((LPVOID)0x540120,3,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( !bDisabled )
    {
        memset((VOID *)0x540120, 0x90, 1);
        memset((VOID *)0x540121, 0x90, 1);
        memset((VOID *)0x540122, 0x90, 1);
    }
    else
    {
        memset((VOID *)0x540120, 0x32, 1);
        memset((VOID *)0x540121, 0xC0, 1);
        memset((VOID *)0x540122, 0xC3, 1);
    }
    VirtualProtect((LPVOID)0x540120,3,oldProt,&oldProt2);
}

void CMultiplayerSA::PreventLeavingVehicles ( void )
{
    DWORD oldProt, oldProt2;

    VirtualProtect((LPVOID)0x6B5A10,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6B5A10, 0xC3, 1);
    VirtualProtect((LPVOID)0x6B5A10,1,oldProt,&oldProt2);

    // 006B7449     E9 FF000000    JMP gta_sa.006B754D
    VirtualProtect((LPVOID)0x6B7449,3,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6B7449, 0xE9, 1);
    memset((VOID *)0x6B744A, 0xFF, 1);
    memset((VOID *)0x6B744B, 0x00, 1);
    VirtualProtect((LPVOID)0x6B7449,3,oldProt,&oldProt2);

    // 006B763C     E9 01010000    JMP gta_sa.006B7742
    VirtualProtect((LPVOID)0x6B763C,4,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6B763C, 0xE9, 1);
    memset((VOID *)0x6B763D, 0x01, 1);
    memset((VOID *)0x6B763E, 0x01, 1);
    memset((VOID *)0x6B763F, 0x00, 1);
    VirtualProtect((LPVOID)0x6B763C,4,oldProt,&oldProt2);

    // 006B7617     E9 26010000    JMP gta_sa.006B7742
    VirtualProtect((LPVOID)0x6B7617,5,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6B7617, 0xE9, 1);
    memset((VOID *)0x6B7618, 0x26, 1);
    memset((VOID *)0x6B7619, 0x01, 1);
    memset((VOID *)0x6B761A, 0x00, 1);
    memset((VOID *)0x6B761B, 0x00, 1);
    VirtualProtect((LPVOID)0x6B7617,5,oldProt,&oldProt2);

    // 006B62A7     EB 74          JMP SHORT gta_sa.006B631D
    VirtualProtect((LPVOID)0x6B62A7,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6B62A7, 0xEB, 1);
    VirtualProtect((LPVOID)0x6B62A7,1,oldProt,&oldProt2);

    // 006B7642     E9 FB000000    JMP gta_sa_u.006B7742
    VirtualProtect((LPVOID)0x6B7642,5,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6B7642, 0xE9, 1);
    memset((VOID *)0x6B7643, 0xFB, 1);
    memset((VOID *)0x6B7644, 0x00, 1);
    memset((VOID *)0x6B7645, 0x00, 1);
    memset((VOID *)0x6B7646, 0x00, 1);
    VirtualProtect((LPVOID)0x6B7642,5,oldProt,&oldProt2);

    // 006B7449     E9 FF000000    JMP gta_sa_u.006B754D
    VirtualProtect((LPVOID)0x6B7449,3,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6B7449, 0xE9, 1);
    memset((VOID *)0x6B744A, 0xFF, 1);
    memset((VOID *)0x6B744B, 0x00, 1);
    VirtualProtect((LPVOID)0x6B7449,3,oldProt,&oldProt2);

    // For quadbikes hitting water
    // 006A90D8   E9 29020000      JMP gta_sa.006A9306
    VirtualProtect((LPVOID)0x6A90D8,5,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((VOID *)0x6A90D8, 0xE9, 1);
    memset((VOID *)0x6A90D9, 0x29, 1);
    memset((VOID *)0x6A90DA, 0x02, 1);
    memset((VOID *)0x6A90DB, 0x00, 1);
    memset((VOID *)0x6A90DC, 0x00, 1);
    VirtualProtect((LPVOID)0x6A90D8,5,oldProt,&oldProt2);
}

void CMultiplayerSA::Reset ( void )
{
    bHideRadar = false;
    m_pExplosionHandler = NULL;
    DisableAllVehicleWeapons ( false );
}

// The position of this line is inferred: the original has the functions of this header here
#include <CMatrix_Pad.h>

void CMultiplayerSA::InitHooks ( void )
{
    InitKeysyncHooks();
    InitShotsyncHooks();

    bSetCenterOfWorld = false;
    bHasProcessedScript = false;

    DWORD oldProt, oldProt2;

    // increase the number of vehicles types (not actual vehicles) that can be loaded at once
    *(int *)0x8a5a84 = 127;

    // DISABLE CGameLogic::Update
    VirtualProtect((LPVOID)0x442AD0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x442AD0, 0xC3, 1);
    VirtualProtect((LPVOID)0x442AD0,1,oldProt,&oldProt2);

    HookInstall(HOOKPOS_FindPlayerCoors, (DWORD)HOOK_FindPlayerCoors, &STORE_FindPlayerCoors, 6);
    HookInstall(HOOKPOS_FindPlayerCentreOfWorld, (DWORD)HOOK_FindPlayerCentreOfWorld, &STORE_FindPlayerCentreOfWorld, 6);
    HookInstall(HOOKPOS_FindPlayerHeading, (DWORD)HOOK_FindPlayerHeading, &STORE_FindPlayerHeading, 6);
    HookInstall(HOOKPOS_CStreaming_Update_Caller, (DWORD)HOOK_CStreaming_Update_Caller, &STORE_CStreaming_Update_Caller, 7);
    HookInstall(HOOKPOS_CHud_Draw_Caller, (DWORD)HOOK_CHud_Draw_Caller, &STORE_CHook_Draw_Caller, 10);
    HookInstall(HOOKPOS_CRunningScript_Process, (DWORD)HOOK_CRunningScript_Process, &STORE_CRunningScript_Process, 6);
    HookInstall(HOOKPOS_CExplosion_AddExplosion, (DWORD)HOOK_CExplosion_AddExplosion, &STORE_CExplosion_AddExplosion, 6);
    HookInstall(HOOKPOS_CRealTimeShadowManager__ReturnRealTimeShadow, (DWORD)HOOK_CRealTimeShadowManager__ReturnRealTimeShadow, &STORE_CRealTimeShadowManager__ReturnRealTimeShadow, 6);
    HookInstall(HOOKPOS_CCustomRoadsignMgr__RenderRoadsignAtomic, (DWORD)HOOK_CCustomRoadsignMgr__RenderRoadsignAtomic, &STORE_CCustomRoadsignMgr__RenderRoadsignAtomic, 6);

    // Increase VehicleStruct pool size
    VirtualProtect((LPVOID)0x5B8FE4,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x5B8FE4 = 0x7F;
    VirtualProtect((LPVOID)0x5B8FE4,1,oldProt,&oldProt2);

    // CTaskSimpleCarDrive: Swaps driveby for gang-driveby for drivers
    VirtualProtect((LPVOID)0x6446A7,6,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x6446A7, 0x90, 6);
    VirtualProtect((LPVOID)0x6446A7,6,oldProt,&oldProt2);

    // CTaskSimpleCarDrive: Swaps driveby for gang-driveby for passengers
    VirtualProtect((LPVOID)0x6446BD,6,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x6446BD, 0x90, 6);
    VirtualProtect((LPVOID)0x6446BD,6,oldProt,&oldProt2);

    // DISABLE PLAYING REPLAYS
    VirtualProtect((LPVOID)0x460390,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x460390, 0xC3, 1);
    VirtualProtect((LPVOID)0x460390,1,oldProt,&oldProt2);

    VirtualProtect((LPVOID)0x4600F0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x4600F0, 0xC3, 1);
    VirtualProtect((LPVOID)0x4600F0,1,oldProt,&oldProt2);

    VirtualProtect((LPVOID)0x45F050,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x45F050, 0xC3, 1);
    VirtualProtect((LPVOID)0x45F050,1,oldProt,&oldProt2);

    // DISABLE CHEATS
    VirtualProtect((LPVOID)0x439AF0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x439AF0, 0xC3, 1);
    VirtualProtect((LPVOID)0x439AF0,1,oldProt,&oldProt2);

    VirtualProtect((LPVOID)0x438370,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x438370, 0xC3, 1);
    VirtualProtect((LPVOID)0x438370,1,oldProt,&oldProt2);

    // DISABLE GARAGES
    VirtualProtect((LPVOID)0x44C8C0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x44C8C0, 0xC3, 1);
    VirtualProtect((LPVOID)0x44C8C0,1,oldProt,&oldProt2);

    // DISABLE STATS MESSAGES
    VirtualProtect((LPVOID)0x55B980,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x55B980, 0xC3, 1);
    VirtualProtect((LPVOID)0x55B980,1,oldProt,&oldProt2);

    VirtualProtect((LPVOID)0x559760,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x559760, 0xC3, 1);
    VirtualProtect((LPVOID)0x559760,1,oldProt,&oldProt2);

    // ALLOW more than 8 players (crash with more if this isn't done)
    // 0060D64D   90               NOP
    // 0060D64E   E9 9C000000      JMP gta_sa.0060D6EF
    VirtualProtect((LPVOID)0x60D64D,2,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x60D64D = 0x90;
    *(BYTE *)0x60D64E = 0xE9;
    VirtualProtect((LPVOID)0x60D64D,2,oldProt,&oldProt2);

    LPVOID patchAddress = NULL;

    // ALLOW ALT+TABBING WITHOUT PAUSING
    VirtualProtect((LPVOID)0x748ADD,2,PAGE_EXECUTE_READWRITE,&oldProt);
    if ( *(BYTE *)0x748ADD == 0xFF && *(BYTE *)0x748ADE == 0x53 )
        patchAddress = (LPVOID)0x748A8D;
    else
        patchAddress = (LPVOID)0x748ADD;
    VirtualProtect((LPVOID)patchAddress,6,oldProt,&oldProt2);

    VirtualProtect((LPVOID)patchAddress,6,PAGE_EXECUTE_READWRITE,&oldProt);
    memset(patchAddress, 0x90, 6);
    VirtualProtect((LPVOID)patchAddress,6,oldProt,&oldProt2);

    // CENTER VEHICLE NAME and ZONE NAME messages
    // 0058B0AD   6A 02            PUSH 2 // orientation
    // VEHICLE
    VirtualProtect((LPVOID)0x58B0AE,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x58B0AE = 0x00;
    VirtualProtect((LPVOID)0x58B0AE,1,oldProt,&oldProt2);

    // ZONE
    VirtualProtect((LPVOID)0x58AD56,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x58AD56 = 0x00;
    VirtualProtect((LPVOID)0x58AD56,1,oldProt,&oldProt2);

    // 85953C needs to equal 320.0 to center the text (640.0 being the base width)
    VirtualProtect((LPVOID)0x85953C,4,PAGE_EXECUTE_READWRITE,&oldProt);
    *(float *)0x85953C = 320.0f;
    VirtualProtect((LPVOID)0x85953C,4,oldProt,&oldProt2);

    // 0058B147   D80D 0C958500    FMUL DWORD PTR DS:[85950C] // the text needs to be moved to the left
    // VEHICLE
    VirtualProtect((LPVOID)0x58B149,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x58B149 = 0x3C;
    VirtualProtect((LPVOID)0x58B149,1,oldProt,&oldProt2);

    // ZONE
    VirtualProtect((LPVOID)0x58AE52,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x58AE52 = 0x3C;
    VirtualProtect((LPVOID)0x58AE52,1,oldProt,&oldProt2);

    // DISABLE SAM SITES
    VirtualProtect((LPVOID)0x5A07D0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x5A07D0 = 0xC3;
    VirtualProtect((LPVOID)0x5A07D0,1,oldProt,&oldProt2);

    // DISABLE TRAINS (AUTO GENERATED ONES)
    VirtualProtect((LPVOID)0x6F7900,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x6F7900 = 0xC3;
    VirtualProtect((LPVOID)0x6F7900,1,oldProt,&oldProt2);

    // DISABLE PLANES
    VirtualProtect((LPVOID)0x6CD2F0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x6CD2F0 = 0xC3;
    VirtualProtect((LPVOID)0x6CD2F0,1,oldProt,&oldProt2);

    // DISABLE EMERGENCY VEHICLES
    VirtualProtect((LPVOID)0x42B7D0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x42B7D0 = 0xC3;
    VirtualProtect((LPVOID)0x42B7D0,1,oldProt,&oldProt2);

    // DISABLE CAR GENERATORS
    VirtualProtect((LPVOID)0x6F3F40,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x6F3F40 = 0xC3;
    VirtualProtect((LPVOID)0x6F3F40,1,oldProt,&oldProt2);

    // DISABLE CEntryExitManager::Update (they crash when you enter anyway)
    VirtualProtect((LPVOID)0x440D10,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x440D10 = 0xC3;
    VirtualProtect((LPVOID)0x440D10,1,oldProt,&oldProt2);

    // Disable MENU AFTER alt + tab
    // 0053BC72   C605 7B67BA00 01 MOV BYTE PTR DS:[BA677B],1
    VirtualProtect((LPVOID)0x53BC78,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x53BC78 = 0x00;
    VirtualProtect((LPVOID)0x53BC78,1,oldProt,&oldProt2);

    // DISABLE HUNGER MESSAGES
    VirtualProtect((LPVOID)0x56E740,5,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x56E740, 0x90, 5);
    VirtualProtect((LPVOID)0x56E740,5,oldProt,&oldProt2);

    // DISABLE RANDOM VEHICLE UPGRADES
    VirtualProtect((LPVOID)0x6B0BC2,1,PAGE_EXECUTE_READWRITE,&oldProt);
    memset((void *)0x6B0BC2, 0xEB, 1);
    VirtualProtect((LPVOID)0x6B0BC2,1,oldProt,&oldProt2);

    // STOP IT TRYING TO LOAD THE SCM
    VirtualProtect((LPVOID)0x468EB5,2,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x468EB5 = 0xEB;
    *(BYTE *)0x468EB6 = 0x32;
    VirtualProtect((LPVOID)0x468EB5,2,oldProt,&oldProt2);

    // SORT OF HACK to make peds always walk around, even when in free-camera mode (in the editor)
    VirtualProtect((LPVOID)0x53C017,2,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x53C017 = 0x90;
    *(BYTE *)0x53C018 = 0x90;
    VirtualProtect((LPVOID)0x53C017,2,oldProt,&oldProt2);

    // DISABLE random cars (the patch itself is not there, as in the released source)
    VirtualProtect((LPVOID)0x4341C0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    VirtualProtect((LPVOID)0x4341C0,1,oldProt,&oldProt2);

    // DISABLE heat flashes (the second address is wrong in the original, too)
    VirtualProtect((LPVOID)0x6E3521,2,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x6E3521 = 0x90;
    *(BYTE *)0x6E3522 = 0xE9;
    VirtualProtect((LPVOID)0x4341C0,2,oldProt,&oldProt2);

    // HACK to allow boats to be rotated
    // 006F2089   58               POP EAX, followed by four NOP
    VirtualProtect((LPVOID)0x6F2089,5,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x6F2089 = 0x58;
    memset((void *)0x6F208A,0x90,4);
    VirtualProtect((LPVOID)0x6F2089,5,oldProt,&oldProt2);

    // Prevent the game deleting _any_ far away vehicles - will cause issues for population vehicles in the future
    VirtualProtect((LPVOID)0x42CD10,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x42CD10 = 0xC3;
    VirtualProtect((LPVOID)0x42CD10,1,oldProt,&oldProt2);

    // DISABLE real-time shadows for peds
    VirtualProtect((LPVOID)0x5E68A0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x5E68A0 = 0xEB;
    VirtualProtect((LPVOID)0x5E68A0,1,oldProt,&oldProt2);

    // and some more, just to be safe
    // 00542483   EB 0B            JMP SHORT gta_sa.00542490
    VirtualProtect((LPVOID)0x542483,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x542483 = 0xEB;
    VirtualProtect((LPVOID)0x542483,1,oldProt,&oldProt2);

    // DISABLE weapon pickups
    VirtualProtect((LPVOID)0x5B47B0,1,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x5B47B0 = 0xC3;
    VirtualProtect((LPVOID)0x5B47B0,1,oldProt,&oldProt2);

    // INCREASE CEntyInfoNode pool size
    // 00550FB9   68 F4010000      PUSH 1F4
    VirtualProtect((LPVOID)0x550FBA,2,PAGE_EXECUTE_READWRITE,&oldProt);
    *(BYTE *)0x550FBA = 0x00;
    *(BYTE *)0x550FBB = 0x10;
    VirtualProtect((LPVOID)0x550FBA,2,oldProt,&oldProt2);
}

void CMultiplayerSA::SetCenterOfWorld ( CEntity* entity, CVector* vecPosition, FLOAT fHeading )
{
    if ( vecPosition )
    {
        bInStreamingUpdate = false;
        vecCenterOfWorld.fX = vecPosition->fX;
        vecCenterOfWorld.fY = vecPosition->fY;
        vecCenterOfWorld.fZ = vecPosition->fZ;

        if ( entity )
        {
            activeEntityForStreaming = ((CPedSA*)(CPed*)entity)->GetInterface();
        }

        fFalseHeading = fHeading;
        bSetCenterOfWorld = true;
    }
    else
    {
        activeEntityForStreaming = NULL;
        bSetCenterOfWorld = false;
    }
}

CMultiplayerSA::CMultiplayerSA ( void )
{
    RemoteData = new CRemoteDataSA;
    Population = new CPopulationSA;
    m_pExplosionHandler = NULL;
}

void CMultiplayerSA::ConvertEulerAnglesToMatrix ( CMatrix& Matrix, float fX, float fY, float fZ )
{
    CMatrix_Padded matrixPadded ( Matrix );
    CMatrix_Padded* pMatrixPadded = &matrixPadded;
    DWORD dwFunc = FUNC_CMatrix__ConvertFromEulerAngles;
    int iUnknown = 21;
    _asm
    {
        push    iUnknown
        push    fZ
        push    fY
        push    fX
        mov     ecx, pMatrixPadded
        call    dwFunc
    }

    // Convert the result matrix to the CMatrix we know
    matrixPadded.ConvertToMatrix ( Matrix );
}

void CMultiplayerSA::ConvertMatrixToEulerAngles ( const CMatrix& Matrix, float& fX, float& fY, float& fZ )
{
    // Convert the given matrix to a padded matrix
    CMatrix_Padded matrixPadded ( Matrix );

    // Grab its pointer and call gta's func
    CMatrix_Padded* pMatrixPadded = &matrixPadded;
    DWORD dwFunc = FUNC_CMatrix__ConvertToEulerAngles;
    float* pfX = &fX;
    float* pfY = &fY;
    float* pfZ = &fZ;
    int iUnknown = 21;
    _asm
    {
        push    iUnknown
        push    pfZ
        push    pfY
        push    pfX
        mov     ecx, pMatrixPadded
        call    dwFunc
    }
}
