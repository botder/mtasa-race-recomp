#ifndef __EDITOR_STDINC_H
#define __EDITOR_STDINC_H

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <list>

#include "sdk/CVector.h"
#include "sdk/CVector2D.h"
#include "sdk/CMatrix.h"
#include "sdk/mod/game.h"
#include "sdk/mod/multiplayer.h"

class CClientModelNames;
class CClientModelObjects;

#include "sdk/mod/core.h"

extern CCoreInterface* g_pCore;
extern CGame* g_pGame;
extern CMultiplayer* g_pMultiplayer;
extern CKeyBindsInterface* g_pKeyBinds;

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
#include "shared_logic/CClientPlayerManager.h"
#include "shared_logic/CClientPlayerModel.h"
#include "shared_logic/CClientRadarMarker.h"
#include "shared_logic/CClientRadarMarkerManager.h"
#include "shared_logic/CClientTextDisplayEffect.h"
#include "shared_logic/CClientTextDisplay.h"
#include "shared_logic/CClientTextDisplayManager.h"
#include "shared_logic/CClientVehicle.h"
#include "shared_logic/CClientVehicleManager.h"
#include "shared_logic/CClientVote.h"
#include "shared_logic/CClientScreenshot.h"
#include "shared_logic/CClientModelObjects.h"
#include "shared_logic/CClientManager.h"
#include "shared_logic/CPickup.h"
#include "shared_logic/CNitroPickup.h"
#include "shared_logic/CRepairPickup.h"
#include "shared_logic/CVehicleChangePickup.h"
#include "shared_logic/CPickupManager.h"

#include "editor/CEditorElement.h"
#include "editor/CEditorCheckpoint.h"
#include "editor/CEditorObject.h"
#include "editor/CEditorPickup.h"
#include "editor/CEditorSpawnpoint.h"
#include "editor/CMetaInfo.h"
#include "editor/CEditorData.h"
#include "editor/CEditorCamera.h"
#include "editor/CMessageBox.h"
#include "editor/CMenu.h"
#include "editor/CMenuItem.h"
#include "editor/CMenuManager.h"
#include "editor/CMenuPage.h"
#include "editor/CCheckpointOrder.h"
#include "editor/CElementEdit.h"
#include "editor/CObjectBrowser.h"
#include "editor/CElementList.h"
#include "editor/CTestCheckpoints.h"
#include "editor/CTestObjects.h"
#include "editor/CTestPickups.h"
#include "editor/CRaceTester.h"
#include "editor/CRaceEditor.h"
#include "editor/CMapFiles.h"
#include "editor/CEditor.h"
#include "editor/CClient.h"

#endif
