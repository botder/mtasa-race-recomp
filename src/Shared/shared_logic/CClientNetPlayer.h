/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        shared_logic/CClientNetPlayer.h
*  PURPOSE:     Player with the values that only a network game has
*
*****************************************************************************/

#ifndef __CCLIENTNETPLAYER_H
#define __CCLIENTNETPLAYER_H

class CClientNetPlayer : public CClientPlayer
{
public:
    CClientNetPlayer ( CClientManager* pManager, unsigned long ulID, bool bLocalPlayer );

    unsigned long GetPing ( void ) { return m_ulPing; }
    void SetPing ( unsigned long ulPing ) { m_ulPing = ulPing; }

private:
    unsigned long m_ulPing;
};

#endif
