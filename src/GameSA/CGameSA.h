/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CGameSA.h
*  PURPOSE:		Header file for base game logic handling class
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*               Jax <>
*               Cecill Etheredge <ijsf@gmx.net>
*               Stanislav Bobrov <lil_toady@hotmail.com>
*               Alberto Alonso <rydencillo@gmail.com>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include <game/CGame.h>
#include <game/CWanted.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#ifndef __CGAMESA
#define __CGAMESA

#include "Common.h"
#include "CModelInfoSA.h"

#define     MAX_MEMORY_OFFSET_1_0           0xCAF008

#define		CLASS_CPlayerInfo				0xB7CD98	// ##SA##
#define		CLASS_CCamera					0xB6F028	// ##SA##
#define		CLASS_CPad						0xB73458	// ##SA##

#define     CLASS_RwCamera                  0xB6F97C

#define VAR_SystemTime				0xB7CB84 // ##SA##
#define VAR_IsAtMenu				0xBA677B // ##SA##
#define VAR_IsGameLoaded			0x86969C // ##SA##
#define VAR_GamePaused				0xB7CB49 // ##SA##
#define VAR_IsForegroundWindow		0x8D621C // ##SA##
#define VAR_SystemState				0xC8D4C0 // ##SA##
#define VAR_TimeScale				0xB7CB64 // ##SA##
#define VAR_FPS						0xB7CB50 // ##SA##
#define VAR_OldTimeStep				0xB7CB54 // ##SA##
#define VAR_TimeStep				0xB7CB5C // ##SA##

#define		ARRAY_WeaponInfo				0xC8AAB8    // ##SA##
#define		CLASSSIZE_WeaponInfo			112         // ##SA##

#define     MODELINFO_LAST_PLAYER_ID        288         // ??
#define     MODELINFO_MAX                   65535

#define		FUNC_GetLevelFromPosition		0x4DD300

#define		FUNC_CDebug_DebugDisplayTextBuffer		0x532260
#define     FUNC_JPegCompressScreenToFile   0x5D0820

class CGameSA : public CGame
{

private:
	CWeaponInfo			* WeaponInfos[WEAPONTYPE_LAST_WEAPONTYPE];
	CModelInfoSA		ModelInfo[MODELINFO_MAX];
public:
	CGameSA(); // constructor
    ~CGameSA ();

    inline CPools					* GetPools()				{ DEBUG_TRACE("CPools     * GetPools()"); return m_pPools; };
	inline CPlayerInfo				* GetPlayerInfo()			{ DEBUG_TRACE("CPlayerInfo    * GetPlayerInfo()");return m_pPlayerInfo; };
	inline CProjectileInfo			* GetProjectileInfo()		{ DEBUG_TRACE("CProjectileInfo   * GetProjectileInfo()");return m_pProjectileInfo; };
	inline CRadar					* GetRadar()				{ DEBUG_TRACE("CRadar     * GetRadar()"); return m_pRadar; };
	inline CRestart				* GetRestart()				{ DEBUG_TRACE("CRestart    * GetRestart()"); return m_pRestart; };
	inline CClock					* GetClock()				{ DEBUG_TRACE("CClock     * GetClock()"); return m_pClock; };
	inline CCoronas				* GetCoronas()				{ DEBUG_TRACE("CCoronas    * GetCoronas()"); return m_pCoronas; };
	inline CCheckpoints			* GetCheckpoints()			{ DEBUG_TRACE("CCheckpoints   * GetCheckpoints()"); return m_pCheckpoints; };
	inline CEventList				* GetEventList()			{ DEBUG_TRACE("CEventList    * GetEventList()"); return m_pEventList; };
	inline CFireManager			* GetFireManager()			{ DEBUG_TRACE("CFireManager   * GetFireManager()"); return m_pFireManager; };
	inline CExplosionManager		* GetExplosionManager()		{ DEBUG_TRACE("CExplosionManager  * GetExplosionManager()");return m_pExplosionManager; };
	inline CGarages				* GetGarages()				{ DEBUG_TRACE("CGarages    * GetGarages()"); return m_pGarages; };
	inline CHud					* GetHud()					{ DEBUG_TRACE("CHud     * GetHud()"); return m_pHud; };
	inline CWeather				* GetWeather()				{ DEBUG_TRACE("CWeather    * GetWeather()");return m_pWeather; };
	inline CWorld					* GetWorld()				{ DEBUG_TRACE("CWorld     * GetWorld()"); return m_pWorld; };
	inline CCamera					* GetCamera()				{ DEBUG_TRACE("CCamera     * GetCamera()"); return m_pCamera; };
	inline CPickups				* GetPickups()				{ DEBUG_TRACE("CPickups    * GetPickups()"); return m_pPickups; };
	inline C3DMarkers				* Get3DMarkers()			{ DEBUG_TRACE("C3DMarkers    * Get3DMarkers()");return m_p3DMarkers; };
	inline CPad					* GetPad()					{ DEBUG_TRACE("CPad     * GetPad()");return m_pPad; };
	inline CTheCarGenerators		* GetTheCarGenerators()		{ DEBUG_TRACE("CTheCarGenerators  * GetTheCarGenerators()");return m_pTheCarGenerators; };
	inline CAERadioTrackManager	* GetAERadioTrackManager()	{ DEBUG_TRACE("CAERadioTrackManager * GetAERadioTrackManager()");return m_pCAERadioTrackManager; };
	inline CAudio					* GetAudio()				{ DEBUG_TRACE("CAudio     * GetAudio()");return m_pAudio; };
	inline CMenuManager			* GetMenuManager()			{ DEBUG_TRACE("CMenuManager			* GetMenuManager()");return m_pMenuManager; };
	inline CText					* GetText()					{ DEBUG_TRACE("CText					* GetText()");return m_pText; };
	inline CStats					* GetStats()				{ DEBUG_TRACE("CStats					* GetStats()");return m_pStats; };
	inline CFont					* GetFont()					{ DEBUG_TRACE("CFont					* GetFont()");return m_pFont; };
	inline CPathFind				* GetPathFind()				{ DEBUG_TRACE("CPathFind				* GetPathFind()");return m_pPathFind; };
	inline CPopulation				* GetPopulation()			{ DEBUG_TRACE("CPopulation				* GetPopulation()");return m_pPopulation; };
    inline CTaskManagementSystem   * GetTaskManagementSystem() { DEBUG_TRACE("CTaskManagementSystemSA * GetTaskManagementSystem()");return m_pTaskManagementSystem; };
    inline CGameSettings           * GetSettings()             { DEBUG_TRACE("CGameSettings * GetSettings()");return m_pSettings; };
    inline CCarEnterExit           * GetCarEnterExit()         { DEBUG_TRACE("CCarEnterExit           * GetCarEnterExit()");return m_pCarEnterExit; };

