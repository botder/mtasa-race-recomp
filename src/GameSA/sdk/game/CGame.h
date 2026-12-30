/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		sdk/game/CGame.h
*  PURPOSE:		Game base interface
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CGAME
#define __CGAME

// use this to check if you're using SA or VC headers
#define GTA_SA

typedef void ( InRenderer ) ( void );

#include "Common.h"

#include "C3DMarkers.h"
#include "CAERadioTrackManager.h"
#include "CAudio.h"
#include "CCam.h"
#include "CCamera.h"
#include "CCarEnterExit.h"
#include "CClock.h"
#include "CCheckpoints.h"
#include "CCoronas.h"
#include "CExplosionManager.h"
#include "CFireManager.h"
#include "CFont.h"
#include "CHud.h"
#include "CMenuManager.h"
#include "CModelInfo.h"
#include "CPad.h"
#include "CPathFind.h"
#include "CPickups.h"
#include "CPlayerInfo.h"
#include "CPools.h"
#include "CPopulation.h"
#include "CRadar.h"
#include "CSettings.h"
#include "CStats.h"
#include "CTaskManagementSystem.h"
#include "CText.h"
#include "CTheCarGenerators.h"
#include "CWeather.h"
#include "CWeaponInfo.h"
#include "CWorld.h"
#include "TaskCarAccessories.h"

#include <windows.h>

enum eGameVersion 
{
    VERSION_ALL = 0,
    VERSION_EU_10 = 5,
    VERSION_US_10 = 11,
    VERSION_11 = 15,
    VERSION_20 = 20,
    VERSION_UNKNOWN = 0xFF,
};

class CGarages;
class CEventList;
class CProjectileInfo;
class CRestart;

class CGame 
{
public:
	virtual CPools				* GetPools()=0;
	virtual CPlayerInfo			* GetPlayerInfo()=0;
	virtual CProjectileInfo		* GetProjectileInfo()=0;
	virtual CRadar				* GetRadar()=0;
	virtual CRestart			* GetRestart()=0;
	virtual CClock				* GetClock()=0;
	virtual CCheckpoints		* GetCheckpoints()=0;
	virtual CCoronas			* GetCoronas()=0;
	virtual CEventList			* GetEventList()=0;
	virtual CFireManager		* GetFireManager()=0;
	virtual CExplosionManager	* GetExplosionManager()=0;
	virtual CGarages			* GetGarages()=0;
	virtual CHud				* GetHud()=0;
	virtual CWeather			* GetWeather()=0;
	virtual CWorld				* GetWorld()=0;
	virtual CCamera				* GetCamera()=0;
	virtual CPickups			* GetPickups()=0;
	virtual C3DMarkers			* Get3DMarkers()=0;
	virtual CPad				* GetPad()=0;
	virtual CAERadioTrackManager* GetAERadioTrackManager()=0;
	virtual CAudio				* GetAudio()=0;
	virtual CMenuManager		* GetMenuManager()=0;
	virtual CText				* GetText()=0;
	virtual	CStats				* GetStats()=0;
	virtual CFont				* GetFont()=0;
	virtual CPathFind			* GetPathFind()=0;
	virtual CPopulation			* GetPopulation()=0;
    virtual CGameSettings       * GetSettings()=0;
    virtual CCarEnterExit       * GetCarEnterExit()=0;

	
	virtual CWeaponInfo			* GetWeaponInfo(eWeaponType weapon)=0;
	virtual CModelInfo			* GetModelInfo(DWORD dwModelID)=0;

	virtual DWORD				GetSystemTime (  )=0;
	virtual BOOL				IsAtMenu (  )=0;
	virtual BOOL				IsGameLoaded (  )=0;
	virtual VOID				StartGame (  )=0;
	virtual VOID				SetSystemState ( eSystemState State )=0;
	virtual eSystemState		GetSystemState (  )=0;
	virtual VOID				Pause ( bool bPaused )=0;
	virtual bool				IsPaused ( )=0;
    virtual bool                IsInForeground ( )=0;
	virtual VOID				DisableRenderer( bool bDisabled )=0;
	virtual VOID				SetRenderHook ( InRenderer* pInRenderer )=0;
	virtual VOID                TakeScreenshot ( char * szFileName )=0;
    virtual DWORD               * GetMemoryValue ( DWORD dwOffset )=0;
    virtual void                SetTimeScale ( float fTimeScale )=0;
    virtual float               GetFPS ( void )=0;
    virtual float               GetTimeStep ( void )=0;
    virtual float               GetOldTimeStep ( void )=0;
    virtual float               GetTimeScale ( void )=0;
    virtual void                Reset               ( void ) = 0;
    virtual void                Terminate ( void ) = 0;

	virtual BOOL				InitLocalPlayer(  )=0;

    virtual eGameVersion        GetGameVersion ( void )=0;

};

#endif