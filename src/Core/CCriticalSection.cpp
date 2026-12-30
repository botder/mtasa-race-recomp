/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCriticalSection.cpp
*  PURPOSE:     Critical section of the core
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CRITICAL_SECTION CCriticalSection::m_CriticalSection;

void CCriticalSection::Initialize ( void )
{
    InitializeCriticalSection ( &m_CriticalSection );
}


void CCriticalSection::Shutdown ( void )
{
    DeleteCriticalSection ( &m_CriticalSection );
}
