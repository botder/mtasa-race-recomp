/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        UtilityMacros.h
*  PURPOSE:     Miscellaneous utility macros
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __UTILITYMACROS_H
#define __UTILITYMACROS_H

#define SAFE_DELETE(p) { if(p) { delete (p); (p)=NULL; } }
#define GET_LENGTH_BOUND(x,y) ( x < y ? x : y )

#endif
