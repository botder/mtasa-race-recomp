/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CKeys.h
*  PURPOSE:     Control states of a player: 18 buttons and 4 analog axes
*
*****************************************************************************/

#ifndef __CKEYS_H
#define __CKEYS_H

struct CKeys
{
    CKeys ( void ) { memset ( this, 0, sizeof ( CKeys ) ); };

    bool    b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15, b16, b17;
    short   s0, s1, s2, s3;
};

#endif
