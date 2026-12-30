/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        Utils.h
*  PURPOSE:     Helper functions
*
*****************************************************************************/

#ifndef __UTILS_H
#define __UTILS_H

#include "CVector.h"

#define SAFE_DELETE(p) { if(p) { delete (p); (p)=NULL; } }

char*           RemoveFormatCharacters      ( char* szText );
char*           uppercase                   ( char* s );
void            RemoveUnprintable           ( char* szText );
bool            IsNumericString             ( const char* szString );

void            InitializeTime              ( void );
unsigned long   GetTime                     ( void );

bool            InitializeSockets           ( void );
bool            CleanupSockets              ( void );

float           DistanceBetweenPoints2D     ( const CVector& vecPosition1, const CVector& vecPosition2 );
float           DistanceBetweenPoints3D     ( const CVector& vecPosition1, const CVector& vecPosition2 );
bool            IsPointNearPoint2D          ( const CVector& vecPosition1, const CVector& vecPosition2, float fDistance );

bool            IsIn                        ( const char* szShortText, const char* szLongText );

#endif
