/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/multiplayer_keysync.h
*  PURPOSE:     Multiplayer module keysync methods
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __MULTIPLAYER_KEYSYNC
#define __MULTIPLAYER_KEYSYNC

#define FUNC_CPlayerPed__ProcessControl       0x60EA90
#define VTBL_CPlayerPed__ProcessControl       0x86D190
#define FUNC_CAutomobile__ProcessControl      0x6B1880
#define VTBL_CAutomobile__ProcessControl      0x871148
#define FUNC_CMonsterTruck__ProcessControl    0x6C8250
#define VTBL_CMonsterTruck__ProcessControl    0x871800
#define FUNC_CTrailer__ProcessControl         0x6CED20
#define VTBL_CTrailer__ProcessControl         0x871C50
#define FUNC_CQuadBike__ProcessControl        0x6CDCC0
#define VTBL_CQuadBike__ProcessControl        0x871B10
#define FUNC_CPlane__ProcessControl           0x6C9260
#define VTBL_CPlane__ProcessControl           0x871970
#define FUNC_CBmx__ProcessControl             0x6BFA30
#define VTBL_CBmx__ProcessControl             0x871550
#define FUNC_CTrain__ProcessControl           0x6F86A0
#define VTBL_CTrain__ProcessControl           0x872398
#define FUNC_CBoat__ProcessControl            0x6F1770
#define VTBL_CBoat__ProcessControl            0x8721C8
#define FUNC_CBike__ProcessControl            0x6B9250
#define VTBL_CBike__ProcessControl            0x871388
#define FUNC_CHeli__ProcessControl            0x6C7050
#define VTBL_CHeli__ProcessControl            0x8716A8

VOID InitKeysyncHooks();

VOID HOOK_CPlayerPed__ProcessControl();
VOID HOOK_CAutomobile__ProcessControl();
VOID HOOK_CMonsterTruck__ProcessControl();
VOID HOOK_CTrailer__ProcessControl();
VOID HOOK_CQuadBike__ProcessControl();
VOID HOOK_CPlane__ProcessControl();
VOID HOOK_CBmx__ProcessControl();
VOID HOOK_CTrain__ProcessControl();
VOID HOOK_CBoat__ProcessControl();
VOID HOOK_CBike__ProcessControl();
VOID HOOK_CHeli__ProcessControl();

VOID ReturnContextToLocalPlayer();
BOOL SwitchContext ( CPed* thePed );
BOOL SwitchContext ( CVehicleSAInterface* pVehicle );
BOOL SwitchContext ( CPedSAInterface* pPed );

#endif
