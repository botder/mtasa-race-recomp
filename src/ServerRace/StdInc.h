#pragma once

#include <windows.h>
#include <winsock.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <list>
#include <vector>
#include <string>
using namespace std;

#include "CConnectHistory.h"
#include "CVehicleColor.h"
#include "CVehicleColorManager.h"
#include "utils/CTCP.h"
#include "utils/CHTTPResponse.h"
#include "utils/CHTTPClient.h"

#include "Utils.h"
#include "CLogger.h"
#include "CConfigFile.h"
#include "CMainConfig.h"
#include "CConsoleCommands.h"
#include "CMD5Hasher.h"
#include "sdk/net/CNetServer.h"
#include "sdk/xml/CXML.h"
#include "sdk/xml/CXMLNode.h"
#include "sdk/xml/CXMLFile.h"
#include "sdk/core/CServerInterface.h"
#include "CCheckpoint.h"
#include "CCheckpointManager.h"
#include "CObject.h"
#include "CObjectManager.h"
#include "CPlayer.h"
#include "CPlayerManager.h"
#include "CVehicle.h"
#include "CVehicleManager.h"
#include "CPickup.h"
#include "CNitroPickup.h"
#include "CRepairPickup.h"
#include "CVehiclePickup.h"
#include "CPickupManager.h"
#include "CSpawnpoint.h"
#include "CSpawnpointManager.h"
#include "CVoteManager.h"
#include "CMapVote.h"
#include "CMapList.h"
#include "CMapRandomizer.h"
#include "CMap.h"
#include "CWeaponInfo.h"
#include "packets/CPacket.h"
#include "packets/CPickupHitPacket.h"
#include "packets/CPickupHitExPacket.h"

extern CServerInterface* g_pServerInterface;
extern CNetServer* g_pNetServer;
extern char szDefaultVehicleColors [];
