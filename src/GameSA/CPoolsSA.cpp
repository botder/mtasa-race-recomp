/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        game_sa/CPoolsSA.cpp
*  PURPOSE:     Game entity pools
*  DEVELOPERS:  Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Jax <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

CPoolsSA::CPoolsSA()
{
	DEBUG_TRACE("CPoolsSA::CPoolsSA()");
	
	dwVehicleCount = 0;
	dwObjectCount = 0;
	dwPedCount=0;
	dwBuildingCount= 0;

	memset(&Vehicles,0,sizeof(CVehicle *) * MAX_VEHICLES);
	memset(&Objects,0,sizeof(CObject *) * MAX_OBJECTS);
	memset(&Peds,0,sizeof(CPed *) * MAX_PEDS);
	memset(&Buildings,0,sizeof(CBuilding *) * MAX_BUILDINGS);

    EntryInfoNodePool = new CEntryInfoNodePoolSA();
    PointerNodeDoubleLinkPool = new CPointerNodeDoubleLinkPoolSA();
    PointerNodeSingleLinkPool = new CPointerNodeSingleLinkPoolSA();
}

CPoolsSA::~CPoolsSA ( void )
{
    // Make sure we've deleted all vehicles, peds and objects
    DeleteAllVehicles ();
    DeleteAllPeds ();
    DeleteAllObjects ();

    if ( EntryInfoNodePool )
        delete EntryInfoNodePool;

    if ( PointerNodeDoubleLinkPool )
        delete PointerNodeDoubleLinkPool;

    if ( PointerNodeSingleLinkPool )
        delete PointerNodeSingleLinkPool;
}


/**
 * Returns a vehicle pointer for a specific vehicle ID
 * @param ID DWORD containing a vehicle ID
 * @return CVehicle * pointing to the relevant vehicle
*/
CVehicle * CPoolsSA::GetVehicle ( DWORD ID )
{
	DEBUG_TRACE("CVehicle * CPoolsSA::GetVehicle ( DWORD ID )");
	CVehicleSAInterface * VehicleInterface = (CVehicleSAInterface*)this->GetVehicleInterface(ID);
	if(VehicleInterface)
	{
		for ( int i = 0; i < MAX_VEHICLES; i++ )
		{
			if ( Vehicles[i] && Vehicles[i]->GetInterface() == VehicleInterface )
			{
				return Vehicles[i];
			}
		}
	}
	return NULL; 
}

/**
 * Returns a vehicle pointer for a specific vehicle ID
 * @param VehicleInterface CVehicleSAInterface * pointing to a vehicle
 * @return CVehicle * pointing to the relevant vehicle
 * \todo CVehicle* should be either DWORD * or CVehicleSAInterface * (see note on GetPed)
 */
CVehicle * CPoolsSA::GetVehicle ( CVehicleSAInterface * VehicleInterface )
{
	DEBUG_TRACE("CVehicle * CPoolsSA::GetVehicle ( CVehicleSAInterface * VehicleInterface )");
	if ( VehicleInterface )
	{
		for ( int i = 0; i < MAX_VEHICLES; i++ )
		{
			if ( Vehicles[i] && Vehicles[i]->GetInterface() == VehicleInterface )
			{
				return Vehicles[i];
			}
		}
	}
	return NULL;
}

/** 
 * Returns a CVehicleSAInterface pointer for a specific vehicle ID
 * @param ID DWORD containing a vehicle ID
 * @return CVehicleSAInterface * pointing to the relevant vehicle
*/
CVehicle * CPoolsSA::GetVehicleInterface ( DWORD ID )
{
	DEBUG_TRACE("CVehicle * CPoolsSA::GetVehicleInterface ( DWORD ID )");
	DWORD dwReturn;
	DWORD dwFunction = FUNC_GetVehicle;
	_asm
	{
		mov		ecx, dword ptr ds:[CLASS_CPool_Vehicle]
		push	ID
		call	dwFunction
		add		esp, 4
		mov		dwReturn, eax
	}
	// dwReturn is a CVehicleSAInterface
	return (CVehicle*)dwReturn;
}

/**
 * Gets the id for a specific vehicle
 * @param vehicle CVehicle * pointing to the vehicle the id is required for
 * @return DWORD containing the vehicle's ID
 * \todo Update this description and add for some below - fix return removed for .net
 */
// The names of the following three functions are not known, they all return nothing
CBuilding * CPoolsSA::GetBuilding ( DWORD ID )
{
	return NULL;
}


