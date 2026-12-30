/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CMapInfo.cpp
*  PURPOSE:     Map information
*
*****************************************************************************/

#include "StdInc.h"

CMapInfo::~CMapInfo ( void )
{
    m_List.clear ();
}


CMapInfo::CMapInfo ( CClientManager* pManager )
{
    m_pManager = pManager;
    m_ulUnknown10 = 0;
}


void CMapInfo::DoPulse ( void )
{
}
