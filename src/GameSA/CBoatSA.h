/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CBoatSA.h
*  PURPOSE:		Header file for boat vehicle entity class
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAMESA_BOAT
#define __CGAMESA_BOAT

#include <game/CBoat.h>
#include "CVehicleSA.h"

class CBoatSAInterface : public CVehicleSAInterface
{
	// fill this
};

class CBoatSA : public CBoat, public CVehicleSA
{
private:
//	CBoatSAInterface		* internalInterface;
public:
	                            CBoatSA( eVehicleTypes dwModelID );

	FORWARD_CEntity ( CVehicleSA )
	FORWARD_CPhysical ( CVehicleSA )
	FORWARD_CVehicle ( CVehicleSA )
};

#endif