	CWeaponInfo				* GetWeaponInfo(eWeaponType weapon);
	CModelInfo				* GetModelInfo( DWORD dwModelID );

	inline DWORD					GetSystemTime (  )		{ DEBUG_TRACE("DWORD     GetSystemTime (  )");return *(DWORD *)VAR_SystemTime; };
	inline BOOL					IsAtMenu (  )			{ DEBUG_TRACE("BOOL     IsAtMenu (  )");if(*(DWORD *)VAR_IsAtMenu) return TRUE; else return FALSE; };
	inline BOOL					IsGameLoaded (  )		{ DEBUG_TRACE("BOOL     IsGameLoaded (  )");if(*(DWORD *)VAR_IsGameLoaded) return TRUE; else return FALSE; };
	VOID					StartGame ( );
	VOID					SetSystemState ( eSystemState State );
	eSystemState			GetSystemState ( );
	VOID					Pause ( bool bPaused );
	bool					IsPaused ( );
    bool                    IsInForeground ( );
	VOID					DisableRenderer( bool bDisabled );
    VOID                    TakeScreenshot ( char * szFileName );
    DWORD                   * GetMemoryValue ( DWORD dwOffset );

	VOID					SetRenderHook ( InRenderer* pInRenderer );
    void                    Reset                       ( void );
    void                    Terminate ( void );

    eGameVersion            GetGameVersion ( void );
    eGameVersion            FindGameVersion ( void );

    float                   GetFPS ( void );
    float                   GetTimeStep ( void );
    float                   GetOldTimeStep ( void );
    float                   GetTimeScale ( void );
    void                    SetTimeScale ( float fTimeScale );

	BOOL					InitLocalPlayer(  );

private:
	CPools					* m_pPools;
	CPlayerInfo				* m_pPlayerInfo;
	CProjectileInfo			* m_pProjectileInfo;
	CRadar					* m_pRadar;
	CRestart				* m_pRestart;
	CClock					* m_pClock;
	CCoronas				* m_pCoronas;
	CCheckpoints			* m_pCheckpoints;
	CEventList				* m_pEventList;
	CFireManager			* m_pFireManager;
	CGarages				* m_pGarages;
	CHud					* m_pHud;
	CWanted					* m_pWanted;
	CWeather				* m_pWeather;
	CWorld					* m_pWorld;
	CCamera					* m_pCamera;
	CModelInfo				* m_pModelInfo;	
	CPickups				* m_pPickups;
	CWeaponInfo				* m_pWeaponInfo;
	CExplosionManager		* m_pExplosionManager;
	C3DMarkers				* m_p3DMarkers;

	CPad					    * m_pPad;
	CTheCarGenerators		    * m_pTheCarGenerators;
	CAERadioTrackManager	    * m_pCAERadioTrackManager;
	CAudio					    * m_pAudio;
	CMenuManager			    * m_pMenuManager;
	CText					    * m_pText;
	CStats					    * m_pStats;
	CFont					    * m_pFont;
	CPathFind				    * m_pPathFind;
	CPopulation				    * m_pPopulation;
    CTaskManagementSystem       * m_pTaskManagementSystem; // not used outside the game_sa
    CGameSettings               * m_pSettings;
    CCarEnterExit               * m_pCarEnterExit;

    eGameVersion            m_eGameVersion;
};

#endif

