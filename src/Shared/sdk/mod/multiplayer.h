/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods
*  FILE:        sdk/mod/multiplayer.h
*  PURPOSE:     multiplayer_sa.dll interfaces as the mods use them
*
*****************************************************************************/

// The offsets come from the calls in the shipped files. "Unknown" entries only keep the vtable layout.
// Named slots follow sdk/multiplayer.

#ifndef __MOD_SDK_MULTIPLAYER_H
#define __MOD_SDK_MULTIPLAYER_H

#include "../CMatrix.h"

struct CControllerState;

class CEntity;
class CPlayerPed;

class CRemotePlayer
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void GetCurrentControllerState ( CControllerState* pState ) = 0;
    virtual void GetLastControllerState ( CControllerState* pState ) = 0;
    virtual void SetCurrentControllerState ( CControllerState* pState ) = 0;
    virtual void SetLastControllerState ( CControllerState* pState ) = 0;
    virtual void Remove ( void ) = 0;
};

class CRemoteDataManager
{
public:
    virtual CRemotePlayer* Get ( CPlayerPed* pPlayer ) = 0;
};

class CMultiplayer
{
public:
    virtual CRemoteDataManager* GetRemoteDataManager ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void HideRadar ( bool bHide ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void SetCenterOfWorld ( CEntity* pEntity, CVector* vecPosition, float fHeading ) = 0;
    virtual void DisablePadHandler ( bool bDisabled ) = 0;
    virtual void DisableHeatHazeEffect ( bool bDisabled ) = 0;
    virtual void DisableAllVehicleWeapons ( bool bDisable ) = 0;
    virtual void SetExplosionHandler ( bool (*pfnHandler) ( void ) ) = 0;
    virtual void AllowMouseMovement ( bool bAllow ) = 0;
    virtual void DoSoundHacksOnLostFocus ( bool bLostFocus ) = 0;
    virtual void DisableZoneNames ( bool bDisabled ) = 0;
    virtual void DisableBirds ( bool bDisabled ) = 0;
    virtual void SetSkyColor ( unsigned char TopRed, unsigned char TopGreen, unsigned char TopBlue, unsigned char BottomRed, unsigned char BottomGreen, unsigned char BottomBlue ) = 0;
    virtual void ResetSky ( void ) = 0;
    virtual void DisableClouds ( bool bDisabled ) = 0;
    virtual void DisableEnterExitVehicleKey ( bool bDisabled ) = 0;
    virtual void Unknown48 ( void ) = 0;
    virtual void Unknown4C ( void ) = 0;
    virtual void Unknown50 ( void ) = 0;
    virtual void ConvertEulerAnglesToMatrix ( CMatrix& Matrix, float fX, float fY, float fZ ) = 0;
    virtual void ConvertMatrixToEulerAngles ( CMatrix& Matrix, float& fX, float& fY, float& fZ ) = 0;
};

#endif
