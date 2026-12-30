/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        shared_logic/CClientNetPlayer.cpp
*  PURPOSE:     Player with the values that only a network game has
*
*****************************************************************************/

#include "StdInc.h"

CClientNetPlayer::CClientNetPlayer ( CClientManager* pManager, unsigned long ulID, bool bLocalPlayer ) : CClientPlayer ( pManager, ulID, bLocalPlayer )
{
    m_ulPing = 0;
}
