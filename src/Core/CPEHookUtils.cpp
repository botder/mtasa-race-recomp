/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CPEHookUtils.cpp
*  PURPOSE:     Replaces an address in the import table of a module
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#include "StdInc.h"

using std::string;

DWORD CPEHookUtils::WriteIATAddress ( string ModuleName,
                                      string FunctionName,
                                      HANDLE hImgBase,
                                      PVOID  pvNewProc )
{
    PIMAGE_NT_HEADERS image;
    PIMAGE_IMPORT_DESCRIPTOR pImportDesc;
    PIMAGE_THUNK_DATA pThunkData;
    DWORD oldvalue;

    image = xImageNTHeader(hImgBase);

    if (!image) return 0;

    pImportDesc = (PIMAGE_IMPORT_DESCRIPTOR)((image->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress) + (DWORD)hImgBase);

    for (int i=0; ;i++)
    {
        if (pImportDesc->Name == NULL) break;

        if (!strcmpi((char*)((DWORD)pImportDesc->Name + (DWORD)hImgBase),ModuleName.c_str()))
        {
            if ((pImportDesc->OriginalFirstThunk) != 0)
            {
                for (int c=0; ; c++)
                {
                    pThunkData = (PIMAGE_THUNK_DATA)((DWORD)pImportDesc->OriginalFirstThunk + c*sizeof(IMAGE_THUNK_DATA) + (DWORD)hImgBase);

                    if (pThunkData->u1.AddressOfData == NULL) break;

                    if (!strcmpi((char*)(((PIMAGE_IMPORT_BY_NAME)((DWORD)pThunkData->u1.AddressOfData + (DWORD)hImgBase))->Name),FunctionName.c_str()))
                    {
                        oldvalue = (DWORD)(((PIMAGE_THUNK_DATA)((DWORD)pImportDesc->FirstThunk + c*sizeof(IMAGE_THUNK_DATA) + (DWORD)hImgBase))->u1.Function);
                        ((PIMAGE_THUNK_DATA)((DWORD)pImportDesc->FirstThunk + c*sizeof(IMAGE_THUNK_DATA) + (DWORD)hImgBase))->u1.Function = (DWORD)pvNewProc;
                        return oldvalue;
                    }
                }
            }
        }
        pImportDesc++;
    }
    return 0;
}


PIMAGE_NT_HEADERS CPEHookUtils::xImageNTHeader  ( const HANDLE hImgBase )
{
    PIMAGE_DOS_HEADER pDosHeader;

    pDosHeader = (PIMAGE_DOS_HEADER)hImgBase;

    if (pDosHeader->e_magic == IMAGE_DOS_SIGNATURE)
    {
        PIMAGE_NT_HEADERS pImage;

        pImage = reinterpret_cast< PIMAGE_NT_HEADERS > ( pDosHeader->e_lfanew + reinterpret_cast< DWORD >( hImgBase ) );
        if (pImage->Signature == IMAGE_NT_SIGNATURE)
        {
            return (PIMAGE_NT_HEADERS)(pDosHeader->e_lfanew + (DWORD)hImgBase);
        }
    }
    return 0;
}
