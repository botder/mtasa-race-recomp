/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        third_party/detours/detours.h
*  PURPOSE:     Declarations of the Detours 1.x functions that are used
*  DEVELOPERS:  Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __DETOURS_H
#define __DETOURS_H

#include <windows.h>

extern "C"
{
    PBYTE WINAPI DetourFindFunction ( PCHAR pszModule, PCHAR pszFunction );
    PBYTE WINAPI DetourFunction     ( PBYTE pbTargetFunction, PBYTE pbDetourFunction );
    BOOL  WINAPI DetourRemove       ( PBYTE pbTrampoline, PBYTE pbDetour );
    PBYTE WINAPI DetourCopyInstruction ( PBYTE pbDst, PBYTE pbSrc, PBYTE* ppbTarget );
}

#endif
