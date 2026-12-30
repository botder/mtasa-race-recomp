/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CWeaponInfo.h
*  PURPOSE:     Weapon or damage entry sent by packet 65 (purpose not confirmed)
*
*****************************************************************************/

#ifndef __CWEAPONINFO_H
#define __CWEAPONINFO_H

struct CWeaponInfo
{
    unsigned long   t, k, u8, uC;
    unsigned short  us10;
    unsigned long   u14, u18, u1C;
    unsigned short  us20, us22;
};

#endif
