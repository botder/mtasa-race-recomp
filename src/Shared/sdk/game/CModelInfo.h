/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		sdk/game/CModelInfo.h
*  PURPOSE:		Entity model info interface
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAME_MODELINFO
#define __CGAME_MODELINFO

#include "Common.h"
#include "RenderWare.h"
#include <CVector.h>

#include <windows.h>

class CBoundingBox
{
public:
	CVector vecBoundMin;
	CVector vecBoundMax;
	CVector vecBoundOffset;
	float	fRadius;
};

enum eVehicleUpgradePosn
{
    VEHICLE_UPGRADE_POSN_BONET = 0,
    VEHICLE_UPGRADE_POSN_VENT,
    VEHICLE_UPGRADE_POSN_SPOILER,
    VEHICLE_UPGRADE_POSN_SIDESKIRT,
    VEHICLE_UPGRADE_POSN_FRONT_BULLBARS,
    VEHICLE_UPGRADE_POSN_REAR_BULLBARS,
    VEHICLE_UPGRADE_POSN_HEADLIGHTS,
    VEHICLE_UPGRADE_POSN_ROOF,
    VEHICLE_UPGRADE_POSN_NITRO,
    VEHICLE_UPGRADE_POSN_HYDRAULICS,
    VEHICLE_UPGRADE_POSN_STEREO,
    VEHICLE_UPGRADE_POSN_UNKNOWN,
    VEHICLE_UPGRADE_POSN_WHEELS,
    VEHICLE_UPGRADE_POSN_EXHAUST,
    VEHICLE_UPGRADE_POSN_FRONT_BUMPER,
    VEHICLE_UPGRADE_POSN_REAR_BUMPER,
    VEHICLE_UPGRADE_POSN_MISC,
};

class CModelInfo
{
public:
	virtual BOOL			IsBoat ( )=0;
	virtual BOOL			IsCar ( )=0;
	virtual BOOL			IsTrain ( )=0;
	virtual BOOL			IsHeli ( )=0;
	virtual BOOL			IsPlane ( )=0;
	virtual BOOL			IsBike ( )=0;
	virtual BOOL			IsFakePlane ( )=0;
	virtual BOOL			IsMonsterTruck ( )=0;
	virtual BOOL			IsQuadBike ( )=0;
	virtual BOOL			IsBmx ( )=0;
	virtual BOOL			IsTrailer ( )=0;
	virtual BOOL			IsVehicle ( )=0;
	virtual char			* GetNameIfVehicle ( )=0;
	virtual VOID			Request ( BOOL bAndLoad = FALSE, BOOL bWaitForLoad = FALSE )=0;
	virtual VOID			Remove ( )=0;
	virtual VOID			LoadAllRequestedModels ( )=0;
	virtual BYTE			GetLevelFromPosition ( CVector * vecPosition )=0;
	virtual BOOL			IsLoaded ( )=0;
	virtual BYTE			GetFlags ( )=0;
	virtual CBoundingBox	* GetBoundingBox ( )=0;
	virtual bool			IsValid ( )=0;
	virtual void			AddRef ( void )=0;
	virtual void			RemoveRef ( )=0;
	virtual float			GetDistanceFromCentreOfMassToBaseOfModel ( )=0;
};

#endif