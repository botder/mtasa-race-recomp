// Slim interfaces of multiplayer_sa.dll as the map editor uses them.
// The offsets come from the calls in the shipped file. "Unknown" entries only keep the vtable layout.

#ifndef __EDITOR_SDK_MULTIPLAYER_H
#define __EDITOR_SDK_MULTIPLAYER_H

#include "CMatrix.h"

struct CControllerState;

class CEntity;
class CMultiplayer;
class CPlayerPed;
class CRemoteDataManager;
class CRemotePlayer;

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
    virtual void Unknown18 ( void ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void DisableAllVehicleWeapons ( bool bDisable ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual void Unknown28 ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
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
