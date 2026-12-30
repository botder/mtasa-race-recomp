// Slim interfaces of multiplayer_sa.dll as the map editor uses them.
// The offsets come from the calls in the shipped file. "Unknown" entries only keep the vtable layout.

#ifndef __EDITOR_SDK_MULTIPLAYER_H
#define __EDITOR_SDK_MULTIPLAYER_H

#include "CMatrix.h"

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
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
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
    virtual void Unknown0C ( bool bUnknown ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void SetCenterOfWorld ( CEntity* pEntity, CVector* vecPosition, float fHeading ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void DisablePadHandler ( bool bDisabled ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual void SetUnknown24Handler ( bool (*pfnHandler) ( void ) ) = 0;
    virtual void Unknown28 ( bool bUnknown ) = 0;
    virtual void Unknown2C ( bool bUnknown ) = 0;
    virtual void Unknown30 ( bool bUnknown ) = 0;
    virtual void Unknown34 ( bool bUnknown ) = 0;
    virtual void SetAmbientColor ( unsigned long ulRed, unsigned long ulGreen, unsigned long ulBlue, unsigned long ulRed2, unsigned long ulGreen2, unsigned long ulBlue2 ) = 0;
    virtual void ResetAmbientColor ( void ) = 0;
    virtual void Unknown40 ( bool bUnknown ) = 0;
    virtual void Unknown44 ( bool bUnknown ) = 0;
    virtual void Unknown48 ( void ) = 0;
    virtual void Unknown4C ( void ) = 0;
    virtual void Unknown50 ( void ) = 0;
    virtual void ConvertEulerAnglesToMatrix ( CMatrix& Matrix, float fX, float fY, float fZ ) = 0;
    virtual void ConvertMatrixToEulerAngles ( CMatrix& Matrix, float& fX, float& fY, float& fZ ) = 0;
};

#endif
