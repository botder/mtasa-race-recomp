/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto: San Andreas (Race), reconstruction
*  FILE:        multiplayer_sa/sdk/game/Game.h
*  PURPOSE:     The parts of the game_sa interface that this module uses
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __MULTIPLAYER_GAME_INTERFACE
#define __MULTIPLAYER_GAME_INTERFACE

#include <windows.h>
#include <CMatrix.h>

// The complete interfaces are part of src/game_sa. Only the methods that are called here have
// their names, the others only keep the place in the virtual function table.

class CPed;
class CVehicle;
class CVehicleSAInterface;

#define FADE_OUT 0

enum eExplosionType
{
    EXP_TYPE_GRENADE,
    EXP_TYPE_MOLOTOV,
    EXP_TYPE_ROCKET,
    EXP_TYPE_ROCKET_WEAK,
    EXP_TYPE_CAR,
    EXP_TYPE_CAR_QUICK,
    EXP_TYPE_BOAT,
    EXP_TYPE_HELI,
    EXP_TYPE_MINE,
    EXP_TYPE_OBJECT,
    EXP_TYPE_TANK_GRENADE,
    EXP_TYPE_SMALL,
    EXP_TYPE_TINY,
};

class CControllerState
{
public:
    signed short    LeftStickX, LeftStickY, RightStickX, RightStickY;
    signed short    LeftShoulder1, LeftShoulder2, RightShoulder1, RightShoulder2;
    signed short    DPadUp, DPadDown, DPadLeft, DPadRight;
    signed short    Start, Select;
    signed short    ButtonSquare, ButtonTriangle, ButtonCross, ButtonCircle;
    signed short    ShockButtonL, ShockButtonR;
    signed short    m_bChatIndicated, m_bPedWalk, m_bVehicleMouseLook, m_bRadioTrackSkip;

    CControllerState ( void )
    {
        memset ( this, 0, sizeof ( CControllerState ) );
    }
};

class CPadSAInterface
{
public:
    CControllerState    NewState;
    CControllerState    OldState;
    signed short        SteeringLeftRightBuffer [10];
    signed long         DrunkDrivingBufferUsed;
    CControllerState    PCTempKeyState;
    CControllerState    PCTempJoyState;
    CControllerState    PCTempMouseState;
    BYTE                Remaining [44];
};

class CPad
{
public:
    virtual CControllerState*   GetCurrentControllerState   ( CControllerState* ControllerState ) = 0;
    virtual CControllerState*   GetLastControllerState      ( CControllerState* ControllerState ) = 0;
    virtual VOID                SetCurrentControllerState   ( CControllerState* ControllerState ) = 0;
    virtual VOID                SetLastControllerState      ( CControllerState* ControllerState ) = 0;
    virtual VOID                Restore                     ( ) = 0;
    virtual VOID                Store                       ( ) = 0;
};

class CPadSA : public CPad
{
private:
    CPadSAInterface*            internalInterface;

public:
    CPadSAInterface*            GetInterface                ( ) { return this->internalInterface; };
};

class CEntitySAInterface
{
};

class CPedSAInterface : public CEntitySAInterface
{
};

class CEntity
{
public:
    virtual void    Unknown00 ( void ) = 0;
    virtual void    Unknown04 ( void ) = 0;
    virtual void    Unknown08 ( void ) = 0;
    virtual void    Unknown0C ( void ) = 0;
    virtual void    Unknown10 ( void ) = 0;
    virtual void    Unknown14 ( void ) = 0;
    virtual void    Unknown18 ( void ) = 0;
    virtual void    Unknown1C ( void ) = 0;
    virtual void    Unknown20 ( void ) = 0;
    virtual void    Unknown24 ( void ) = 0;
    virtual void    Unknown28 ( void ) = 0;
    virtual void    Unknown2C ( void ) = 0;
    virtual void    Unknown30 ( void ) = 0;
    virtual void    Unknown34 ( void ) = 0;
    virtual void    Unknown38 ( void ) = 0;
    virtual void    Unknown3C ( void ) = 0;
    virtual void    Unknown40 ( void ) = 0;
    virtual void    Unknown44 ( void ) = 0;
    virtual void    Unknown48 ( void ) = 0;
    virtual void    Unknown4C ( void ) = 0;
    virtual void    Unknown50 ( void ) = 0;
    virtual void    Unknown54 ( void ) = 0;
    virtual void    Unknown58 ( void ) = 0;
    virtual void    Unknown5C ( void ) = 0;
    virtual void    Unknown60 ( void ) = 0;
    virtual void    Unknown64 ( void ) = 0;
    virtual void    Unknown68 ( void ) = 0;
    virtual void    Unknown6C ( void ) = 0;
    virtual void    Unknown70 ( void ) = 0;
};

class CPhysical : public CEntity
{
public:
    virtual void    Unknown74 ( void ) = 0;
    virtual void    Unknown78 ( void ) = 0;
    virtual void    Unknown7C ( void ) = 0;
    virtual void    Unknown80 ( void ) = 0;
    virtual void    Unknown84 ( void ) = 0;
};

class CPed : public CPhysical
{
};

class CPlayerPed : public CPed
{
};

class CCivilianPed : public CPed
{
};

class CVehicle : public CPhysical
{
public:
    virtual CPed*   GetDriver ( void ) = 0;
};

class CEntitySA : public CEntity
{
protected:
    CEntitySAInterface*         m_pInterface;

public:
    inline CEntitySAInterface*  GetInterface ( ) { return m_pInterface; };
};

class CPhysicalSA : public CPhysical, public CEntitySA
{
};

