/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        third_party/detours/detours.cpp
*  PURPOSE:     Function interception (Detours 1.x)
*
*  The original links a library of Microsoft Detours 1.x that was built
*  without optimization by an older compiler (7.0, build 9254). This file is
*  recreated from the code in core.dll. Compile it with /Od /Gy /MT and
*  without /O2, /GS and /EHsc.
*
*****************************************************************************/

#include <windows.h>
#include <imagehlp.h>
#include "detours.h"

#define DETOUR_TRAMPOLINE_SIZE  32
#define SIZE_OF_JMP             5

enum
{
    OP_PRE_ES       = 0x26,
    OP_PRE_CS       = 0x2e,
    OP_PRE_SS       = 0x36,
    OP_PRE_DS       = 0x3e,
    OP_PRE_FS       = 0x64,
    OP_PRE_GS       = 0x65,
    OP_JMP_SEG      = 0x25,
    OP_RET_POP      = 0xc2,
    OP_RET          = 0xc3,
    OP_BRK          = 0xcc,
    OP_JMP          = 0xe9,
    OP_JMP_EAX      = 0xe0,
    OP_PREFIX       = 0xff
};

struct DETOUR_TRAMPOLINE
{
    BYTE    rbCode [ DETOUR_TRAMPOLINE_SIZE - 1 ];
    BYTE    cbTarget;
};

class CEnableWriteOnCodePage
{
public:
    CEnableWriteOnCodePage ( PBYTE pbCode, LONG cbCode )
    {
        m_pbCode = pbCode;
        m_cbCode = cbCode;
        m_dwOldPerm = 0;
        m_hProcess = GetCurrentProcess ();

        if ( m_pbCode && m_cbCode )
        {
            if ( !FlushInstructionCache ( m_hProcess, pbCode, cbCode ) )
                return;
            if ( !VirtualProtect ( pbCode, cbCode, PAGE_EXECUTE_READWRITE, &m_dwOldPerm ) )
                return;
        }
    }

    ~CEnableWriteOnCodePage ()
    {
        if ( m_dwOldPerm && m_pbCode && m_cbCode )
        {
            DWORD dwTemp = 0;
            if ( !FlushInstructionCache ( m_hProcess, m_pbCode, m_cbCode ) )
                return;
            if ( !VirtualProtect ( m_pbCode, m_cbCode, m_dwOldPerm, &dwTemp ) )
                return;
        }
    }

    BOOL SetPermission ( DWORD dwPerms )
    {
        if ( m_dwOldPerm && m_pbCode && m_cbCode )
        {
            m_dwOldPerm = dwPerms;
            return TRUE;
        }
        return FALSE;
    }

    BOOL IsValid ()
    {
        return m_pbCode && m_cbCode && m_dwOldPerm;
    }

private:
    HANDLE  m_hProcess;
    PBYTE   m_pbCode;
    LONG    m_cbCode;
    DWORD   m_dwOldPerm;
};

inline PBYTE DetourGenJmp ( PBYTE pbCode, PBYTE pbJmpDst, PBYTE pbJmpSrc = 0 )
{
    if ( pbJmpSrc == 0 )
        pbJmpSrc = pbCode;
    *pbCode++ = OP_JMP;
    *( ( INT32*& ) pbCode )++ = pbJmpDst - ( pbJmpSrc + SIZE_OF_JMP );
    return pbCode;
}

inline PBYTE DetourGenBreak ( PBYTE pbCode )
{
    *pbCode++ = OP_BRK;
    return pbCode;
}

static BOOL detour_insert_jump ( PBYTE pbCode, PBYTE pbDest, LONG cbCode )
{
    if ( cbCode < SIZE_OF_JMP )
        return FALSE;

    pbCode = DetourGenJmp ( pbCode, pbDest );
    for ( cbCode -= SIZE_OF_JMP; cbCode > 0; cbCode-- )
        pbCode = DetourGenBreak ( pbCode );
    return TRUE;
}

