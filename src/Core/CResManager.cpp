/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CResManager.cpp
*  PURPOSE:     Screen resolutions
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

CResManager::CResManager()
{
    Init();
    m_bModeHasBeenSet = false;
}


void CResManager::Init()
{
    int nModeExist;
    DEVMODE devMode;

    memset ( &devMode, 0, sizeof ( DEVMODE ) );
    devMode.dmSize = sizeof(DEVMODE);

    // Get the current list of Available DevModes and store them into
    for (int i=0; ;i++)
    {
        nModeExist = EnumDisplaySettings(NULL, i, &devMode);

        if (nModeExist != 1)
        {
            // End of modes.  bail out.
            break;
        }
        else
        {
            // Add the driver to the list.
            m_stdDeviceModes.push_front(devMode);
        }
    }
}
