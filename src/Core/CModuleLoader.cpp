/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CModuleLoader.cpp
*  PURPOSE:     Loads a DLL and finds its functions
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

using std::string;

CModuleLoader::CModuleLoader ( )
{
    m_hLoadedModule = 0;
}


CModuleLoader::~CModuleLoader ( )
{
    UnloadModule ( );
}


bool CModuleLoader::LoadModule ( string ModuleName )
{
    m_hLoadedModule = LoadLibrary ( ModuleName.c_str() );

    if ( m_hLoadedModule != NULL )
    {
        return true;
    }
    else
    {
        return false;
    }
}


void CModuleLoader::UnloadModule ( )
{
    FreeLibrary ( m_hLoadedModule );
}


PVOID CModuleLoader::GetFunctionPointer ( string FunctionName )
{
    FARPROC fpProcAddr;

    fpProcAddr = GetProcAddress ( m_hLoadedModule, FunctionName.c_str() );

    return static_cast < PVOID > ( fpProcAddr );
}
