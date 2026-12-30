/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CResManager.h
*  PURPOSE:     Screen resolutions
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CRESMANAGER_H
#define __CRESMANAGER_H

#include <windows.h>
#include <list>

class CResManager
{
public:
                        CResManager         ();

    void                Init                ();

private:
    bool                    m_bModeHasBeenSet;
    DEVMODE                 m_Current;
    std::list < DEVMODE >   m_stdDeviceModes;
};

#endif
