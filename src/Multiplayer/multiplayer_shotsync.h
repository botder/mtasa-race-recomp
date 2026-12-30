/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/multiplayer_shotsync.h
*  PURPOSE:     Multiplayer module shotsync methods
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __MULTIPLAYER_SHOTSYNC
#define __MULTIPLAYER_SHOTSYNC

#define HOOKPOS_CWeapon__Fire       0x742300

VOID InitShotsyncHooks();
VOID HOOK_CWeapon__Fire();

CShotSyncData* GetLocalPedShotSyncData ( );
VOID WriteTargetDataForPed ( CPedSAInterface* pPedInterface, DWORD vecTargetPosition );
VOID SetShotSyncDataForPed ( CPed* pPed, CShotSyncData* pData );

#endif
