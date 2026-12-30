/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CCriticalSection.h
*  PURPOSE:     Critical section of the core
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCRITICALSECTION_H
#define __CCRITICALSECTION_H

#include <windows.h>

class CCriticalSection
{
public:
    static void                 Initialize          ( void );
    static void                 Shutdown            ( void );

private:
    static CRITICAL_SECTION     m_CriticalSection;
};

#endif
