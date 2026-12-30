/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        shared_logic/CClientTextDisplayBlinkEffect.h
*  PURPOSE:     Text effect that moves the alpha up and down between two values
*
*****************************************************************************/

#ifndef __CCLIENTTEXTDISPLAYBLINKEFFECT_H
#define __CCLIENTTEXTDISPLAYBLINKEFFECT_H

class CClientTextDisplayBlinkEffect : public CClientTextDisplayEffect
{
public:
    CClientTextDisplayBlinkEffect ( unsigned long ulTime, unsigned char ucMinimum, unsigned char ucMaximum );

    void DoPulse ( void );

private:
    unsigned long m_ulTime;
    unsigned char m_ucMinimum;
    unsigned char m_ucMaximum;
    unsigned long m_ulStartTime;
    bool m_bDown;
};

#endif
