/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CGameSA.cpp
*  PURPOSE:		Base game logic handling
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

#include "StdInc.h"
#include "TaskNamesSA.h"


DWORD		STORE_CDebug_DebugDisplayTextBuffer = 0;

/**
 * \todo allow the addon to change the size of the pools (see 0x4C0270 - CPools::Initialise) (in start game?)
 */
CGameSA::CGameSA()
{
    // Initialize the offsets
    eGameVersion version = FindGameVersion ();
    switch ( version )
    {
        case VERSION_EU_10: Offsets.Initialize10EU (); break;
        case VERSION_US_10: Offsets.Initialize10US (); break;
        case VERSION_11:    Offsets.Initialize11 (); break;
        case VERSION_20:    Offsets.Initialize20 (); break;
    }

	DEBUG_TRACE("CGameSA::CGameSA()");
	this->m_pAudio					= new CAudioSA();
	this->m_pWorld					= new CWorldSA();
	this->m_pPools					= new CPoolsSA();
	this->m_pClock					= new CClockSA();
	this->m_pRadar 					= new CRadarSA();
	this->m_pCamera					= new CCameraSA((CCameraSAInterface *)CLASS_CCamera);
	this->m_pCoronas				= new CCoronasSA();
	this->m_pCheckpoints			= new CCheckpointsSA();
	this->m_pPickups				= new CPickupsSA();
	this->m_pExplosionManager		= new CExplosionManagerSA();
	this->m_pHud					= new CHudSA();
	this->m_pFireManager			= new CFireManagerSA();
	this->m_p3DMarkers				= new C3DMarkersSA();
	this->m_pPad					= new CPadSA((CPadSAInterface *)CLASS_CPad);
	this->m_pTheCarGenerators		= new CTheCarGeneratorsSA();
	this->m_pCAERadioTrackManager	= new CAERadioTrackManagerSA();
	this->m_pWeather				= new CWeatherSA();
	this->m_pMenuManager			= new CMenuManagerSA();
	this->m_pText					= new CTextSA();
	this->m_pStats					= new CStatsSA();
	this->m_pFont					= new CFontSA();
	this->m_pPathFind				= new CPathFindSA();
	this->m_pPopulation				= new CPopulationSA();
    this->m_pTaskManagementSystem   = new CTaskManagementSystemSA();
    this->m_pSettings               = new CSettingsSA();
    this->m_pCarEnterExit           = new CCarEnterExitSA();

	for(int i = 0;i < WEAPONTYPE_LAST_WEAPONTYPE;i++)
		WeaponInfos[i] = new CWeaponInfoSA((CWeaponInfoSAInterface *)(ARRAY_WeaponInfo + i * CLASSSIZE_WeaponInfo), (eWeaponType)i);

    /*
	for(int c = 0;c < MAX_MODELS;c++)
		ModelInfo[c] = new CModelInfoSA(c);
    */

    // Set the model ids for all the CModelInfoSA instances
    for ( int i = 0; i < MODELINFO_MAX; i++ )
    {
        ModelInfo [i].SetModelID ( i );
    }

	m_pPlayerInfo = new CPlayerInfoSA ( (CPlayerInfoSAInterface *)CLASS_CPlayerInfo );
}

CGameSA::~CGameSA ( void )
{
    delete reinterpret_cast < CPlayerInfoSA* > ( m_pPlayerInfo );

    
    for ( int i = 0; i < WEAPONTYPE_LAST_WEAPONTYPE; i++ )
    {
        delete reinterpret_cast < CWeaponInfoSA* > ( WeaponInfos [i] );
    }

    delete reinterpret_cast < CTaskManagementSystemSA* > ( m_pTaskManagementSystem );
    delete reinterpret_cast < CPopulationSA* > ( m_pPopulation );
    delete reinterpret_cast < CPathFindSA* > ( m_pPathFind );
    delete reinterpret_cast < CFontSA* > ( m_pFont );
    delete reinterpret_cast < CStatsSA* > ( m_pStats );
    delete reinterpret_cast < CTextSA* > ( m_pText );
    delete reinterpret_cast < CMenuManagerSA* > ( m_pMenuManager );
    delete reinterpret_cast < CWeatherSA* > ( m_pWeather );
    delete reinterpret_cast < CAERadioTrackManagerSA* > ( m_pCAERadioTrackManager );
    delete reinterpret_cast < CTheCarGeneratorsSA* > ( m_pTheCarGenerators );
    delete reinterpret_cast < CPadSA* > ( m_pPad );
    delete reinterpret_cast < C3DMarkersSA* > ( m_p3DMarkers );
    delete reinterpret_cast < CFireManagerSA* > ( m_pFireManager );
    delete reinterpret_cast < CHudSA* > ( m_pHud );
    delete reinterpret_cast < CExplosionManagerSA* > ( m_pExplosionManager );
    delete reinterpret_cast < CPickupsSA* > ( m_pPickups );
    delete reinterpret_cast < CCheckpointsSA* > ( m_pCheckpoints );
    delete reinterpret_cast < CCoronasSA* > ( m_pCoronas );
    delete reinterpret_cast < CCameraSA* > ( m_pCamera );
    delete reinterpret_cast < CRadarSA* > ( m_pRadar );
    delete reinterpret_cast < CClockSA* > ( m_pClock );
    delete reinterpret_cast < CPoolsSA* > ( m_pPools );
    delete reinterpret_cast < CWorldSA* > ( m_pWorld );
	delete reinterpret_cast < CAudioSA* > ( m_pAudio );  
}

