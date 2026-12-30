/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CVehicleSA.cpp
*  PURPOSE:     Vehicle base entity
*  DEVELOPERS:  Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Jax <>
*               Stanislav Bobrov <lil_toady@hotmail.com>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

/**
 *\todo ASAP: Remove all the VC specific (SCM) function calls propperly
 */
// DESTRUCTOR
CVehicleSA::~CVehicleSA()
{
	DEBUG_TRACE("CVehicleSA::~CVehicleSA()");
	if(!this->BeingDeleted)
	{
		if ( (DWORD)this->GetInterface()->vtbl != VTBL_CPlaceable )
		{
			if ( this->damageManager )
				delete this->damageManager;

			CWorldSA * world = (CWorldSA *)pGame->GetWorld();
			world->Remove(this->GetInterface());

			DWORD dwThis = (DWORD)this->GetInterface();
			DWORD dwFunc = this->GetInterface()->vtbl->SCALAR_DELETING_DESTRUCTOR; // we use the vtbl so we can be vehicle type independent
			_asm	
			{
				mov		ecx, dwThis
				push	1			//delete too
				call	dwFunc
			}
		}

		this->BeingDeleted = true;
		((CPoolsSA *)pGame->GetPools())->RemoveVehicle((CVehicle *)this);
	}
}

bool CVehicleSA::CanPedEnterCar ( void )
{
	DEBUG_TRACE("bool CVehicleSA::CanPedEnterCar ( void )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_CanPedEnterCar;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
		mov		bReturn, al
    }

	return bReturn;
}


bool CVehicleSA::CanPedJumpOutCar ( CPed* pPed )
{
	DEBUG_TRACE("bool CVehicleSA::CanPedJumpOutCar ( CPed* pPed )");
	DWORD dwThis = (DWORD) m_pInterface;
	CPedSAInterface* pPedInt = ((CPedSA*) pPed)->GetPedInterface();
	DWORD dwFunc = FUNC_CVehicle_CanPedJumpOutCar;
	bool bReturn = false;

	_asm
	{
		mov     ecx, dwThis
		push    pPedInt
		call    dwFunc
		mov		bReturn, al
	}

	return bReturn;
}

void CVehicleSA::AddVehicleUpgrade ( DWORD dwModelID )
{	
	DEBUG_TRACE("void CVehicleSA::AddVehicleUpgrade ( DWORD dwModelID )");
	DWORD dwThis = (DWORD) m_pInterface;
	DWORD dwFunc = FUNC_CVehicle_AddVehicleUpgrade;
	_asm
	{
		mov     ecx, dwThis
		push    dwModelID
		call    dwFunc
	}
}

bool CVehicleSA::CanPedLeanOut ( CPed* pPed )
{
	DEBUG_TRACE("bool CVehicleSA::CanPedLeanOut ( CPed* pPed )");
	DWORD dwThis = (DWORD) m_pInterface;
	CPedSAInterface* pPedInt = ((CPedSA*) pPed)->GetPedInterface();
	DWORD dwFunc = FUNC_CVehicle_CanPedLeanOut;
	bool bReturn = false;

	_asm
	{
		mov     ecx, dwThis
		push    pPedInt
		call    dwFunc
		mov		bReturn, al
	}

	return bReturn;
}


bool CVehicleSA::CanPedStepOutCar ( bool bUnknown )
{
	DEBUG_TRACE("bool CVehicleSA::CanPedStepOutCar ( bool bUnknown )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwUnknown = (DWORD) bUnknown;
    DWORD dwFunc = FUNC_CVehicle_CanPedStepOutCar;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        push    dwUnknown
        call    dwFunc
        mov		bReturn, al
    }

	return bReturn;
}


bool CVehicleSA::CarHasRoof ( void )
{
	DEBUG_TRACE("bool CVehicleSA::CarHasRoof ( void )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_CarHasRoof;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
        mov		bReturn, al
    }

	return bReturn;
}


