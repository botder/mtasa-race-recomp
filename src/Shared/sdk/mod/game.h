/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods
*  FILE:        sdk/mod/game.h
*  PURPOSE:     game_sa.dll interfaces as the mods use them
*
*****************************************************************************/

// The offsets come from the calls in the shipped files. "Unknown" entries only keep the vtable layout.

#ifndef __MOD_SDK_GAME_H
#define __MOD_SDK_GAME_H

#include "../CMatrix.h"

class C3DMarker;
class C3DMarkers;
class CAudio;
class CCam;
class CCamera;
class CCheckpoint;
class CCheckpoints;
class CClock;
class CColPoint;
class CCoronas;
class CEntity;
class CEntryInfoNodePool;
class CGame;
class CHud;
class CMarker;
class CModelInfo;
class CNodeAddress;
class CObject;
class CPathFind;
class CPed;
class CPedIntelligence;
class CPhysical;
class CPlayerInfo;
class CPlayerPed;
class CPools;
class CPtrNodeDoubleLinkPool;
class CPtrNodeSingleLinkPool;
class CRadar;
class CRegisteredCorona;
class CStats;
class CTask;
class CTaskComplexWander;
class CTaskManager;
class CVehicle;
class CWanted;
class CWeather;
class CWorld;

struct CBoundingBox
{
    CVector vecBoundMin;
    CVector vecBoundMax;
    CVector vecBoundOffset;
    float   fRadius;
};