static BOOL detour_insert_detour ( PBYTE pbTarget, PBYTE pbTrampoline, PBYTE pbDetour )
{
    PBYTE pbCont = pbTarget;
    LONG cbTarget = 0;
    for ( ; cbTarget < SIZE_OF_JMP; )
    {
        PBYTE pbOp = pbCont;
        BYTE bOp = *pbOp;
        pbCont = DetourCopyInstruction ( NULL, pbCont, NULL );
        cbTarget = pbCont - pbTarget;

        if ( bOp == OP_JMP || bOp == OP_JMP_EAX || bOp == OP_RET_POP || bOp == OP_RET )
            break;
        if ( bOp == OP_PREFIX && pbOp[1] == OP_JMP_SEG )
            break;
        if ( ( bOp == OP_PRE_ES || bOp == OP_PRE_CS || bOp == OP_PRE_SS ||
               bOp == OP_PRE_DS || bOp == OP_PRE_FS || bOp == OP_PRE_GS ) &&
             pbOp[1] == OP_PREFIX && pbOp[2] == OP_JMP_SEG )
            break;
    }

    // Too few instructions, or too many.
    if ( cbTarget < SIZE_OF_JMP )
        return FALSE;
    if ( cbTarget > ( DETOUR_TRAMPOLINE_SIZE - SIZE_OF_JMP - 1 ) )
        return FALSE;

    CEnableWriteOnCodePage ewTrampoline ( pbTrampoline, DETOUR_TRAMPOLINE_SIZE );
    CEnableWriteOnCodePage ewTarget ( pbTarget, cbTarget );
    if ( !ewTrampoline.SetPermission ( PAGE_EXECUTE_READWRITE ) )
        return FALSE;
    if ( !ewTarget.IsValid () )
        return FALSE;

    PBYTE pbSrc = pbTarget;
    PBYTE pbDst = pbTrampoline;
    LONG cbCopied = 0;
    for ( ; cbCopied < cbTarget; )
    {
        pbSrc = DetourCopyInstruction ( pbDst, pbSrc, NULL );
        cbCopied = pbSrc - pbTarget;
        pbDst = pbTrampoline + cbCopied;
    }
    if ( cbCopied != cbTarget )
        return FALSE;

    if ( !detour_insert_jump ( pbDst, pbTarget + cbTarget, SIZE_OF_JMP ) )
        return FALSE;

    pbTrampoline [ DETOUR_TRAMPOLINE_SIZE - 1 ] = ( BYTE ) cbTarget;

    if ( !detour_insert_jump ( pbTarget, pbDetour, cbTarget ) )
        return FALSE;

    return TRUE;
}

typedef LPAPI_VERSION ( NTAPI* PF_ImagehlpApiVersionEx )( LPAPI_VERSION AppVersion );
typedef BOOL  ( NTAPI* PF_SymInitialize )( HANDLE hProcess, LPSTR UserSearchPath, BOOL fInvadeProcess );
typedef DWORD ( NTAPI* PF_SymSetOptions )( DWORD SymOptions );
typedef DWORD ( NTAPI* PF_SymGetOptions )( VOID );
typedef BOOL  ( NTAPI* PF_SymLoadModule )( HANDLE hProcess, HANDLE hFile, LPSTR ImageName, LPSTR ModuleName, DWORD BaseOfDll, DWORD SizeOfDll );
typedef BOOL  ( NTAPI* PF_SymGetModuleInfo )( HANDLE hProcess, DWORD dwAddr, PIMAGEHLP_MODULE ModuleInfo );
typedef BOOL  ( NTAPI* PF_SymGetSymFromName )( HANDLE hProcess, LPSTR Name, PIMAGEHLP_SYMBOL Symbol );
typedef BOOL  ( NTAPI* PF_BindImage )( LPSTR pszImageName, LPSTR pszDllPath, LPSTR pszSymbolPath );

typedef struct _DETOUR_SYM_INFO
{
    HANDLE                  hProcess;
    HMODULE                 hImagehlp;
    PF_ImagehlpApiVersionEx pfImagehlpApiVersionEx;
    PF_SymInitialize        pfSymInitialize;
    PF_SymSetOptions        pfSymSetOptions;
    PF_SymGetOptions        pfSymGetOptions;
    PF_SymLoadModule        pfSymLoadModule;
    PF_SymGetModuleInfo     pfSymGetModuleInfo;
    PF_SymGetSymFromName    pfSymGetSymFromName;
    PF_BindImage            pfBindImage;
} DETOUR_SYM_INFO, * PDETOUR_SYM_INFO;

struct CImageHlpSymbol : IMAGEHLP_SYMBOL
{
    CHAR    szRestOfName [ 512 ];
};