DWORD CPoolsSA::GetBuildingRef ( CBuilding * building )
{
	return NULL;
}


CBuilding * CPoolsSA::GetBuildingInterface ( DWORD ID )
{
	return NULL;
}


DWORD CPoolsSA::GetVehicleRef ( CVehicle * vehicle )
{
	DEBUG_TRACE("DWORD CPoolsSA::GetVehicleRef ( CVehicle * vehicle )");
	CVehicleSAInterface * vehicleInterface = (CVehicleSAInterface *)((CVehicleSA *)vehicle)->GetInterface();
	DWORD dwFunc = FUNC_GetVehicleRef;
	DWORD dwReturn = 0;
	_asm
	{
		push	vehicleInterface
		call	dwFunc
		add		esp, 4
		mov		dwReturn, eax
	}
	return dwReturn;
	//return vehicleVC->internalID;
}

/**
 * Gets the number of vehicles in the vehicle pool
 * @return DWORD containing the number of vehicles in the vehicle pool
 */
DWORD CPoolsSA::GetVehicleCount (  )
{
	DEBUG_TRACE("DWORD CPoolsSA::GetVehicleCount (  )");
	return dwVehicleCount;
}

CBuilding * CPoolsSA::AddBuilding ( DWORD dwModelID )
{
	DEBUG_TRACE("CBuilding * CPoolsSA::AddBuilding ( DWORD dwModelID )");
	if(dwBuildingCount <= MAX_BUILDINGS)
	{
		for(int i = 0;i<MAX_BUILDINGS;i++)
		{
			if(Buildings[i] == 0)
			{
				Buildings[i] = new CBuildingSA(dwModelID);
				dwBuildingCount++;
				return Buildings[i];
			}
		}
	}
	return NULL;
}

CObject * CPoolsSA::AddObject ( DWORD ID )
{
	DEBUG_TRACE("CObject * CPoolsSA::AddObject ( DWORD ID )");
	if(dwObjectCount <= MAX_OBJECTS)
	{
		for(int i = 0;i<MAX_OBJECTS;i++)
		{
			if(Objects[i] == 0)
			{
				Objects[i] = new CObjectSA(ID);
				dwObjectCount++;
				return Objects[i];
			}
		}
	}
	return NULL;
}

VOID CPoolsSA::RemoveObject ( CObject * object )
{
	DEBUG_TRACE("VOID CPoolsSA::RemoveObject ( CObject * object )");
	OutputDebugString("CPoolsVC::RemoveObject\n");
	if(object == 0) return;
	static BOOL IsDeletingObjectAlready = FALSE; // to prevent delete being called twice (delete playerped will call this function too)

	for(int i = 0; i < MAX_OBJECTS; i++)
	{
		if(Objects[i] && Objects[i] == object)
		{		
			if(!IsDeletingObjectAlready) 
			{
				IsDeletingObjectAlready = TRUE;
				delete (CObjectSA *)object;

				if ( dwObjectCount > 0 )
					dwObjectCount--;
			}
			Objects[i] = 0;
			break;
		}
	}
	IsDeletingObjectAlready = FALSE;
}

/**
 * Returns a object pointer for a specific object ID
 * @param ID DWORD containing a object ID
 * @return CObject * pointing to the relevant object
*/
CObject * CPoolsSA::GetObject ( DWORD ID )
{
	DEBUG_TRACE("CObject * CPoolsSA::GetObject ( DWORD ID )");
	return Objects[ID];
	/*DWORD dwReturn;
	DWORD dwFunction = FUNC_GetObject;
	_asm
	{
		mov		ecx, dword ptr ds:[CLASS_CPool_Object]
		push	ID
		call	dwFunction
		mov		dwReturn, eax
	}*/
	return NULL; //(CObject *)dwReturn;
}

CObject * CPoolsSA::GetObject ( CObjectSAInterface * objectInterface )
{
	DEBUG_TRACE("CObject * CPoolsSA::GetObject ( CObjectSAInterface * objectInterface )");
	for ( int  i = 0; i < MAX_OBJECTS; i++ )
	{
        if ( Objects[i] )
        {
		    if ( Objects[i]->GetInterface() == objectInterface )
			    return Objects[i];
        }
	}
	
	return NULL; //dwReturn;
}


/**
 * Gets the id for a specific object
 * @param object CObject * pointing to the object the id is required for
 * @return DWORD containing the object's ID
 */
