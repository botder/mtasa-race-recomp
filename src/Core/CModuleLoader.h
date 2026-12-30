/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CModuleLoader.h
*  PURPOSE:     Loads a DLL and finds its functions
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMODULELOADER_H
#define __CMODULELOADER_H

#include <windows.h>
#include <string>

class CModuleLoader
{
public:
                        CModuleLoader           ( );
                       ~CModuleLoader           ( );

    bool                LoadModule              ( std::string ModuleName );
    void                UnloadModule            ( );

    PVOID               GetFunctionPointer      ( std::string FunctionName );

private:
    HMODULE             m_hLoadedModule;
};

#endif
