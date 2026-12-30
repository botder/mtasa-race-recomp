/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        CDynamicLibrary.h
*  PURPOSE:     Dynamic library handling class
*
*****************************************************************************/

#ifndef __CDYNAMICLIBRARY_H
#define __CDYNAMICLIBRARY_H

#include <windows.h>

class CDynamicLibrary
{
public:
                    CDynamicLibrary         ( void );
                    ~CDynamicLibrary        ( void );

    bool            Load                    ( const char* szFilename );
    void            Unload                  ( void );
    bool            IsLoaded                ( void );

    void*           GetProcedureAddress     ( const char* szProcName );

private:
    HMODULE         m_hModule;
};

#endif