DWORD CPoolsSA::GetObjectRef ( CObject * object )
{
	DEBUG_TRACE("DWORD CPoolsSA::GetObjectRef ( CObject * object )");
/*	DWORD dwReturn;
	DWORD dwFunction = FUNC_GetObjectRef;
	_asm
	{
		mov		ecx, dword ptr ds:[CLASS_CPool_Object]
		push	object
		call	dwFunction
		mov		dwReturn, eax
	}*/
	return NULL; //dwReturn;
}

/**
 * Gets the number of objects in the objects pool
 * @return DWORD containing the number of objects in the objects pool
 * \todo replace code
 */
DWORD CPoolsSA::GetObjectCount (  )
{
	DEBUG_TRACE("DWORD CPoolsSA::GetObjectCount (  )");
	return dwObjectCount;
/*	DWORD dwReturn;
	DWORD dwFunction = FUNC_GetObjectCount;
	_asm
	{
		call	dwFunction
		mov		dwReturn, eax
	}
	return dwReturn;*/
	
}

/**
 * Returns a CPed for a specific ped interface
 * @param ped CPedSAInterface for a ped you want to get the ped for
 * @return CPed * pointing to the relevant ped
 * \todo Needs fixing (use DWORD instead of CPedSAInterface?)
 */
CPed * CPoolsSA::GetPed ( DWORD * pedInterface )
{
	DEBUG_TRACE("CPed * CPoolsSA::GetPed ( DWORD * pedInterface )");
	if(pedInterface)
	{
		for(int i = 0; i < MAX_PEDS; i++)
		{
			if(Peds[i] && Peds[i]->GetInterface() == (CPedSAInterface *)pedInterface)
			{
				return Peds[i];
			}
		}
	}
	return NULL; 
}

/**
 * Returns a CPed for a specific ped ID
 * @param ID DWORD containing a ped ID
 * @return CPed * pointing to the relevant ped
*/
CPed * CPoolsSA::GetPedFromRef ( DWORD ID )
{
	DEBUG_TRACE("CPed * CPoolsSA::GetPedFromRef ( DWORD ID )");
	CPedSAInterface * PedInterface = this->GetPedInterface(ID);
	if(PedInterface)
	{
		for(int i = 0; i < MAX_PEDS; i++)
		{
			if(Peds[i] && Peds[i]->GetInterface() == PedInterface)
			{
				return Peds[i];
			}
		}
	}
	return NULL;	
}

/** 
 * Returns a CPedSAInterface pointer for a specific ped ID
 * @param ID DWORD containing a ped ID
 * @return CPedSAInterface * pointing to the relevant ped
*/
CPedSAInterface * CPoolsSA::GetPedInterface ( DWORD ID )
{
	DEBUG_TRACE("CPedSAInterface * CPoolsSA::GetPedInterface ( DWORD ID )");
	DWORD dwReturn;
	DWORD dwFunction = FUNC_GetPed;
	_asm
	{
		mov		ecx, dword ptr ds:[CLASS_CPool_Ped]
		push	ID
		call	dwFunction
		add		esp, 4
		mov		dwReturn, eax
	}
	// dwReturn is a CPedSAInterface
	return (CPedSAInterface *)dwReturn;
}


/**
 * Gets the id for a specific ped
 * @param ped CPed * pointing to the ped the id is required for
 * @return DWORD containing the ped's ID
 */
DWORD CPoolsSA::GetPedRef ( CPed * ped )
{
	DEBUG_TRACE("DWORD CPoolsSA::GetPedRef ( CPed * ped )");
	DWORD dwReturn;
	DWORD dwFunction = FUNC_GetPedRef;
	DWORD dwPedInterface = (DWORD)((CPedSA *)ped)->GetInterface();
	_asm
	{
		mov		ecx, dword ptr ds:[CLASS_CPool_Ped]
		push	dwPedInterface
		call	dwFunction
		mov		dwReturn, eax
	}
	return dwReturn;
}

/**
 * Gets the id for a specific ped
 * @param ped CPed * pointing to the ped the id is required for
 * @return DWORD containing the ped's ID
 */
