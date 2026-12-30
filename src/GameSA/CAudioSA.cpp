/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/CAudioSA.cpp
*  PURPOSE:		Audio manager
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "TaskNamesSA.h"

// 43 = race one
// 32 = help
// 13 = camera take picture

VOID CAudioSA::PlayFrontEndSound(DWORD dwSound)
{
    if  ( *(DWORD *)VAR_AudioEventVolumes != 0 ) // may prevent a crash
    {
	    DEBUG_TRACE("VOID CAudioSA::PlayFrontEndSound(DWORD dwSound)");
	    DWORD dwFunc = FUNC_ReportFrontendAudioEvent;
	    FLOAT fUnknown = 1.0f;
	    _asm
	    {
		    push	fUnknown
		    push	0
		    push	dwSound
		    mov		ecx, CLASS_CAudioEngine
		    call	dwFunc
	    }
    }

/*	DWORD dwAudioEntity = 0xB6BC90;

	DWORD dwFunc = 0x507290;
	_asm
	{
		push	1
		push	dwSound
		call	dwFunc
	}

		
	dwFunc = 0x5072B0;
	_asm
	{
		push	dwSound
		mov		ecx,dwAudioEntity
		call	dwFunc
	}*/
}

VOID CAudioSA::SetEffectsMasterVolume ( BYTE bVolume )
{
	DWORD dwFunc = FUNC_SetEffectsMasterVolume;
	DWORD dwVolume = bVolume;
	_asm
	{
		mov		ecx, CLASS_CAudioEngine
		push	dwVolume
		call	dwFunc
	}
}

VOID CAudioSA::SetMusicMasterVolume ( BYTE bVolume )
{
	DWORD dwFunc = FUNC_SetMusicMasterVolume;
	DWORD dwVolume = bVolume;
	_asm
	{
		mov		ecx, CLASS_CAudioEngine
		push	dwVolume
		call	dwFunc
	}
}

VOID CAudioSA::PlayBeatTrack ( short iTrack )
{
    if  ( *(DWORD *)VAR_AudioEventVolumes != 0 ) // may prevent a crash
    {
	    DEBUG_TRACE("VOID CAudioSA::PlayBeatTrack ( short iTrack )");
	    DWORD dwFunc = FUNC_PreloadBeatTrack;
	    DWORD dwTrack = iTrack;
	    _asm
	    {
		    mov		ecx, CLASS_CAudioEngine
		    push	dwTrack
		    call	dwFunc
	    }

	    dwFunc = FUNC_PlayPreloadedBeatTrack;
	    _asm
	    {
		    mov		ecx, CLASS_CAudioEngine
		    push	1
		    call	dwFunc
	    }
    }
}

VOID CAudioSA::ReportMissionAudioEvent ( CVehicle * vehicle, WORD wAudioEvent )
{
	DEBUG_TRACE("VOID CAudioSA::ReportMissionAudioEvent ( CVehicle * vehicle, WORD wAudioEvent )");
	CEntitySAInterface * vehicleInterface = ((CAutomobileSA *)(CVehicleSA *)vehicle)->GetInterface();
	DWORD dwFunc = 0x507390; // CAudioEngine::ReportMissionAudioEvent
	_asm
	{
		pushad
		mov		ecx, CLASS_CAudioEngine
		push	vehicleInterface
		push	wAudioEvent
		call	dwFunc
		popad
	}
}

VOID CAudioSA::PlayMissionAudio ( CVector * vecPosition, WORD wAudioEvent )
{
	DEBUG_TRACE("VOID CAudioSA::PlayMissionAudio ( CVector * vecPosition, WORD wAudioEvent )");
	DWORD dwFunc = 0x5072F0; // CAudioEngine::ClearMissionAudio
	_asm
	{
		mov		ecx, CLASS_CAudioEngine
		push	1
		call	dwFunc
	}

	dwFunc = 0x507290; // CAudioEngine::PreloadMissionAudio
	DWORD dwAudioEvent = wAudioEvent;
	_asm
	{
		mov		ecx, CLASS_CAudioEngine
		push	dwAudioEvent
		push	1
		call	dwFunc
	}

	dwFunc = 0x5072A0; // CAudioEngine::GetMissionAudioLoadingStatus
	BYTE bStatus = 0;
	int iTries = 0;
	while ( bStatus != 1 && iTries < 20 )
	{
		iTries++;
		_asm
		{
			mov		ecx, CLASS_CAudioEngine
			push	1
			call	dwFunc
			mov		bStatus, al
		}
		Sleep ( 10 );
	}

	dwFunc = 0x5072B0; // CAudioEngine::PlayLoadedMissionAudio
	_asm
	{
		mov		ecx, CLASS_CAudioEngine
		push	1
		call	dwFunc
	}
}

VOID CAudioSA::PauseAllSound ( bool bPaused )
{
    if ( bPaused )
    {
        DWORD dwFunc = FUNC_PauseAllSounds;
	    _asm	
	    {
		    mov		ecx, CLASS_CAudioEngine
		    call	dwFunc
	    }
    }
    else
    {
        DWORD dwFunc = FUNC_ResumeAllSounds;
	    _asm	
	    {
		    mov		ecx, CLASS_CAudioEngine
		    call	dwFunc
	    }
    }
}