CWeaponInfo	* CGameSA::GetWeaponInfo(eWeaponType weapon)
{ 
	DEBUG_TRACE("CWeaponInfo * CGameSA::GetWeaponInfo(eWeaponType weapon)");
	if (weapon < WEAPONTYPE_LAST_WEAPONTYPE) 
		return WeaponInfos[weapon]; 
	else 
		return NULL; 
}

VOID CGameSA::Pause ( bool bPaused )
{
	*(bool *)VAR_GamePaused = bPaused;
}

bool CGameSA::IsPaused ( )
{
	return *(BYTE *)VAR_GamePaused ? true : false;
}

bool CGameSA::IsInForeground ()
{
    return *(BYTE *)VAR_IsForegroundWindow ? true : false;
}

CModelInfo	* CGameSA::GetModelInfo(DWORD dwModelID )
{ 
	DEBUG_TRACE("CModelInfo * CGameSA::GetModelInfo(DWORD dwModelID )");
	if (dwModelID < MODELINFO_MAX) 
    {
        if ( ModelInfo [dwModelID ].IsValid () )
        {
            return &ModelInfo[dwModelID];
        }
        else
        {
            return NULL;
        }
    }
	else
    {
		return NULL; 
    }
}

/**
 * Starts the game
 * \todo make addresses into constants
 */
VOID CGameSA::StartGame()
{
	DEBUG_TRACE("VOID CGameSA::StartGame()");
//	InitScriptInterface();
	//*(BYTE *)VAR_StartGame = 1;
	this->SetSystemState(GS_INIT_PLAYING_GAME);
	*(BYTE *)0xB7CB49 = 0; // game not paused
	*(BYTE *)0xBA67A4 = 0; // menu not visible
}

/**
 * Sets the part of the game loading process the game is in.
 * @param dwState DWORD containing a valid state 0 - 9
 */
VOID CGameSA::SetSystemState( eSystemState State )
{
	DEBUG_TRACE("VOID CGameSA::SetSystemState( eSystemState State )");
	*(DWORD *)VAR_SystemState = (DWORD)State;
}

eSystemState CGameSA::GetSystemState( )
{
	DEBUG_TRACE("eSystemState CGameSA::GetSystemState( )");
	return (eSystemState)*(DWORD *)VAR_SystemState;
}

/**
 * This adds the local player to the ped pool, nothing else
 * @return BOOL TRUE if success, FALSE otherwise
 */
BOOL CGameSA::InitLocalPlayer(  )
{
	DEBUG_TRACE("BOOL CGameSA::InitLocalPlayer(  )");
    char szBuffer [256];    // not used, but the original has the security cookie of a function with a buffer

    // Added by ChrML - Looks like it isn't safe to call this more than once but mod code might do
    static bool bAlreadyInited = false;
    if ( bAlreadyInited )
    {
        return TRUE;
    }
    bAlreadyInited = true;

	CPoolsSA * pools = (CPoolsSA *)this->GetPools();
	if(pools)
	{
		//* HACKED IN HERE FOR NOW *//
		CPedSAInterface * ped = pools->GetPedInterface(1);
		if(ped)
		{
			pools->AddPed(ped);
			return TRUE;
		}
		return FALSE;
	}
	return FALSE;
}