class CPedSA : public CPed, public CPhysicalSA
{
};

class CCivilianPedSA : public CCivilianPed, public CPedSA
{
};

class CPools
{
public:
    virtual CVehicle*   GetVehicle          ( DWORD ID ) = 0;
    virtual CVehicle*   GetVehicle          ( CVehicleSAInterface* VehicleInterface ) = 0;
    virtual void        Unknown08           ( void ) = 0;
    virtual void        Unknown0C           ( void ) = 0;
    virtual void        Unknown10           ( void ) = 0;
    virtual void        Unknown14           ( void ) = 0;
    virtual void        Unknown18           ( void ) = 0;
    virtual void        Unknown1C           ( void ) = 0;
    virtual void        Unknown20           ( void ) = 0;
    virtual void        Unknown24           ( void ) = 0;
    virtual void        Unknown28           ( void ) = 0;
    virtual void        Unknown2C           ( void ) = 0;
    virtual void        Unknown30           ( void ) = 0;
    virtual void        Unknown34           ( void ) = 0;
    virtual CPed*       GetPed              ( DWORD* pedInterface ) = 0;
    virtual CPed*       GetPedFromRef       ( DWORD ID ) = 0;
    virtual void        Unknown40           ( void ) = 0;
    virtual void        Unknown44           ( void ) = 0;
    virtual void        Unknown48           ( void ) = 0;
    virtual void        Unknown4C           ( void ) = 0;
    virtual CPed*       CreateCivilianPed   ( DWORD* pedInterface ) = 0;
    virtual VOID        RemovePed           ( CPed* ped, bool bDelete = true ) = 0;
    virtual VOID        RemovePed           ( DWORD ID ) = 0;
};

class CPlayerInfo
{
public:
    virtual void        SetClothesTextureAndModel   ( const char* szTexture, const char* szModel, int iType ) = 0;
    virtual void        RebuildPlayer               ( void ) = 0;
};

class CHud
{
public:
    virtual void        Unknown00       ( void ) = 0;
    virtual void        Unknown04       ( void ) = 0;
    virtual void        Unknown08       ( void ) = 0;
    virtual void        Unknown0C       ( void ) = 0;
    virtual void        Unknown10       ( void ) = 0;
    virtual void        Unknown14       ( void ) = 0;
    virtual void        Unknown18       ( void ) = 0;
    virtual void        Unknown1C       ( void ) = 0;
    virtual void        Unknown20       ( void ) = 0;
    virtual void        Unknown24       ( void ) = 0;
    virtual void        Unknown28       ( void ) = 0;
    virtual void        Unknown2C       ( void ) = 0;
    virtual void        Unknown30       ( void ) = 0;
    virtual void        Unknown34       ( void ) = 0;
    virtual void        Unknown38       ( void ) = 0;
    virtual void        DisableAreaName ( bool bDisabled ) = 0;
};

class CCamera
{
public:
    virtual void        Unknown00       ( void ) = 0;
    virtual void        Unknown04       ( void ) = 0;
    virtual void        Unknown08       ( void ) = 0;
    virtual void        Unknown0C       ( void ) = 0;
    virtual void        Unknown10       ( void ) = 0;
    virtual void        Unknown14       ( void ) = 0;
    virtual void        Unknown18       ( void ) = 0;
    virtual void        Unknown1C       ( void ) = 0;
    virtual void        Unknown20       ( void ) = 0;
    virtual void        Unknown24       ( void ) = 0;
    virtual void        Unknown28       ( void ) = 0;
    virtual void        Unknown2C       ( void ) = 0;
    virtual void        Unknown30       ( void ) = 0;
    virtual void        Unknown34       ( void ) = 0;
    virtual void        Unknown38       ( void ) = 0;
    virtual void        Unknown3C       ( void ) = 0;
    virtual void        Unknown40       ( void ) = 0;
    virtual void        Unknown44       ( void ) = 0;
    virtual void        Unknown48       ( void ) = 0;
    virtual void        Fade            ( float fFadeOutTime, int iOutOrIn ) = 0;
    virtual void        SetFadeColor    ( unsigned char ucRed, unsigned char ucGreen, unsigned char ucBlue ) = 0;
};

class CGame
{
public:
    virtual CPools*         GetPools        ( ) = 0;
    virtual CPlayerInfo*    GetPlayerInfo   ( ) = 0;
    virtual void            Unknown08       ( void ) = 0;
    virtual void            Unknown0C       ( void ) = 0;
    virtual void            Unknown10       ( void ) = 0;
    virtual void            Unknown14       ( void ) = 0;
    virtual void            Unknown18       ( void ) = 0;
    virtual void            Unknown1C       ( void ) = 0;
    virtual void            Unknown20       ( void ) = 0;
    virtual void            Unknown24       ( void ) = 0;
    virtual void            Unknown28       ( void ) = 0;
    virtual void            Unknown2C       ( void ) = 0;
    virtual CHud*           GetHud          ( ) = 0;
    virtual void            Unknown34       ( void ) = 0;
    virtual void            Unknown38       ( void ) = 0;
    virtual CCamera*        GetCamera       ( ) = 0;
    virtual void            Unknown40       ( void ) = 0;
    virtual void            Unknown44       ( void ) = 0;
    virtual CPad*           GetPad          ( ) = 0;
};

struct sTaskName
{
    char        szName [100];
};

// Every file of the original that includes the task headers of game_sa has its own empty copy
// of this array, see src/game_sa.
static sTaskName TaskNames [2] = { { "" }, { "" } };

#endif
