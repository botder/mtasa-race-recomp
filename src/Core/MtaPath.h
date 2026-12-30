/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        MtaPath.h
*  PURPOSE:     Location of the client files
*
*****************************************************************************/

#ifndef __MTAPATH_H
#define __MTAPATH_H

#include <string>

// The directory core.dll was loaded from
std::string GetMtaDirectory ( void );

std::string GetMtaPath      ( const char* szFile );

#endif
