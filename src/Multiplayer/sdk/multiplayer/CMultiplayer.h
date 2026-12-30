/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/sdk/multiplayer/CMultiplayer.h
*  PURPOSE:     Multiplayer subsystem interface
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMULTIPLAYER
#define __CMULTIPLAYER

#include <CMatrix.h>
#include <game/Game.h>

typedef bool ( ExplosionHandler ) ( CVector& vecPosition, eExplosionType ExplosionType );
typedef void ( CivilianAddHandler ) ( CCivilianPed* pPed );
typedef void ( CivilianRemoveHandler ) ( CCivilianPed* pPed );

class CShotSyncData
{
public:
    CVector m_vecShotTarget;
};

// The controller state of one remote player
class CRemoteDataStorage
{
public:
    virtual CPlayerPed*         GetPlayer                   ( void ) = 0;
    virtual void                SetPlayer                   ( CPlayerPed* pPlayer ) = 0;
    virtual CControllerState*   GetCurrentControllerState   ( CControllerState* pState ) = 0;
    virtual CControllerState*   GetLastControllerState      ( CControllerState* pState ) = 0;
    virtual void                SetCurrentControllerState   ( CControllerState* pState ) = 0;
    virtual void                SetLastControllerState      ( CControllerState* pState ) = 0;
    virtual void                Remove                      ( void ) = 0;
};

class CRemoteData
{
public:
    virtual CRemoteDataStorage* Get                         ( CPlayerPed* pPlayer ) = 0;
    virtual CRemoteDataStorage* GetByIndex                  ( int iIndex ) = 0;
};

class CPopulationMP
{
public:
    virtual DWORD               GetPedCount                 ( ) = 0;
    virtual CCivilianPed*       GetFirstPed                 ( ) = 0;
    virtual CCivilianPed*       GetNextPed                  ( ) = 0;
    virtual void                SetCivilianAddHandler       ( CivilianAddHandler* pCivilianAddHandler ) = 0;
    virtual void                SetCivilianRemoveHandler    ( CivilianRemoveHandler* pCivilianRemoveHandler ) = 0;
};

class CMultiplayer
{
public:
    virtual CRemoteData*        GetRemoteData               ( void ) = 0;
    virtual CPopulationMP*      GetPopulationMP             ( void ) = 0;
    virtual void                PreventLeavingVehicles      ( void ) = 0;
    virtual void                HideRadar                   ( bool bHide ) = 0;
    virtual void                Unknown10                   ( bool bUnknown ) = 0;
    virtual void                SetCenterOfWorld            ( CEntity* entity, CVector* vecPosition, FLOAT fHeading ) = 0;
    virtual void                DisablePadHandler           ( bool bDisabled ) = 0;
    virtual void                DisableHeatHazeEffect       ( bool bDisable ) = 0;
    virtual void                DisableAllVehicleWeapons    ( bool bDisable ) = 0;
    virtual void                SetExplosionHandler         ( ExplosionHandler* pExplosionHandler ) = 0;
    virtual void                AllowMouseMovement          ( bool bAllow ) = 0;
    virtual void                DoSoundHacksOnLostFocus     ( bool bLostFocus ) = 0;
    virtual void                DisableZoneNames            ( bool bDisabled ) = 0;
    virtual void                DisableBirds                ( bool bDisabled ) = 0;
    virtual void                SetSkyColor                 ( unsigned char TopRed, unsigned char TopGreen, unsigned char TopBlue, unsigned char BottomRed, unsigned char BottomGreen, unsigned char BottomBlue ) = 0;
    virtual void                ResetSky                    ( void ) = 0;
    virtual void                DisableClouds               ( bool bDisabled ) = 0;
    virtual void                DisableEnterExitVehicleKey  ( bool bDisabled ) = 0;
    virtual void                SetShotSyncDataForPed       ( CPed* pPed, CShotSyncData* pData ) = 0;
    virtual CShotSyncData*      GetLocalShotSyncData        ( void ) = 0;
    virtual void                Reset                       ( void ) = 0;
    virtual void                ConvertEulerAnglesToMatrix  ( CMatrix& Matrix, float fX, float fY, float fZ ) = 0;
    virtual void                ConvertMatrixToEulerAngles  ( const CMatrix& Matrix, float& fX, float& fY, float& fZ ) = 0;
};

#endif