void CVehicleSA::ExtinguishCarFire ( void )
{
	DEBUG_TRACE("void CVehicleSA::ExtinguishCarFire ( void )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_ExtinguishCarFire;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
    }
}


DWORD CVehicleSA::GetBaseVehicleType ( void )
{
	DEBUG_TRACE("DWORD CVehicleSA::GetBaseVehicleType ( void )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_GetBaseVehicleType;
	DWORD dwReturn = 0;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
		mov		dwReturn, eax

    }

	return dwReturn;
}


void CVehicleSA::SetBodyDirtLevel ( float fDirtLevel )
{
	DEBUG_TRACE("void CVehicleSA::SetBodyDirtLevel ( float fDirtLevel )");
    GetVehicleInterface ()->nBodyDirtLevel = fDirtLevel;
}


float CVehicleSA::GetBodyDirtLevel ( void )
{
	DEBUG_TRACE("float CVehicleSA::GetBodyDirtLevel ( void )");
    return GetVehicleInterface ()->nBodyDirtLevel;
}


unsigned char CVehicleSA::GetCurrentGear ( void )
{
	DEBUG_TRACE("unsigned char CVehicleSA::GetCurrentGear ( void )");
    return GetVehicleInterface ()->m_nCurrentGear;
}


float CVehicleSA::GetGasPedal ( void )
{
	DEBUG_TRACE("float CVehicleSA::GetGasPedal ( void )");
    return GetVehicleInterface ()->m_fGasPedal;
}


float CVehicleSA::GetHeightAboveRoad ( void )
{
	DEBUG_TRACE("float CVehicleSA::GetHeightAboveRoad ( void )");
    DWORD dwThis = (DWORD) GetVehicleInterface ();
    DWORD dwFunc = FUNC_CVehicle_GetHeightAboveRoad;
    float fReturn;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
        fstp    fReturn
    }

	return fReturn;
}


float CVehicleSA::GetSteerAngle ( void )
{
	DEBUG_TRACE("float CVehicleSA::GetSteerAngle ( void )");
    return GetVehicleInterface ()->m_fSteerAngle;
}


bool CVehicleSA::GetTowBarPos ( CVector* pVector )
{
	DEBUG_TRACE("bool CVehicleSA::GetTowBarPos ( CVector* pVector )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_GetTowBarPos;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        push    0
        push    1
        push    pVector
        call    dwFunc
    	mov		bReturn, al
    }

	return bReturn;
}


bool CVehicleSA::GetTowHitchPos ( CVector* pVector )
{
	DEBUG_TRACE("bool CVehicleSA::GetTowHitchPos ( CVector* pVector )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_GetTowHitchPos;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        push    0
        push    1
        push    pVector
        call    dwFunc
		mov		bReturn, al
    }

	return bReturn;
}


bool CVehicleSA::IsOnItsSide ( void )
{
	DEBUG_TRACE("bool CVehicleSA::IsOnItsSide ( void )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_IsOnItsSide;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
		mov		bReturn, al
    }
	return bReturn;
}


bool CVehicleSA::IsLawEnforcementVehicle ( void )
{
	DEBUG_TRACE("bool CVehicleSA::IsLawEnforcementVehicle ( void )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_IsLawEnforcementVehicle;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
		mov		bReturn, al
    }
	return bReturn;
}


bool CVehicleSA::IsPassenger ( CPed* pPed )
{
	DEBUG_TRACE("bool CVehicleSA::IsPassenger ( CPed* pPed )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_IsPassenger;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        push    pPed
        call    dwFunc
		mov		bReturn, al
    }
	return bReturn;
}