PBYTE WINAPI DetourGetFinalCode ( PBYTE pbCode, BOOL fSkipJmp );

static PDETOUR_SYM_INFO LoadImageHlp ( VOID )
{
    static DETOUR_SYM_INFO symInfo;
    static PDETOUR_SYM_INFO pSymInfo = NULL;

    if ( pSymInfo != NULL )
        return pSymInfo;

    pSymInfo = &symInfo;
    memset ( &symInfo, 0, sizeof ( symInfo ) );

    symInfo.hProcess = GetCurrentProcess ();

    symInfo.hImagehlp = LoadLibraryA ( "imagehlp.dll" );
    if ( symInfo.hImagehlp == NULL )
        return NULL;

    symInfo.pfImagehlpApiVersionEx = ( PF_ImagehlpApiVersionEx ) GetProcAddress ( symInfo.hImagehlp, "ImagehlpApiVersionEx" );
    symInfo.pfSymInitialize = ( PF_SymInitialize ) GetProcAddress ( symInfo.hImagehlp, "SymInitialize" );
    symInfo.pfSymSetOptions = ( PF_SymSetOptions ) GetProcAddress ( symInfo.hImagehlp, "SymSetOptions" );
    symInfo.pfSymGetOptions = ( PF_SymGetOptions ) GetProcAddress ( symInfo.hImagehlp, "SymGetOptions" );
    symInfo.pfSymLoadModule = ( PF_SymLoadModule ) GetProcAddress ( symInfo.hImagehlp, "SymLoadModule" );
    symInfo.pfSymGetModuleInfo = ( PF_SymGetModuleInfo ) GetProcAddress ( symInfo.hImagehlp, "SymGetModuleInfo" );
    symInfo.pfSymGetSymFromName = ( PF_SymGetSymFromName ) GetProcAddress ( symInfo.hImagehlp, "SymGetSymFromName" );
    symInfo.pfBindImage = ( PF_BindImage ) GetProcAddress ( symInfo.hImagehlp, "BindImage" );

    API_VERSION av;
    memset ( &av, 0, sizeof ( av ) );
    av.MajorVersion = API_VERSION_NUMBER;

    if ( symInfo.pfImagehlpApiVersionEx != NULL )
        ( *symInfo.pfImagehlpApiVersionEx )( &av );

    if ( symInfo.pfImagehlpApiVersionEx == NULL || av.MajorVersion < API_VERSION_NUMBER )
    {
        FreeLibrary ( symInfo.hImagehlp );
        symInfo.hImagehlp = NULL;
        return NULL;
    }

    if ( symInfo.pfSymInitialize != NULL )
        ( *symInfo.pfSymInitialize )( symInfo.hProcess, NULL, FALSE );

    if ( symInfo.pfSymGetOptions != NULL && symInfo.pfSymSetOptions != NULL )
    {
        DWORD dw = ( *symInfo.pfSymGetOptions )();
        dw &= ( SYMOPT_CASE_INSENSITIVE | SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS );
        ( *symInfo.pfSymSetOptions )( dw );
    }

    return pSymInfo;
}

PBYTE WINAPI DetourGetFinalCode ( PBYTE pbCode, BOOL fSkipJmp )
{
    if ( pbCode == NULL )
        return NULL;

    if ( pbCode[0] == OP_PREFIX && pbCode[1] == OP_JMP_SEG )
    {
        // Looks like an import alias jump: get the code it points to.
        pbCode = *( PBYTE* ) &pbCode[2];
        pbCode = *( PBYTE* ) pbCode;
    }
    else if ( pbCode[0] == OP_JMP && fSkipJmp )
    {
        pbCode = pbCode + SIZE_OF_JMP + *( DWORD* ) &pbCode[1];
    }
    return pbCode;
}

