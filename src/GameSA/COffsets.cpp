/*****************************************************************************
*
*  PROJECT:		Multi Theft Auto v1.0
*  LICENSE:		See LICENSE in the top level directory
*  FILE:		game_sa/COffsets.cpp
*  PURPOSE:		EXE-dependant game variable offsets
*  DEVELOPERS:	Ed Lyons <eai@opencoding.net>
*               Christian Myhre Lundheim <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"

COffsets Offsets;

void COffsets::Initialize10EU ( void )
{
    VAR_CurrentWeather =        (unsigned char*)    0xC81318;
    VAR_CurrentWeather_b =      (unsigned char*)    0xC81320;
    VAR_CurrentWeather_c =      (unsigned char*)    0xC8131C;
    VAR_AmountOfRain =          (float*)            0xC81324;
    FUNC_IsRaining =                                0x4ABF50;
}

void COffsets::Initialize10US ( void )
{
    VAR_CurrentWeather =        (unsigned char*)    0xC81318;
    VAR_CurrentWeather_b =      (unsigned char*)    0xC81320;
    VAR_CurrentWeather_c =      (unsigned char*)    0xC8131C;
    VAR_AmountOfRain =          (float*)            0xC81324;
    FUNC_IsRaining =                                0x4ABF50;
}

void COffsets::Initialize11 ( void )
{
    // TODO
}

void COffsets::Initialize20 ( void )
{
    // TODO
}