// this prevents some crashes (respawning mainly)
VOID CGameSA::DisableRenderer( bool bDisabled )
{
	// ENABLED:
	// 0053DF40   D915 2C13C800    FST DWORD PTR DS:[C8132C]
	// DISABLED:
	// 0053DF40   C3               RETN

	DWORD oldProt, oldProt2;

	if ( bDisabled )
	{
		VirtualProtect((LPVOID)0x53DF40,1,PAGE_EXECUTE_READWRITE,&oldProt);		
		*(BYTE *)0x53DF40 = 0xC3;
		VirtualProtect((LPVOID)0x53DF40,1,oldProt,&oldProt2);
	}
	else
	{
		VirtualProtect((LPVOID)0x53DF40,1,PAGE_EXECUTE_READWRITE,&oldProt);		
		*(BYTE *)0x53DF40 = 0xD9;
		VirtualProtect((LPVOID)0x53DF40,1,oldProt,&oldProt2);
	}
}

VOID CGameSA::SetRenderHook ( InRenderer* pInRenderer )
{
	DWORD oldProt, oldProt2;

	if ( pInRenderer )
		HookInstall ( (DWORD)FUNC_CDebug_DebugDisplayTextBuffer, (DWORD)pInRenderer, &STORE_CDebug_DebugDisplayTextBuffer, 6 );
	else
	{
		VirtualProtect((LPVOID)FUNC_CDebug_DebugDisplayTextBuffer,1,PAGE_EXECUTE_READWRITE,&oldProt);		
		*(BYTE *)FUNC_CDebug_DebugDisplayTextBuffer = 0xC3;
		VirtualProtect((LPVOID)FUNC_CDebug_DebugDisplayTextBuffer,1,oldProt,&oldProt2);
	}
}


VOID CGameSA::TakeScreenshot ( char * szFileName )
{
    DWORD dwFunc = FUNC_JPegCompressScreenToFile;
    _asm
    {
        mov     eax, CLASS_RwCamera
        mov     eax, [eax]
        push    szFileName
        push    eax
        call    dwFunc
        add     esp,8
    }
}

DWORD * CGameSA::GetMemoryValue ( DWORD dwOffset )
{
    if ( dwOffset <= MAX_MEMORY_OFFSET_1_0 )
        return (DWORD *)dwOffset;
    else
        return NULL;
}

void CGameSA::Reset ( void )
{
    // Things to do if the game was loaded
    if ( GetSystemState () == GS_PLAYING_GAME )
    {
        // Restore camera stuff
        m_pCamera->Restore ();
        m_pCamera->Fade ( 0, FADE_OUT );

        Pause ( false );        // We don't have to pause as the fadeout will stop the sound. Pausing it will make the fadein next start ugly
        m_pHud->Disable ( false );
        DisableRenderer ( false );

        // Restore the HUD
        m_pHud->Disable ( false );
        m_pHud->DisableAmmo ( false );
        m_pHud->DisableAreaName ( false );
        m_pHud->DisableArmour ( false );
        m_pHud->DisableBreath ( false );
        m_pHud->DisableHealth ( false );
        m_pHud->DisableHelpText ( false );
        m_pHud->DisableMoney ( false );
        m_pHud->DisableVehicleName ( false );
        m_pHud->DisableVitalStats ( false );
        m_pHud->DisableWeaponIcon ( false );
    }
}

void CGameSA::Terminate ( void )
{
    // Initiate the destruction
    delete this;
}

eGameVersion CGameSA::GetGameVersion ( void )
{
    return m_eGameVersion;
}

eGameVersion CGameSA::FindGameVersion ( void )
{
    unsigned char ucA = *reinterpret_cast < unsigned char* > ( 0x748ADD );
    unsigned char ucB = *reinterpret_cast < unsigned char* > ( 0x748ADE );
    if ( ucA == 0xFF && ucB == 0x53 )
    {
        m_eGameVersion = VERSION_US_10;
    }
    else if ( ucA == 0x0F && ucB == 0x84 )
    {
        m_eGameVersion = VERSION_EU_10;
    }
    else
    {
        m_eGameVersion = VERSION_UNKNOWN;
    }

    return m_eGameVersion;
}

float CGameSA::GetFPS ( void )
{
    return *(float *)VAR_FPS;
}

float CGameSA::GetTimeStep ( void )
{
    return *(float *)VAR_TimeStep;
}

float CGameSA::GetOldTimeStep ( void )
{
    return *(float *)VAR_OldTimeStep;
}

float CGameSA::GetTimeScale ( void )
{
    return *(float *)VAR_TimeScale;
}

void CGameSA::SetTimeScale ( float fTimeScale )
{
    *(float *)VAR_TimeScale = fTimeScale;
}


