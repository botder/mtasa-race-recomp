/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CPEHookUtils.h
*  PURPOSE:     Replaces an address in the import table of a module
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CPEHOOKUTILS_H
#define __CPEHOOKUTILS_H

#include <windows.h>
#include <string>

class CPEHookUtils
{
public:
    DWORD               WriteIATAddress         ( std::string ModuleName,
                                                  std::string FunctionName,
                                                  HANDLE hImgBase,
                                                  PVOID  pvNewProc );

private:
    PIMAGE_NT_HEADERS   xImageNTHeader          ( const HANDLE hImgBase );
};

#endif