DWORD CPoolsSA::GetPedRef ( DWORD internalInterface )
{
	DEBUG_TRACE("DWORD CPoolsSA::GetPedRef ( DWORD internalInterface )");
	DWORD dwReturn;
	DWORD dwFunction = FUNC_GetPedRef;
	_asm
	{
		mov		ecx, dword ptr ds:[CLASS_CPool_Ped]
		push	internalInterface
		call	dwFunction
		add		esp, 4
		mov		dwReturn, eax
	}
	return dwReturn;
}

/**
 * Gets the number of peds in the peds pool
 * @return DWORD containing the number of peds in the peds pool
 * \todo Replace code
 */
DWORD CPoolsSA::GetPedCount (  )
{
	DEBUG_TRACE("DWORD CPoolsSA::GetPedCount (  )");
	return dwPedCount;
}

CVehicle * CPoolsSA::AddVehicle ( eVehicleTypes vehicleType )
{
	DEBUG_TRACE("CVehicle * CPoolsSA::AddVehicle ( eVehicleTypes vehicleType )");
//	if(pGame->GetModelInfo(vehicleType)->IsVehicle( ))
	{
//		char szDebug[255]= {'\0'};
//		sprintf(szDebug, "dwVehicleCount = %d", dwVehicleCount);
//		OutputDebugString(szDebug);
		if(dwVehicleCount <= MAX_VEHICLES)
		{
			for(int i = 0;i<MAX_VEHICLES;i++)
			{
				if ( Vehicles[i] == NULL )
				{
                    CModelInfo* pModelInfo = pGame->GetModelInfo ( vehicleType );
					if ( pModelInfo->IsBike () )
					{
						// Bikes
						Vehicles [i] = (CVehicleSA*) new CBikeSA ( vehicleType );
						++dwVehicleCount;
						return Vehicles [i];	
					}
					else if ( pModelInfo->IsPlane () )
					{
						// Plane
						Vehicles [i] = (CVehicleSA*) new CPlaneSA ( vehicleType );	
						++dwVehicleCount;
						return Vehicles [i];	
					}
					else if ( pModelInfo->IsMonsterTruck () )
					{
						// Monster Truck
						Vehicles [i] = (CVehicleSA*) new CMonsterTruckSA ( vehicleType );
						++dwVehicleCount;
						return Vehicles [i];	
					}
					else if ( pModelInfo->IsQuadBike () )
					{
						// Quad Bike
						Vehicles [i] = (CVehicleSA*) new CQuadBikeSA ( vehicleType );
						++dwVehicleCount;
						return Vehicles [i];	
					}
					else if ( pModelInfo->IsBmx () )
					{
						// BMX
						Vehicles [i] = (CVehicleSA*) new CBmxSA ( vehicleType );
						++dwVehicleCount;
						return Vehicles [i];	
					}
					else if ( pModelInfo->IsTrailer () )
					{
						// Trailer
						Vehicles [i] = (CVehicleSA*) new CTrailerSA ( vehicleType );
						++dwVehicleCount;
						return Vehicles [i];	
					}
					else if ( pModelInfo->IsBoat () )
					{
						// Boats
						Vehicles [i] = (CVehicleSA*) new CBoatSA ( vehicleType );
						++dwVehicleCount;
						return Vehicles[i];	
					}
					else 
					{
						// Automobiles and Helis
						Vehicles[i] = (CVehicleSA*) new CAutomobileSA ( vehicleType );
						++dwVehicleCount;
						return Vehicles[i];					
					}
				}
			}
		}
	}

	return NULL;
}		

/**
 * Create a new ped and add it to the ped pool
 * @param pedType ePedModel containing a valid model id
 * @return CPlayerPedSA * for the ped
 */
CPed * CPoolsSA::AddPed ( ePedModel pedType )
{
	DEBUG_TRACE("CPed * CPoolsSA::AddPed ( ePedModel pedType )");
	CPlayerPedSA * playerped;

	if(dwPedCount <= MAX_PEDS)
	{
		for(int i = 0;i<MAX_PEDS;i++)
		{
			if(Peds[i] == 0)
			{
				// for now, we assume all peds are CPlayerPeds. See the scm create_actor for how we could check. No need really.
				playerped = new CPlayerPedSA(pedType);	
				Peds[i] = (CPedSA *)playerped;
				dwPedCount++;
				return Peds[i];				
				break;
			}
		}
	}
	return NULL;
}		

/**
 * Add an already existing ped to the ped pool (i.e. the player ped)
 * @param ped CPedSAInterface for the ped to add
 * @return CPlayerPedSA * for the ped
 */