class CEntity
{
public:
    virtual void SetPosition ( CVector* vecPosition ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Teleport ( float fX, float fY, float fZ ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void SetupLighting ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void SetOrientation ( float fX, float fY, float fZ ) = 0;
    virtual void FixBoatOrientation ( void ) = 0;
    virtual CVector* GetPosition ( void ) = 0;
    virtual CMatrix* GetMatrix ( CMatrix* pMatrix ) = 0;
    virtual void SetMatrix ( CMatrix* pMatrix ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual void Unknown30 ( void ) = 0;
    virtual float GetDistanceFromCentreOfMassToBaseOfModel ( void ) = 0;
    virtual void Unknown38 ( void ) = 0;
    virtual void Unknown3C ( void ) = 0;
    virtual void Unknown40 ( void ) = 0;
    virtual void SetRoll ( CVector* vecRoll ) = 0;
    virtual void SetDirection ( CVector* vecDirection ) = 0;
    virtual void SetWas ( CVector* vecWas ) = 0;
    virtual bool IsVisible ( void ) = 0;
    virtual void SetVisible ( bool bVisible ) = 0;
    virtual void Unknown58 ( void ) = 0;
    virtual void SetUsesCollision ( BOOL bUsesCollision ) = 0;
};

class CPhysical : public CEntity
{
public:
    virtual void Unknown60 ( void ) = 0;
    virtual void Unknown64 ( void ) = 0;
    virtual void Unknown68 ( void ) = 0;
    virtual void Unknown6C ( void ) = 0;
    virtual void Unknown70 ( void ) = 0;
    virtual CVector* GetMoveSpeed ( CVector* vecMoveSpeed ) = 0;
    virtual CVector* GetTurnSpeed ( CVector* vecTurnSpeed ) = 0;
    virtual void SetMoveSpeed ( CVector* vecMoveSpeed ) = 0;
    virtual void SetTurnSpeed ( CVector* vecTurnSpeed ) = 0;
    virtual void ProcessCollision ( void ) = 0;
};

class CObject : public CPhysical
{
public:
    virtual void Unknown88 ( void ) = 0;
    virtual void SetScale ( float fScale ) = 0;
};

class CVehicle : public CPhysical
{
public:
    virtual CPed* GetDriver ( void ) = 0;
    virtual void Unknown8C ( void ) = 0;
    virtual void Unknown90 ( void ) = 0;
    virtual void Unknown94 ( void ) = 0;
    virtual void AddVehicleUpgrade ( DWORD dwModelID ) = 0;
    virtual void Unknown9C ( void ) = 0;
    virtual void UnknownA0 ( void ) = 0;
    virtual void UnknownA4 ( void ) = 0;
    virtual void UnknownA8 ( void ) = 0;
    virtual void UnknownAC ( void ) = 0;
    virtual void UnknownB0 ( void ) = 0;
    virtual void UnknownB4 ( void ) = 0;
    virtual void UnknownB8 ( void ) = 0;
    virtual float GetSteerAngle ( void ) = 0;
    virtual void UnknownC0 ( void ) = 0;
    virtual void UnknownC4 ( void ) = 0;
    virtual void UnknownC8 ( void ) = 0;
    virtual void UnknownCC ( void ) = 0;
    virtual void UnknownD0 ( void ) = 0;
    virtual void UnknownD4 ( void ) = 0;
    virtual void UnknownD8 ( void ) = 0;
    virtual void UnknownDC ( void ) = 0;
    virtual bool IsEngineBroken ( void ) = 0;
    virtual void UnknownE4 ( void ) = 0;
    virtual bool IsScriptLocked ( void ) = 0;
    virtual void SetScriptLocked ( bool bLocked ) = 0;
    virtual void UnknownF0 ( void ) = 0;
    virtual void PlaceBikeOnRoadProperly ( void ) = 0;
    virtual void PlaceAutomobileOnRoadProperly ( void ) = 0;
    virtual void SetColor ( char color1, char color2, char color3, char color4 ) = 0;
    virtual void GetColor ( char* color1, char* color2, char* color3, char* color4 ) = 0;
    virtual void Fix ( void ) = 0;
    virtual BOOL IsSirenOrAlarmActive ( void ) = 0;
    virtual void SetSirenOrAlarmActive ( BOOL bActive ) = 0;
    virtual DWORD* GetMemoryValue ( DWORD dwOffset ) = 0;
    virtual void Unknown114 ( void ) = 0;
    virtual void Unknown118 ( void ) = 0;
    virtual void Unknown11C ( void ) = 0;
    virtual void Unknown120 ( void ) = 0;
    virtual bool GetCanBeTargettedByHeatSeekingMissiles ( void ) = 0;
    virtual void Unknown128 ( void ) = 0;
    virtual void Unknown12C ( void ) = 0;
    virtual void Unknown130 ( void ) = 0;
    virtual void Unknown134 ( void ) = 0;
    virtual void Unknown138 ( void ) = 0;
    virtual void Unknown13C ( void ) = 0;
    virtual void Unknown140 ( void ) = 0;
    virtual bool GetCanShootPetrolTank ( void ) = 0;
    virtual void Unknown148 ( void ) = 0;
    virtual void Unknown14C ( void ) = 0;
    virtual void Unknown150 ( void ) = 0;
    virtual void Unknown154 ( void ) = 0;
    virtual void Unknown158 ( void ) = 0;
    virtual unsigned short GetAdjustablePropertyValue ( void ) = 0;
    virtual void Unknown160 ( void ) = 0;
    virtual void Unknown164 ( void ) = 0;
    virtual void Unknown168 ( void ) = 0;
    virtual void SetCanBeTargettedByHeatSeekingMissiles ( bool bEnabled ) = 0;
    virtual void SetCanShootPetrolTank ( bool bCanShoot ) = 0;
    virtual void Unknown174 ( void ) = 0;
    virtual void Unknown178 ( void ) = 0;
    virtual void Unknown17C ( void ) = 0;
    virtual void Unknown180 ( void ) = 0;
    virtual void Unknown184 ( void ) = 0;
    virtual void Unknown188 ( void ) = 0;
    virtual void Unknown18C ( void ) = 0;
    virtual void SetAdjustablePropertyValue ( unsigned short usValue ) = 0;
    virtual void SetHelicopterRotorSpeed ( float fSpeed ) = 0;
    virtual float GetHealth ( void ) = 0;
    virtual void SetHealth ( float fHealth ) = 0;
    virtual void SetLandingGearDown ( bool bLandingGearDown ) = 0;
    virtual void Unknown1A4 ( void ) = 0;
    virtual bool IsLandingGearDown ( void ) = 0;
    virtual void Unknown1AC ( void ) = 0;
    virtual void GetTurretRotation ( float* fHorizontal, float* fVertical ) = 0;
    virtual void SetTurretRotation ( float fHorizontal, float fVertical ) = 0;
};

class CTask
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual int GetTaskType ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual bool MakeAbortable ( CPed* pPed, int iPriority, void* pEvent ) = 0;
    virtual const char* GetTaskName ( void ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual void Unknown28 ( void ) = 0;
    virtual void Destroy ( void ) = 0;
    virtual void Unknown30 ( void ) = 0;
    virtual bool ProcessPed ( CPed* pPed ) = 0;
    virtual void Unknown38 ( void ) = 0;
    virtual void SetIsWarpingPedIntoCar ( void ) = 0;
    virtual void SetIsWarpingPedOutOfCar ( void ) = 0;
};

class CTaskComplexWander
{
public:
    virtual CNodeAddress* GetNextNode ( void ) = 0;
    virtual CNodeAddress* GetLastNode ( void ) = 0;
    virtual int GetWanderType ( void ) = 0;
};

class CTaskManager
{
public:
    virtual CTask* GetTask ( int iTaskPriority ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual CTask* GetTaskSecondary ( int iType ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual CTask* CreateTaskSimpleCarSetPedInAsDriver ( CVehicle* pVehicle ) = 0;
    virtual CTask* CreateTaskSimpleCarSetPedInAsPassenger ( CVehicle* pVehicle, int iTargetDoor ) = 0;
    virtual CTask* CreateTaskSimpleCarSetPedOut ( CVehicle* pVehicle, int iTargetDoor, bool bSwitchOffEngine ) = 0;
};

class CPedIntelligence
{
public:
    virtual CTaskManager* GetTaskManager ( void ) = 0;
};

class CPed : public CPhysical
{
public:
    virtual void Unknown88 ( void ) = 0;
    virtual void Unknown8C ( void ) = 0;
    virtual void Unknown90 ( void ) = 0;
    virtual CVehicle* GetVehicle ( void ) = 0;
    virtual void Respawn ( CVector* vecPosition ) = 0;
    virtual float GetHealth ( void ) = 0;
    virtual void SetHealth ( float fHealth ) = 0;
    virtual void UnknownA4 ( void ) = 0;
    virtual void UnknownA8 ( void ) = 0;
    virtual void UnknownAC ( void ) = 0;
    virtual void SetIsStanding ( bool bStanding ) = 0;
    virtual void UnknownB4 ( void ) = 0;
    virtual CPedIntelligence* GetPedIntelligence ( void ) = 0;
    virtual DWORD* GetMemoryValue ( DWORD dwOffset ) = 0;
    virtual void UnknownC0 ( void ) = 0;
    virtual void UnknownC4 ( void ) = 0;
    virtual void UnknownC8 ( void ) = 0;
    virtual void UnknownCC ( void ) = 0;
    virtual void UnknownD0 ( void ) = 0;
    virtual void UnknownD4 ( void ) = 0;
    virtual void UnknownD8 ( void ) = 0;
    virtual void UnknownDC ( void ) = 0;
    virtual void UnknownE0 ( void ) = 0;
    virtual void UnknownE4 ( void ) = 0;
    virtual void SetCantBeKnockedOffBike ( int iCantBeKnockedOffBike ) = 0;
};

class CPlayerPed : public CPed
{
public:
};

class CEntryInfoNodePool
{
public:
    virtual int GetNumberOfUsedSpaces ( void ) = 0;
};

class CPtrNodeSingleLinkPool
{
public:
    virtual int GetNumberOfUsedSpaces ( void ) = 0;
};

class CPtrNodeDoubleLinkPool
{
public:
    virtual int GetNumberOfUsedSpaces ( void ) = 0;
};

class CPools
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual CObject* AddObject ( DWORD dwModelID ) = 0;
    virtual void RemoveObject ( CObject* pObject ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual void Unknown30 ( void ) = 0;
    virtual unsigned long GetObjectCount ( void ) = 0;
    virtual void Unknown38 ( void ) = 0;
    virtual CPlayerPed* GetPedFromRef ( DWORD dwRef ) = 0;
    virtual void Unknown40 ( void ) = 0;
    virtual void Unknown44 ( void ) = 0;
    virtual CVehicle* AddVehicle ( DWORD usModelID ) = 0;
    virtual CPlayerPed* AddPed ( DWORD dwModelID ) = 0;
    virtual void Unknown50 ( void ) = 0;
    virtual void Unknown54 ( void ) = 0;
    virtual void RemovePed ( CPed* pPed, bool bDelete ) = 0;
    virtual void RemoveVehicle ( CVehicle* pVehicle ) = 0;
    virtual CEntryInfoNodePool* GetEntryInfoNodePool ( void ) = 0;
    virtual CPtrNodeSingleLinkPool* GetPtrNodeSingleLinkPool ( void ) = 0;
    virtual CPtrNodeDoubleLinkPool* GetPtrNodeDoubleLinkPool ( void ) = 0;
};

class CMarker
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void SetColor ( DWORD dwColor ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Remove ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void SetPosition ( CVector* vecPosition ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual void Unknown28 ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual CVector* GetPosition ( void ) = 0;
};

class CRadar
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual CMarker* CreateMarker ( CVector* vecPosition ) = 0;
};

class CCheckpoint
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void SetColor ( DWORD dwColor ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual void SetRotateRate ( short RotateRate ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual void SetSize ( float fSize ) = 0;
    virtual void Unknown34 ( void ) = 0;
    virtual void Unknown38 ( void ) = 0;
    virtual void Remove ( void ) = 0;
};

class CCheckpoints
{
public:
    virtual CCheckpoint* CreateCheckpoint ( DWORD Identifier, DWORD dwType, CVector* vecPosition, CVector* vecPointDir, float fSize, float fPulseFraction, DWORD Color ) = 0;
};

class C3DMarker
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void SetColor ( DWORD dwColor ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual void SetSize ( float fSize ) = 0;
};

class C3DMarkers
{
public:
    virtual C3DMarker* CreateMarker ( DWORD Identifier, DWORD dwType, CVector* vecPosition, float fSize, float fPulseFraction ) = 0;
};

class CRegisteredCorona
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void SetPosition ( CVector* vecPosition ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void SetSize ( float fSize ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void SetRange ( float fRange ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void SetColor ( BYTE Red, BYTE Green, BYTE Blue, BYTE Alpha ) = 0;
    virtual void SetTexture ( int iTexture ) = 0;
};

class CHud
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Disable ( bool bDisabled ) = 0;
    virtual void DrawBarChart ( float fX, float fY, DWORD dwWidth, DWORD dwHeight, float fPercentage, DWORD dwForeColor, DWORD dwBorderColor ) = 0;
    virtual bool CalcScreenCoors ( CVector* vecPosition1, CVector* vecPosition2, float* fX, float* fY, bool bSetting1, bool bSetting2 ) = 0;
    virtual void Draw2DPolygon ( float fX1, float fY1, float fX2, float fY2, float fX3, float fY3, float fX4, float fY4, DWORD dwColor ) = 0;
    virtual void DisableAmmo ( bool bDisabled ) = 0;
    virtual void DisableWeaponIcon ( bool bDisabled ) = 0;
    virtual void DisableHealth ( bool bDisabled ) = 0;
    virtual void DisableBreath ( bool bDisabled ) = 0;
    virtual void DisableArmour ( bool bDisabled ) = 0;
    virtual void DisableVitalStats ( bool bDisabled ) = 0;
    virtual void DisableMoney ( bool bDisabled ) = 0;
    virtual void DisableVehicleName ( bool bDisabled ) = 0;
    virtual void DisableHelpText ( bool bDisabled ) = 0;
};

class CColPoint
{
public:
    virtual CVector* GetPosition ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual void Unknown28 ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual void Unknown30 ( void ) = 0;
    virtual void Unknown34 ( void ) = 0;
    virtual void Unknown38 ( void ) = 0;
    virtual void Unknown3C ( void ) = 0;
    virtual void Unknown40 ( void ) = 0;
    virtual void Unknown44 ( void ) = 0;
    virtual void Destroy ( void ) = 0;
};

class CWorld
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual bool ProcessLineOfSight ( CVector* vecStart, CVector* vecEnd, CColPoint** colCollision, CEntity** CollisionEntity, bool bCheckBuildings, bool bCheckVehicles, bool bCheckPeds, bool bCheckObjects, bool bCheckDummies, bool bSeeThroughStuff, bool bIgnoreSomeObjectsForCamera, bool bShootThroughStuff ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void IgnoreEntity ( CEntity* pEntity ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual float FindGroundZFor3DPosition ( CVector* vecPosition ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual bool GetWaterLevel ( CVector* vecPosition, float* fWaterLevelZ, bool bUnknown, CVector* vecUnknown ) = 0;
    virtual bool TestLineAgainstWater ( CVector* vecStart, CVector* vecEnd, CVector* vecCollision ) = 0;
    virtual bool IsLineOfSightClear ( CVector* vecStart, CVector* vecEnd, bool b1, bool b2, bool b3, bool b4, bool b5, bool b6, bool b7 ) = 0;
};

class CCam
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual CVector* GetSource ( void ) = 0;
    virtual CVector* GetFront ( void ) = 0;
};

class CCamera
{
public:
    virtual void TakeControl ( CEntity* pEntity, int CamMode, int CamSwitchStyle ) = 0;
    virtual void TakeControl ( CVector* vecPosition, int CamSwitchStyle ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void RestoreWithJumpCut ( void ) = 0;
    virtual CMatrix* GetMatrix ( CMatrix* pMatrix ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void Unknown1C ( void ) = 0;
    virtual BYTE GetActiveCam ( void ) = 0;
    virtual CCam* GetCam ( BYTE bCameraID ) = 0;
    virtual void Unknown28 ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual void Unknown30 ( void ) = 0;
    virtual void Unknown34 ( void ) = 0;
    virtual void Unknown38 ( void ) = 0;
    virtual void Unknown3C ( void ) = 0;
    virtual void Unknown40 ( void ) = 0;
    virtual void Unknown44 ( void ) = 0;
    virtual void Unknown48 ( void ) = 0;
    virtual void Fade ( float fFadeOutTime, int iOutOrIn ) = 0;
};

class CModelInfo
{
public:
    virtual BOOL IsBoat ( void ) = 0;
    virtual BOOL IsCar ( void ) = 0;
    virtual BOOL IsTrain ( void ) = 0;
    virtual BOOL IsHeli ( void ) = 0;
    virtual BOOL IsPlane ( void ) = 0;
    virtual BOOL IsBike ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual BOOL IsMonsterTruck ( void ) = 0;
    virtual BOOL IsQuadBike ( void ) = 0;
    virtual BOOL IsBmx ( void ) = 0;
    virtual BOOL IsTrailer ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual char* GetNameIfVehicle ( void ) = 0;
    virtual void Request ( BOOL bAndLoad, BOOL bWaitForLoad ) = 0;
    virtual void Unknown38 ( void ) = 0;
    virtual void Unknown3C ( void ) = 0;
    virtual void Unknown40 ( void ) = 0;
    virtual BOOL IsLoaded ( void ) = 0;
    virtual void Unknown48 ( void ) = 0;
    virtual CBoundingBox* GetBoundingBox ( void ) = 0;
    virtual bool IsValid ( void ) = 0;
    virtual void AddRef ( void ) = 0;
    virtual void RemoveRef ( void ) = 0;
};

class CWanted
{
public:
    virtual void SetMaximumWantedLevel ( DWORD dwWantedLevel ) = 0;
    virtual void SetWantedLevel ( DWORD dwWantedLevel ) = 0;
};

class CPlayerInfo
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual CWanted* GetWanted ( void ) = 0;
};

struct CControllerState
{
    CControllerState ( void ) { memset ( this, 0, sizeof ( CControllerState ) ); }
    void Clear ( void ) { memset ( this, 0, sizeof ( CControllerState ) ); }

    signed short LeftStickX;
    signed short LeftStickY;
    signed short RightStickX;
    signed short RightStickY;
    signed short LeftShoulder1;
    signed short LeftShoulder2;
    signed short RightShoulder1;
    signed short RightShoulder2;
    signed short DPadUp;
    signed short DPadDown;
    signed short DPadLeft;
    signed short DPadRight;
    signed short Start;
    signed short Select;
    signed short ButtonSquare;
    signed short ButtonTriangle;
    signed short ButtonCross;
    signed short ButtonCircle;
    signed short ShockButtonL;
    signed short ShockButtonR;
    signed short m_bChatIndicated;
    signed short m_bPedWalk;
    signed short m_bVehicleMouseLook;
    signed short m_bRadioTrackSkip;
};

class CAudio
{
public:
    virtual void PlayFrontEndSound ( DWORD dwSound ) = 0;
    virtual void PlayBeatTrack ( short iTrack ) = 0;
};

class CWeather
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Set ( int iOldWeather, int iNewWeather ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void ForceWeatherNow ( unsigned long ulWeather ) = 0;
};

class CCoronas
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual CRegisteredCorona* CreateCorona ( DWORD Identifier, CVector* position ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void DisableSunAndMoon ( bool bDisabled ) = 0;
};

class CClock
{
public:
    virtual void Set ( BYTE bHour, BYTE bMinute ) = 0;
};

class CStats
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void SetStatValue ( unsigned short usStat, float fAmount ) = 0;
};

class CPad
{
public:
    virtual void GetCurrentControllerState ( CControllerState* pState ) = 0;
    virtual void GetLastControllerState ( CControllerState* pState ) = 0;
    virtual void SetCurrentControllerState ( CControllerState* pState ) = 0;
    virtual void SetLastControllerState ( CControllerState* pState ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual void Unknown14 ( void ) = 0;
    virtual void Unknown18 ( void ) = 0;
    virtual void Disable ( bool bDisabled ) = 0;
    virtual void Clear ( void ) = 0;
};

class CPathFind
{
public:
    virtual void Unknown00 ( void ) = 0;
    virtual void Unknown04 ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual void Unknown0C ( void ) = 0;
    virtual void SwitchRoadsOffInArea ( CVector* vecMin, CVector* vecMax, bool bEnable ) = 0;
    virtual void SwitchPedRoadsOffInArea ( CVector* vecMin, CVector* vecMax, bool bEnable ) = 0;
    virtual void SetPedDensity ( float fPedDensity ) = 0;
    virtual void SetVehicleDensity ( float fVehicleDensity ) = 0;
};

class CUnknown6C
{
public:
    virtual bool IsEnabled ( void ) = 0;
    virtual void SetEnabled ( bool bEnabled ) = 0;
};

class CGame
{
public:
    virtual CPools* GetPools ( void ) = 0;
    virtual CPlayerInfo* GetPlayerInfo ( void ) = 0;
    virtual void Unknown08 ( void ) = 0;
    virtual CRadar* GetRadar ( void ) = 0;
    virtual void Unknown10 ( void ) = 0;
    virtual CClock* GetClock ( void ) = 0;
    virtual CCheckpoints* GetCheckpoints ( void ) = 0;
    virtual CCoronas* GetCoronas ( void ) = 0;
    virtual void Unknown20 ( void ) = 0;
    virtual void Unknown24 ( void ) = 0;
    virtual void Unknown28 ( void ) = 0;
    virtual void Unknown2C ( void ) = 0;
    virtual CHud* GetHud ( void ) = 0;
    virtual CWeather* GetWeather ( void ) = 0;
    virtual CWorld* GetWorld ( void ) = 0;
    virtual CCamera* GetCamera ( void ) = 0;
    virtual void Unknown40 ( void ) = 0;
    virtual C3DMarkers* Get3DMarkers ( void ) = 0;
    virtual CPad* GetPad ( void ) = 0;
    virtual void Unknown4C ( void ) = 0;
    virtual CAudio* GetAudio ( void ) = 0;
    virtual void Unknown54 ( void ) = 0;
    virtual void Unknown58 ( void ) = 0;
    virtual CStats* GetStats ( void ) = 0;
    virtual void Unknown60 ( void ) = 0;
    virtual CPathFind* GetPathFind ( void ) = 0;
    virtual void Unknown68 ( void ) = 0;
    virtual CUnknown6C* GetUnknown6C ( void ) = 0;
    virtual void Unknown70 ( void ) = 0;
    virtual void Unknown74 ( void ) = 0;
    virtual CModelInfo* GetModelInfo ( DWORD dwModelID ) = 0;
    virtual void Unknown7C ( void ) = 0;
    virtual void Unknown80 ( void ) = 0;
    virtual void Unknown84 ( void ) = 0;
    virtual void StartGame ( void ) = 0;
    virtual void Unknown8C ( void ) = 0;
    virtual int GetSystemState ( void ) = 0;
    virtual void Pause ( bool bPaused ) = 0;
    virtual void Unknown98 ( void ) = 0;
    virtual bool HasFocus ( void ) = 0;
    virtual void UnknownA0 ( bool bUnknown ) = 0;
    virtual void SetRenderHook ( void (*pfnHook) ( void ) ) = 0;
    virtual void TakeScreenshot ( char* szFileName ) = 0;
    virtual DWORD* GetMemoryValue ( DWORD dwAddress ) = 0;
    virtual void UnknownB0 ( void ) = 0;
    virtual float GetUnknownB4 ( void ) = 0;
    virtual void UnknownB8 ( void ) = 0;
    virtual void UnknownBC ( void ) = 0;
    virtual void UnknownC0 ( void ) = 0;
    virtual void UnknownC4 ( void ) = 0;
    virtual void UnknownC8 ( void ) = 0;
    virtual void InitLocalPlayer ( void ) = 0;
    virtual BYTE GetGameVersion ( void ) = 0;
};

#endif
