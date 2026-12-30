/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        StdInc.h
*  PURPOSE:     Common includes
*
*****************************************************************************/

#ifndef __RACE_STDINC_H
#define __RACE_STDINC_H

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <list>
#include <string>

// ID of elements that the server doesn't know
#define INVALID_ELEMENT_ID 0xFFFFFFFF

#define COLOR_ABGR(a,b,g,r) ( ( ( ( ( ( ( (a) & 0xff ) << 8 ) | ( (b) & 0xff ) ) << 8 ) | ( (g) & 0xff ) ) << 8 ) | ( (r) & 0xff ) )

#include "sdk/CVector.h"
#include "sdk/CMatrix.h"
#include "sdk/mod/game.h"
#include "sdk/mod/multiplayer.h"
#include "sdk/mod/core.h"
#include "sdk/net/CNet.h"
#include "sdk/net/packetenums.h"

extern CCoreInterface* g_pCore;
extern CGame* g_pGame;
extern CMultiplayer* g_pMultiplayer;
extern CNet* g_pNet;

#include "shared_logic/CClientCommon.h"
#include "shared_logic/CClientEntity.h"
#include "shared_logic/CClientTime.h"
#include "shared_logic/CSlotArray.h"
#include "shared_logic/CClientStreamSector.h"
#include "shared_logic/CClientStreamSectorRow.h"
#include "shared_logic/CClientStreamSectorManager.h"
#include "shared_logic/CClientStreamer.h"
#include "shared_logic/CClientStreamElement.h"
#include "shared_logic/CClientCamera.h"
#include "shared_logic/CClientCheckpoint.h"
#include "shared_logic/CClientCheckpointManager.h"
#include "shared_logic/CClientCivilian.h"
#include "shared_logic/CClientCRC32Hasher.h"
#include "shared_logic/CClientModelRequestManager.h"
#include "shared_logic/CClientObject.h"
#include "shared_logic/CClientObjectManager.h"
#include "shared_logic/CClientPathManager.h"
#include "shared_logic/CClientPlayer.h"
#include "shared_logic/CClientNetPlayer.h"
#include "shared_logic/CClientPlayerManager.h"
#include "shared_logic/CClientPlayerModel.h"
#include "shared_logic/CClientRadarMarker.h"
#include "shared_logic/CClientRadarMarkerManager.h"
#include "shared_logic/CClientTextDisplayEffect.h"
#include "shared_logic/CClientTextDisplay.h"
#include "shared_logic/CClientTextDisplayBlinkEffect.h"
#include "shared_logic/CClientTextDisplayManager.h"
#include "shared_logic/CClientVehicle.h"
#include "shared_logic/CClientVehicleManager.h"
#include "shared_logic/CClientVote.h"
#include "shared_logic/CClientScreenshot.h"
#include "shared_logic/CClientModelObjects.h"
#include "shared_logic/CClientManager.h"
#include "shared_logic/CPickup.h"
#include "shared_logic/CPickupManager.h"
#include "shared_logic/CNitroPickup.h"
#include "shared_logic/CRepairPickup.h"
#include "shared_logic/CVehicleChangePickup.h"
#include "shared_logic/CMD5Hasher.h"

#include "ClientCommands.h"
#include "CClient.h"
#include "logic/CClientGame.h"

extern CClientGame* g_pClientGame;

#endif