CPed * CPoolsSA::AddPed ( CPedSAInterface * ped )
{
	DEBUG_TRACE("CPed * CPoolsSA::AddPed ( CPedSAInterface * ped )");
	char szTest[255] = { '\0'};
	CPlayerPedSA* playerped;
	int i = 0;

	if(dwPedCount <= MAX_PEDS)
	{
		for(i = 0;i<MAX_PEDS;i++)
		{
			if(Peds[i] && (CPedSAInterface *)Peds[i]->GetInterface() == ped)
				return NULL; // its already in the list
		}

		for(i = 0;i<MAX_PEDS;i++)
		{
			if(Peds[i] == 0)
			{
				// for now, we assume all peds are CPlayerPeds. See the scm create_actor for how we could check. No need really.
				playerped = new CPlayerPedSA ( ped );	
				//Peds[i] = static_cast<CPedSA *>(playerped);
				Peds[i] = (CPedSA *)playerped;
				dwPedCount++;
				return Peds[i];				
				break;
			}
		}
	}
	return NULL;
}	

/**
 * Create a CPed for a civilian ped that already exists
 * @param ped CPedSAInterface for the ped to add
 * @return CPlayerPedSA * for the ped
 */
CPed * CPoolsSA::CreateCivilianPed ( DWORD * pedInterface )
{
	DEBUG_TRACE("CPed * CPoolsSA::CreateCivilianPed ( CPedSAInterface * ped )");
	int i = 0;
	CCivilianPedSA * pPed;
	if ( pedInterface )
	{
		if(dwPedCount <= MAX_PEDS)
		{
			for(i = 0;i<MAX_PEDS;i++)
			{
				if(Peds[i] && (CPedSAInterface *)Peds[i]->GetInterface() == (CPedSAInterface *)pedInterface)
					return Peds[i]; // its already in the list
			}

			for(i = 0;i<MAX_PEDS;i++)
			{
				if(Peds[i] == 0)
				{
					// for now, we assume all peds are CPlayerPeds. See the scm create_actor for how we could check. No need really.
					pPed = new CCivilianPedSA((CPedSAInterface *)pedInterface);	
					Peds[i] = pPed;
					dwPedCount++;
					return Peds[i];				
					break;
				}
			}
		}
	}
	
	return NULL;
}		

VOID CPoolsSA::RemovePed ( CPed * ped, bool bDelete )
{
	DEBUG_TRACE("VOID CPoolsSA::RemovePed ( CPed * ped, bool bDelete )");
	if(ped == 0) return;
	static BOOL IsDeletingPedAlready = FALSE; // to prevent delete being called twice (delete playerped will call this function too)

	for(int i = 0; i < MAX_PEDS; i++)
	{
		if(Peds[i] && Peds[i] == ped)
		{
			CPlayerPedSA * playerped = (CPlayerPedSA *)Peds[i];
			CCivilianPedSA * civped = (CCivilianPedSA *)Peds[i];

			if(!IsDeletingPedAlready) 
			{
				IsDeletingPedAlready = TRUE;

				if ( Peds[i]->GetType() == PLAYER_PED )
				{
					if ( !bDelete )
						playerped->SetDoNotRemoveFromGameWhenDeleted ( true );
					delete playerped;
				}
				else
				{
					if ( !bDelete )
						civped->SetDoNotRemoveFromGameWhenDeleted ( true );
					delete civped;
				}

				if ( dwPedCount > 0 )
					dwPedCount--;
			}
			Peds[i] = 0;
			break;
		}
	}
	IsDeletingPedAlready = FALSE;
}