PBYTE WINAPI DetourFindFunction ( PCHAR pszModule, PCHAR pszFunction )
{
    // First, try GetProcAddress.
    HINSTANCE hModule = LoadLibraryA ( pszModule );
    if ( hModule == NULL )
        return NULL;

    PBYTE pbCode = ( PBYTE ) GetProcAddress ( hModule, pszFunction );
    if ( pbCode )
        return pbCode;

    // Then try ImageHelp.
    PDETOUR_SYM_INFO pSymInfo = LoadImageHlp ();
    if ( pSymInfo == NULL ||
         pSymInfo->pfSymLoadModule == NULL ||
         pSymInfo->pfSymGetModuleInfo == NULL ||
         pSymInfo->pfSymGetSymFromName == NULL )
        return NULL;

    ( *pSymInfo->pfSymLoadModule )( pSymInfo->hProcess, NULL, pszModule, NULL, ( DWORD ) hModule, 0 );

    CHAR szFullName [ 512 ];
    IMAGEHLP_MODULE modinfo;
    memset ( &modinfo, 0, sizeof ( modinfo ) );
    if ( !( *pSymInfo->pfSymGetModuleInfo )( pSymInfo->hProcess, ( DWORD ) hModule, &modinfo ) )
        return NULL;

    strcpy ( szFullName, modinfo.ModuleName );
    strcat ( szFullName, "!" );
    strcat ( szFullName, pszFunction );

    CImageHlpSymbol symbol;
    memset ( &symbol, 0, sizeof ( symbol ) );
    symbol.SizeOfStruct = sizeof ( IMAGEHLP_SYMBOL );
    symbol.MaxNameLength = sizeof ( symbol.szRestOfName ) / sizeof ( DWORD );

    if ( !( *pSymInfo->pfSymGetSymFromName )( pSymInfo->hProcess, szFullName, &symbol ) )
        return NULL;

    return ( PBYTE ) symbol.Address;
}

PBYTE WINAPI DetourFunction ( PBYTE pbTargetFunction, PBYTE pbDetourFunction )
{
    DETOUR_TRAMPOLINE* pTrampoline = new DETOUR_TRAMPOLINE;
    if ( pTrampoline == NULL )
        return NULL;

    pbTargetFunction = DetourGetFinalCode ( pbTargetFunction, FALSE );
    pbDetourFunction = DetourGetFinalCode ( pbDetourFunction, FALSE );

    if ( detour_insert_detour ( pbTargetFunction, ( PBYTE ) pTrampoline, pbDetourFunction ) )
        return ( PBYTE ) pTrampoline;

    delete pTrampoline;
    return NULL;
}

BOOL WINAPI DetourRemove ( PBYTE pbTrampoline, PBYTE pbDetour )
{
    pbTrampoline = DetourGetFinalCode ( pbTrampoline, TRUE );
    pbDetour = DetourGetFinalCode ( pbDetour, FALSE );

    // Verify that the trampoline is in place.
    LONG cbTarget = pbTrampoline [ DETOUR_TRAMPOLINE_SIZE - 1 ];
    if ( cbTarget == 0 || cbTarget >= DETOUR_TRAMPOLINE_SIZE - 1 )
    {
        SetLastError ( ERROR_INVALID_HANDLE );
        return FALSE;
    }
    if ( pbTrampoline [ cbTarget ] != OP_JMP )
    {
        SetLastError ( ERROR_INVALID_HANDLE );
        return FALSE;
    }

    LONG offset = *( ( LONG* ) &pbTrampoline [ cbTarget + 1 ] );
    PBYTE pbTarget = pbTrampoline + cbTarget + SIZE_OF_JMP + offset - cbTarget;
    if ( pbTarget[0] != OP_JMP )
    {
        SetLastError ( ERROR_INVALID_BLOCK );
        return FALSE;
    }

    offset = *( ( LONG* ) &pbTarget[1] );
    PBYTE pbTargetDetour = pbTarget + SIZE_OF_JMP + offset;
    if ( pbTargetDetour != pbDetour )
    {
        SetLastError ( ERROR_INVALID_ACCESS );
        return FALSE;
    }

    // Remove the detour.
    CEnableWriteOnCodePage ewTarget ( pbTarget, cbTarget );

    PBYTE pbSrc = pbTrampoline;
    PBYTE pbDst = pbTarget;
    LONG cbCopied = 0;
    for ( ; cbCopied < cbTarget; pbDst = pbTarget + cbCopied )
    {
        pbSrc = DetourCopyInstruction ( pbDst, pbSrc, NULL );
        cbCopied = pbSrc - pbTrampoline;
    }
    if ( cbCopied != cbTarget )
    {
        SetLastError ( ERROR_INVALID_DATA );
        return FALSE;
    }
    return TRUE;
}

// Not used here. The original has this string in its data, after the other strings of this file.
CHAR g_szDetourSection [] = ".detour";
