/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/core/CModManager.h
*  PURPOSE:     Mod manager interface
*
*****************************************************************************/

#ifndef __CMODMANAGER_H
#define __CMODMANAGER_H

class CModManager
{
public:
    virtual bool            RequestLoad         ( const char* szModName ) = 0;
};

#endif