VOID CPoolsSA::RemoveVehicle ( CVehicle * vehicle )
{
	DEBUG_TRACE("VOID CPoolsSA::RemoveVehicle ( CVehicle * vehicle )");
	if(vehicle == 0) return;
	static BOOL IsDeletingVehicleAlready = FALSE; // to prevent delete being called twice (delete vehicle will call this function too)

	DWORD dwModelID = vehicle->GetModelIndex();

	for(int i = 0; i < MAX_VEHICLES; i++)
	{
		if(Vehicles[i] == vehicle)
		{		
			if(!IsDeletingVehicleAlready) 
			{
				IsDeletingVehicleAlready = TRUE;

				if ( pGame->GetModelInfo ( dwModelID )->IsBike () )
				{
					delete (CBikeSA *)(CVehicleSA *)vehicle;
				}
				else if ( pGame->GetModelInfo ( dwModelID )->IsPlane () )
				{
					delete (CPlaneSA *)(CVehicleSA *)vehicle;
				}
				else if ( pGame->GetModelInfo ( dwModelID )->IsMonsterTruck () )
				{
					delete (CMonsterTruckSA *)(CVehicleSA *)vehicle;
				}
				else if ( pGame->GetModelInfo ( dwModelID )->IsQuadBike () )
				{
					delete (CQuadBikeSA *)(CVehicleSA *)vehicle;
				}
				else if ( pGame->GetModelInfo ( dwModelID )->IsBmx () )
				{
					delete (CBmxSA *)(CVehicleSA *)vehicle;
				}
				else if ( pGame->GetModelInfo ( dwModelID )->IsTrailer () )
				{
					delete (CTrailerSA *)(CVehicleSA *)vehicle;
				}
				else if ( pGame->GetModelInfo ( dwModelID )->IsBoat () )
				{
					delete (CBoatSA *)(CVehicleSA *)vehicle;
				}
				else
				{
					delete (CAutomobileSA *)(CVehicleSA *)vehicle;
				}

				if ( dwVehicleCount > 0 )
					dwVehicleCount--;
			}
			Vehicles[i] = 0;
			break;
		}
	}
	IsDeletingVehicleAlready = FALSE;
}

VOID CPoolsSA::RemovePed ( DWORD ID )
{
	DEBUG_TRACE("VOID CPoolsSA::RemovePed ( DWORD ID )");
	static BOOL IsDeletingPedAlready = FALSE; // to prevent delete being called twice (delete playerped will call this function too)
	if(ID <= MAX_PEDS)
	{
		if(!IsDeletingPedAlready)
		{
			IsDeletingPedAlready= TRUE;
			delete Peds[ID];
		}

		Peds[ID] = 0;
	}
	IsDeletingPedAlready = FALSE;
}


CEntryInfoNodePool * CPoolsSA::GetEntryInfoNodePool ( void )
{
    return EntryInfoNodePool;
}

int CEntryInfoNodePoolSA::GetNumberOfUsedSpaces ( void )
{
    DWORD dwFunc = FUNC_CEntryInfoNodePool_GetNoOfUsedSpaces;
    int iOut = 0;
    _asm
    {
        mov     ecx, CLASS_CEntryInfoNodePool
        mov     ecx, [ecx]
        call    dwFunc
        mov     iOut, eax
    }

    return iOut;
}

CPointerNodeDoubleLinkPool * CPoolsSA::GetPointerNodeDoubleLinkPool ( void )
{
    return PointerNodeDoubleLinkPool;
}

int CPointerNodeDoubleLinkPoolSA::GetNumberOfUsedSpaces ( void )
{
    DWORD dwFunc = FUNC_CPtrNodeDoubleLinkPool_GetNoOfUsedSpaces;
    int iOut = 0;
    _asm
    {
        mov     ecx, CLASS_CPtrNodeDoubleLinkPool
        mov     ecx, [ecx]
        call    dwFunc
        mov     iOut, eax
    }

    return iOut;
}

CPointerNodeSingleLinkPool * CPoolsSA::GetPointerNodeSingleLinkPool ( void )
{
    return PointerNodeSingleLinkPool;
}

int CPointerNodeSingleLinkPoolSA::GetNumberOfUsedSpaces ( void )
{
    DWORD dwFunc = FUNC_CPtrNodeSingleLinkPool_GetNoOfUsedSpaces;
    int iOut = 0;
    _asm
    {
        mov     ecx, CLASS_CPtrNodeSingleLinkPool
        mov     ecx, [ecx]
        call    dwFunc
        mov     iOut, eax
    }

    return iOut;
}

void CPoolsSA::DeleteAllVehicles ( void )
{
    for ( int i = 0; i < MAX_VEHICLES; i++ )
    {
        if ( Vehicles [i] )
        {
            RemoveVehicle ( Vehicles [i] );
        }
    }
}

void CPoolsSA::DeleteAllPeds ( void )
{
    for ( int i = 0; i < MAX_PEDS; i++ )
    {
        if ( Peds [i] )
        {
            RemovePed ( Peds [i], false );
        }
    }
}

void CPoolsSA::DeleteAllObjects ( void )
{
    for ( int i = 0; i < MAX_OBJECTS; i++ )
    {
        if ( Objects [i] )
        {
            RemoveObject ( Objects [i] );
        }
    }
}