bool CVehicleSA::IsSphereTouchingVehicle ( CVector * vecOrigin, float fRadius )
{
	DEBUG_TRACE("bool CVehicleSA::IsSphereTouchingVehicle ( CVector * vecOrigin, float fRadius )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_IsSphereTouchingVehicle;
	bool bReturn = false;

    _asm
    {
		push	eax

        mov     ecx, dwThis
		mov		eax, vecOrigin
		push	fRadius
        push    dword ptr [eax]
        push    dword ptr [eax + 4]
        push    dword ptr [eax + 8]
		call	dwFunc
		mov		bReturn, al
    }
	return bReturn;
}


bool CVehicleSA::IsUpsideDown ( void )
{
	DEBUG_TRACE("bool CVehicleSA::IsUpsideDown ( void )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_IsUpsideDown;
	bool bReturn = false;

    _asm
    {
        mov     ecx, dwThis
        call    dwFunc
		mov		bReturn, al
    }

	return bReturn;
}


void CVehicleSA::MakeDirty ( CColPoint* pPoint )
{
	DEBUG_TRACE("void CVehicleSA::MakeDirty ( CColPoint* pPoint )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwFunc = FUNC_CVehicle_MakeDirty;

    _asm
    {
        mov     ecx, dwThis
        push    pPoint
        call    dwFunc
    }
}


void CVehicleSA::SetEngineOn ( bool bEngineOn )
{
	DEBUG_TRACE("void CVehicleSA::SetEngineOn ( bool bEngineOn )");
    DWORD dwThis = (DWORD) m_pInterface;
    DWORD dwEngineOn = (DWORD) bEngineOn;
    DWORD dwFunc = FUNC_CVehicle_SetEngineOn;

    _asm
    {
        mov     ecx, dwThis
        push    dwEngineOn
        call    dwFunc
    }
}


CPed* CVehicleSA::GetDriver ( void )
{
	DEBUG_TRACE("CPed* CVehicleSA::GetDriver ( void )");
	CPoolsSA* pPools  = (CPoolsSA *)pGame->GetPools();

    CPedSAInterface* pDriver = GetVehicleInterface ()->pDriver;
	if ( pDriver )
		return pPools->GetPed( (DWORD*) pDriver );
	else
		return NULL;
}


BOOL CVehicleSA::IsBeingDriven()
{
	DEBUG_TRACE("BOOL CVehicleSA::IsBeingDriven()");
	CVehicleSAInterface * vehicle = (CVehicleSAInterface *)this->GetInterface();
	if ( *(DWORD *)(vehicle + 1120) )
		return TRUE;
	else
		return FALSE;
}


/**
 * \todo Implement for other vehicle types too and check
 */
VOID CVehicleSA::PlaceBikeOnRoadProperly()
{
	DEBUG_TRACE("VOID CVehicleSA::PlaceBikeOnRoadProperly()");
	DWORD dwFunc = FUNC_Bike_PlaceOnRoadProperly;
	DWORD dwBike = (DWORD)this->GetInterface();

	_asm
	{
		mov		ecx, dwBike
		call	dwFunc
	}
}

VOID CVehicleSA::PlaceAutomobileOnRoadProperly()
{
	DEBUG_TRACE("VOID CVehicleSA::PlaceAutomobileOnRoadProperly()");
	DWORD dwFunc = FUNC_Automobile_PlaceOnRoadProperly;
	DWORD dwAutomobile = (DWORD)this->GetInterface();

	_asm
	{
		mov		ecx, dwAutomobile
		call	dwFunc
	}
}

VOID CVehicleSA::SetColor ( char color1, char color2, char color3, char color4 )
{
	((CVehicleSAInterface *)(this->GetInterface()))->m_colour1 = color1;
	((CVehicleSAInterface *)(this->GetInterface()))->m_colour2 = color2;
	((CVehicleSAInterface *)(this->GetInterface()))->m_colour3 = color3;
	((CVehicleSAInterface *)(this->GetInterface()))->m_colour3 = color4;
}

VOID CVehicleSA::GetColor ( char * color1, char * color2, char * color3, char * color4 )
{
	*color1 = ((CVehicleSAInterface *)(this->GetInterface()))->m_colour1;
	*color2 = ((CVehicleSAInterface *)(this->GetInterface()))->m_colour2;
	*color3= ((CVehicleSAInterface *)(this->GetInterface()))->m_colour3;
	*color4 = ((CVehicleSAInterface *)(this->GetInterface()))->m_colour4;
}

// works with firetrucks & tanks
VOID CVehicleSA::GetTurretRotation ( float * fHorizontal, float * fVertical )
{
	DEBUG_TRACE("VOID * CVehicleSA::GetTurretRotation ( float * fHorizontal, float * fVertical )");
	// This is coded in asm because for some reason it was failing to compile
	// correctly with normal c++.
	DWORD vehicleInterface = (DWORD)this->GetInterface();
	float fHoriz = 0.0f;
	float fVert = 0.0f;
	_asm
	{
		mov		eax, vehicleInterface
		add		eax, 0x94C
		fld		[eax]
		fstp	fHoriz
		add		eax, 4
		fld		[eax]
		fstp	fVert
	}
	*fHorizontal = fHoriz;
	*fVertical = fVert;
}

VOID CVehicleSA::SetTurretRotation ( float fHorizontal, float fVertical )
{
	DEBUG_TRACE("VOID * CVehicleSA::SetTurretRotation ( float fHorizontal, float fVertical )");
	//*(float *)(this->GetInterface() + 2380) = fHorizontal;
	//*(float *)(this->GetInterface() + 2384) = fVertical;
	DWORD vehicleInterface = (DWORD)this->GetInterface();
	_asm
	{
		mov		eax, vehicleInterface
		add		eax, 0x94C
		fld		fHorizontal
		fstp	[eax]
		add		eax, 4
		fld		fVertical
		fstp	[eax]
	}
}

BOOL CVehicleSA::IsSirenOrAlarmActive ( )
{
    return ((CVehicleSAInterface *)this->GetInterface())->m_nVehicleFlags.bSirenOrAlarm;
}

VOID CVehicleSA::SetSirenOrAlarmActive ( BOOL bActive )
{
   ((CVehicleSAInterface *)this->GetInterface())->m_nVehicleFlags.bSirenOrAlarm = bActive;
}

DWORD * CVehicleSA::GetMemoryValue ( DWORD dwOffset )
{
    if ( dwOffset <= SIZEOF_CHELI )
        return (DWORD *)((DWORD)(this->GetInterface()) + dwOffset);
    else
        return NULL;
}

/*

BOOL CVehicleSA::isInRect(FLOAT fX1, FLOAT fY1, FLOAT fX2, FLOAT fY2, BOOL bShowHotspot)
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_IN_RECT_STILL,&this->internalID,&fX1,&fY1,&fX2,&fY2,&bShowHotspot);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isInCube(CVector * v3dCorner1, CVector * v3dCorner2, BOOL bShowHotspot)
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_IN_CUBE_STILL,&this->internalID,*v3dCorner1,*v3dCorner2,&bShowHotspot);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isNearPoint(FLOAT fX, FLOAT fY, FLOAT fRadiusX, FLOAT fRadiusY, BOOL bShowHotspot, BOOL bStill)
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_NEAR_POINT,&this->internalID,&fX,&fY,&fRadiusX,&fRadiusY,&bShowHotspot,&bStill);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isNearPoint3D(FLOAT fX, FLOAT fY, FLOAT fZ, FLOAT fRadiusX, FLOAT fRadiusY, FLOAT fRadiusZ, BOOL bShowHotspot, BOOL bStill)
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_NEAR_POINT_3D,&this->internalID,&fX,&fY,&fZ,&fRadiusX,&fRadiusY,&fRadiusZ,&bShowHotspot,&bStill);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isStopped()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_STOPPED,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isWrecked()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_WRECKED,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isOnLand()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_ON_LAND,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isCrushed()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_CRUSHED,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isOnRoof()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_FLIPPED,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isAirbourne()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_AIRBORNE,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isUpsidedown()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_UPSIDEDOWN,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isStuck()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_STUCK,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isSunk()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_HAS_CAR_SUNK,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isBoundingSphereVisible()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_BOUNDING_SPHERE_VISIBLE,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isDamaged()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_DAMAGED,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isBombActive()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_BOMB_STATUS,&this->internalID);
}

//-----------------------------------------------------------

BOOL CVehicleSA::isPassengerSeatFree()
{
	return (BOOL)CallScriptFunction(GTAVC_SCM_IS_CAR_PASSENGER_SEAT_FREE,&this->internalID);
}

//-----------------------------------------------------------

DWORD CVehicleSA::passengerCount()
{
	return ((CVehicleSAInterface *)this->GetInterface())->PassengerCount;
}

//-----------------------------------------------------------

DWORD CVehicleSA::maxPassengers()
{
	DWORD dwMaxPassengers = 0;
	CallScriptFunction(GTAVC_SCM_GET_CAR_MAX_PASSENGERS,&this->internalID, &dwMaxPassengers);
	return dwMaxPassengers;
}

//-----------------------------------------------------------

VOID CVehicleSA::setDensity(DWORD dwDensity)
{
	CallScriptFunction(GTAVC_SCM_SET_CAR_DENSITY,&this->internalID,&dwDensity);
}

//-----------------------------------------------------------

VOID CVehicleSA::makeHeavy(BOOL bHeavy)
{
	CallScriptFunction(GTAVC_SCM_MAKE_CAR_HEAVY,&this->internalID,&bHeavy);
}
*/
//-----------------------------------------------------------
/**
 * \todo Make a eDoorState enum
 */
/*
VOID CVehicleSA::setDoorsStatus(DWORD dwStatus)
{
	CallScriptFunction(GTAVC_SCM_SET_CAR_DOOR_STATUS,&this->internalID,&dwStatus);
}

//-----------------------------------------------------------

VOID CVehicleSA::setTaxiLight(BOOL bOn)
{
	CallScriptFunction(GTAVC_SCM_SET_CAR_TAXIAVAILABLE,&this->internalID,&bOn);
}

//-----------------------------------------------------------

VOID CVehicleSA::setSpeed(FLOAT fSpeed)
{
	CallScriptFunction(GTAVC_SCM_SET_CAR_SPEED,&this->internalID,&fSpeed);
}

//-----------------------------------------------------------

FLOAT CVehicleSA::getSpeed()
{
	FLOAT fReturn;
	CallScriptFunction(GTAVC_SCM_GET_CAR_SPEED,&this->internalID, &fReturn);
	return fReturn;
}

//-----------------------------------------------------------

VOID CVehicleSA::setSpeedInstantly(FLOAT fSpeed)
{
	CallScriptFunction(GTAVC_SCM_SET_CAR_SPEED_INSTANTLY,&this->internalID,&fSpeed);
}
//-----------------------------------------------------------

VOID CVehicleSA::setImmunities(BOOL bBullet, BOOL bFire, BOOL bExplosion, BOOL bDamage, BOOL bUnknown)
{
	CallScriptFunction(GTAVC_SCM_SET_CAR_IMMUNITIES,&this->internalID,&bBullet,&bFire,&bExplosion,&bDamage,&bUnknown);
}
*/

//-----------------------------------------------------------
FLOAT CVehicleSA::GetHealth()
{
	CVehicleSAInterface * vehicle = (CVehicleSAInterface *)this->GetInterface();
	return vehicle->m_nHealth;
}
//-----------------------------------------------------------
VOID CVehicleSA::SetHealth( FLOAT fHealth )
{
	CVehicleSAInterface * vehicle = (CVehicleSAInterface *)this->GetInterface();
	vehicle->m_nHealth = fHealth;
}

// SHould be plane funcs

void CVehicleSA::SetLandingGearDown ( bool bLandingGearDown )
{
	DWORD dwFunc = FUNC_CPlane__SetGearUp;
	if ( bLandingGearDown )
		dwFunc = FUNC_CPlane__SetGearDown;

	DWORD dwThis = (DWORD)this->GetInterface();
	_asm
	{
		mov		ecx, dwThis
		call	dwFunc
	}
}

float CVehicleSA::GetLandingGearPosition ( )
{
	DWORD dwThis = (DWORD)this->GetInterface();
	return *(float *)(dwThis + 2508);
}

void CVehicleSA::SetLandingGearPosition ( float fPosition )
{
	DWORD dwThis = (DWORD)this->GetInterface();
	*(float *)(dwThis + 2508) = fPosition;
}

bool CVehicleSA::IsLandingGearDown ( )
{
	DWORD dwThis = (DWORD)this->GetInterface();
	if ( *(float *)(dwThis + 2508) == 0.0f )
		return true;
	else
		return false;
}

void CVehicleSA::Fix ( void )
{
	DEBUG_TRACE("void CVehicleSA::Fix ( void )");
	DWORD dwThis = (DWORD)this->GetInterface();
	DWORD dwFunc;
	CModelInfo * pModelInfo = pGame->GetModelInfo ( GetModelIndex () );

	if ( pModelInfo )
	{
		if ( pModelInfo->IsCar () || pModelInfo->IsMonsterTruck () || pModelInfo->IsTrailer () )
			dwFunc = FUNC_CAutomobile__Fix;
		else if ( pModelInfo->IsPlane () )
			dwFunc = FUNC_CPlane__Fix;
		else if ( pModelInfo->IsHeli () )
			dwFunc = FUNC_CHeli__Fix;
		else if ( pModelInfo->IsBike () )
			dwFunc = FUNC_CBike_Fix;
		else
			return;

		_asm
		{
			mov		ecx, dwThis
			call	dwFunc
		}
	}
}

CDamageManager * CVehicleSA::GetDamageManager()
{
	DEBUG_TRACE("CDamageManager * CVehicleSA::GetDamageManager()");
	return this->damageManager;
}

void CVehicleSA::BlowUp ( CEntity* pCreator )
{
}


VOID CVehicleSA::FadeOut ( bool bFadeOut )
{
	CVehicleSAInterface * vehicle = (CVehicleSAInterface *)this->GetInterface();
    vehicle->bDistanceFade = bFadeOut;
	vehicle->m_nVehicleFlags.bFadeOut = bFadeOut;
}

bool CVehicleSA::IsFadingOut ( void )
{
	CVehicleSAInterface * vehicle = (CVehicleSAInterface *)this->GetInterface();
	return vehicle->m_nVehicleFlags.bFadeOut;
}


unsigned char CVehicleSA::GetNumberGettingIn ( void )
{
    return GetVehicleInterface ()->m_nNumGettingIn;
}


unsigned char CVehicleSA::GetPassengerCount ( void )
{
    return GetVehicleInterface ()->m_nNumPassengers;
}


unsigned char CVehicleSA::GetMaxPassengerCount ( void )
{
    return GetVehicleInterface ()->m_nMaxPassengers;
}

CVehicleSA::CVehicleSA( eVehicleTypes dwModelID )
{
	DEBUG_TRACE("CVehicleSA::CVehicleSA( eVehicleTypes dwModelID )");
	DWORD dwReturn = 0;
	DWORD dwFunc = FUNC_CCarCtrlCreateCarForScript;
	_asm
	{
		push	0
		push	0
		push	0
		push	0
		push	dwModelID
		call	dwFunc
		add		esp, 0x14
		mov		dwReturn, eax
	}

	this->m_pInterface = (CEntitySAInterface *)dwReturn;
	this->BeingDeleted = FALSE;
	this->m_pInterface->bStreamingDontDelete = true;
	this->m_pInterface->bDontStream = true;

	for ( int i = 0; i < 5; i++ )
		*(DWORD *)(VARS_CarCounts + i * 4) = 0;

	this->damageManager = new CDamageManagerSA((CDamageManagerSAInterface *)((DWORD)this->GetInterface() + 1220));
}
