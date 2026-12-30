/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        third_party/detours/disasm.cpp
*  PURPOSE:     Instruction copying for the function interception (Detours 1.x)
*
*  The original links a library of Microsoft Detours 1.x that was built
*  without optimization by an older compiler (7.0, build 9254). This file is
*  recreated from the code in core.dll. Compile it with /Od /Gy /MT and
*  without /O2, /GS and /EHsc.
*
*****************************************************************************/

#include <windows.h>
#include "detours.h"

class CDetourDis
{
public:
    CDetourDis ( PBYTE* ppbTarget, LONG* plExtra );

    PBYTE   CopyInstruction     ( PBYTE pbDst, PBYTE pbSrc );

    struct COPYENTRY;
    typedef const COPYENTRY* REFCOPYENTRY;
    typedef PBYTE ( CDetourDis::* COPYFUNC )( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );

    enum
    {
        DYNAMIC     = 0x1,      // The target is not known
        ADDRESS     = 0x2,      // The size depends on the address size
        NOENLARGE   = 0x4       // The jump can not be made larger
    };

    struct COPYENTRY
    {
        ULONG       nOpcode         : 8;
        ULONG       nFixedSize      : 3;    // Size of the instruction
        ULONG       nFixedSize16    : 3;    // Size with 16 bit operands or addresses
        ULONG       nModOffset      : 3;    // Offset of the mod/rm byte, 0 if there is none
        LONG        nRelOffset      : 3;    // Offset of the relative target, 0 if there is none
        ULONG       nFlagBits       : 4;
        COPYFUNC    pfCopy;
    };

    static const BYTE       s_rbModRm [256];        // SIB flag 0x10, and size of the displacement
    static const COPYENTRY  s_rceCopyTable [257];
    static const COPYENTRY  s_rceCopyTable0F [257];

protected:
    void    SetOperandOverride      ( void );
    void    ClearOperandOverride    ( void );
    void    SetAddressOverride      ( void );
    void    ClearAddressOverride    ( void );

    PBYTE   CopyBytes           ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   CopyBytesPrefix     ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   AdjustTarget        ( PBYTE pbDst, PBYTE pbSrc, LONG cbOp, LONG cbTargetOffset );
    PBYTE   Invalid             ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   Copy0F              ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   Copy66              ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   Copy67              ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   CopyF6              ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   CopyF7              ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );
    PBYTE   CopyFF              ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc );

    BOOL    m_bOperandOverride;
    BOOL    m_bAddressOverride;
    PBYTE*  m_ppbTarget;
    LONG*   m_plExtra;
    LONG    m_lScratchExtra;
    PBYTE   m_pbScratchTarget;
    BYTE    m_rbScratchDst [64];
};

PBYTE WINAPI DetourCopyInstruction ( PBYTE pbDst, PBYTE pbSrc, PBYTE* ppbTarget )
{
    CDetourDis oDetourDisasm ( ppbTarget, NULL );
    return oDetourDisasm.CopyInstruction ( pbDst, pbSrc );
}

CDetourDis::CDetourDis ( PBYTE* ppbTarget, LONG* plExtra )
{
    ClearOperandOverride ();
    ClearAddressOverride ();

    m_ppbTarget = ppbTarget ? ppbTarget : &m_pbScratchTarget;
    m_plExtra = plExtra ? plExtra : &m_lScratchExtra;

    *m_ppbTarget = NULL;
    *m_plExtra = 0;
}

void CDetourDis::SetOperandOverride ( void )
{
    m_bOperandOverride = TRUE;
}

void CDetourDis::ClearOperandOverride ( void )
{
    m_bOperandOverride = FALSE;
}

void CDetourDis::SetAddressOverride ( void )
{
    m_bAddressOverride = TRUE;
}

void CDetourDis::ClearAddressOverride ( void )
{
    m_bAddressOverride = FALSE;
}

PBYTE CDetourDis::CopyInstruction ( PBYTE pbDst, PBYTE pbSrc )
{
    // Configure the scratch areas if real areas are not available.
    if ( pbDst == NULL )
        pbDst = m_rbScratchDst;
    if ( pbSrc == NULL )
    {
        SetLastError ( ERROR_INVALID_DATA );
        return NULL;
    }

    // Figure out how big the instruction is, do the appropriate copy.
    REFCOPYENTRY pEntry = &s_rceCopyTable [ pbSrc[0] ];
    return ( this->*pEntry->pfCopy )( pEntry, pbDst, pbSrc );
}

PBYTE CDetourDis::CopyBytes ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    LONG nBytesFixed = ( pEntry->nFlagBits & ADDRESS )
        ? ( m_bAddressOverride ? pEntry->nFixedSize16 : pEntry->nFixedSize )
        : ( m_bOperandOverride ? pEntry->nFixedSize16 : pEntry->nFixedSize );
    LONG nBytes = nBytesFixed;

    if ( pEntry->nModOffset > 0 )
    {
        BYTE bModRm = pbSrc [ pEntry->nModOffset ];
        BYTE bFlags = s_rbModRm [ bModRm ];

        if ( bFlags & 0x10 )
        {
            BYTE bSib = pbSrc [ pEntry->nModOffset + 1 ];

            if ( ( bSib & 0x07 ) == 0x05 )
            {
                if ( ( bModRm & 0xc0 ) == 0x00 )
                    nBytes += 4;
                else if ( ( bModRm & 0xc0 ) == 0x40 )
                    nBytes += 1;
                else if ( ( bModRm & 0xc0 ) == 0x80 )
                    nBytes += 4;
            }
        }
        nBytes += bFlags & 0x0f;
    }
    CopyMemory ( pbDst, pbSrc, nBytes );

    if ( pEntry->nRelOffset )
        *m_ppbTarget = AdjustTarget ( pbDst, pbSrc, nBytesFixed, pEntry->nRelOffset );
    if ( pEntry->nFlagBits & NOENLARGE )
        *m_plExtra = -*m_plExtra;
    if ( pEntry->nFlagBits & DYNAMIC )
        *m_ppbTarget = ( PBYTE ) -1;
    return pbSrc + nBytes;
}

PBYTE CDetourDis::CopyBytesPrefix ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    CopyBytes ( pEntry, pbDst, pbSrc );

    pEntry = &s_rceCopyTable [ pbSrc[1] ];
    return ( this->*pEntry->pfCopy )( pEntry, pbDst + 1, pbSrc + 1 );
}

PBYTE CDetourDis::AdjustTarget ( PBYTE pbDst, PBYTE pbSrc, LONG cbOp, LONG cbTargetOffset )
{
    LONG cbTargetSize = cbOp - cbTargetOffset;
    PBYTE pbTarget = NULL;
    PVOID pvTargetAddr = &pbDst [ cbTargetOffset ];
    LONG nOldOffset = 0;

    switch ( cbTargetSize )
    {
        case 1:
            nOldOffset = ( LONG ) *( ( CHAR*& ) pvTargetAddr );
            *m_plExtra = 3;
            break;
        case 2:
            nOldOffset = ( LONG ) *( ( SHORT*& ) pvTargetAddr );
            *m_plExtra = 2;
            break;
        case 4:
            nOldOffset = ( LONG ) *( ( LONG*& ) pvTargetAddr );
            *m_plExtra = 0;
            break;
    }

    pbTarget = pbSrc + cbOp + nOldOffset;
    LONG nNewOffset = nOldOffset - ( pbDst - pbSrc );

    switch ( cbTargetSize )
    {
        case 1:
            *( ( CHAR*& ) pvTargetAddr ) = ( CHAR ) nNewOffset;
            break;
        case 2:
            *( ( SHORT*& ) pvTargetAddr ) = ( SHORT ) nNewOffset;
            break;
        case 4:
            *( ( LONG*& ) pvTargetAddr ) = ( LONG ) nNewOffset;
            break;
    }
    return pbTarget;
}

PBYTE CDetourDis::Invalid ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    return pbSrc + 1;
}

PBYTE CDetourDis::Copy0F ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    CopyBytes ( pEntry, pbDst, pbSrc );

    pEntry = &s_rceCopyTable0F [ pbSrc[1] ];
    return ( this->*pEntry->pfCopy )( pEntry, pbDst + 1, pbSrc + 1 );
}

PBYTE CDetourDis::Copy66 ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    // Operand size override prefix
    SetOperandOverride ();
    return CopyBytesPrefix ( pEntry, pbDst, pbSrc );
}

PBYTE CDetourDis::Copy67 ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    // Address size override prefix
    SetAddressOverride ();
    return CopyBytesPrefix ( pEntry, pbDst, pbSrc );
}

PBYTE CDetourDis::CopyF6 ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    // TEST with an immediate byte
    if ( 0x00 == ( 0x38 & pbSrc[1] ) )
    {
        const COPYENTRY ce = { 0xf6, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes };
        return ( this->*ce.pfCopy )( &ce, pbDst, pbSrc );
    }

    // NOT, NEG, MUL, IMUL, DIV, IDIV
    const COPYENTRY ce = { 0xf6, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes };
    return ( this->*ce.pfCopy )( &ce, pbDst, pbSrc );
}

PBYTE CDetourDis::CopyF7 ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    // TEST with an immediate word
    if ( 0x00 == ( 0x38 & pbSrc[1] ) )
    {
        const COPYENTRY ce = { 0xf7, 6, 4, 1, 0, 0, &CDetourDis::CopyBytes };
        return ( this->*ce.pfCopy )( &ce, pbDst, pbSrc );
    }

    // NOT, NEG, MUL, IMUL, DIV, IDIV
    const COPYENTRY ce = { 0xf7, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes };
    return ( this->*ce.pfCopy )( &ce, pbDst, pbSrc );
}

PBYTE CDetourDis::CopyFF ( REFCOPYENTRY pEntry, PBYTE pbDst, PBYTE pbSrc )
{
    // CALL and JMP through a fixed address
    if ( 0x15 == pbSrc[1] || 0x25 == pbSrc[1] )
    {
        PBYTE* ppbTarget = *( PBYTE** ) &pbSrc[2];
        *m_ppbTarget = *ppbTarget;
    }
    // Other CALL and JMP: the target is not known
    else if ( 0x10 == ( 0x38 & pbSrc[1] ) ||
              0x18 == ( 0x38 & pbSrc[1] ) ||
              0x20 == ( 0x38 & pbSrc[1] ) ||
              0x28 == ( 0x38 & pbSrc[1] ) )
    {
        *m_ppbTarget = ( PBYTE ) -1;
    }

    const COPYENTRY ce = { 0xff, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes };
    return ( this->*ce.pfCopy )( &ce, pbDst, pbSrc );
}

const BYTE CDetourDis::s_rbModRm [256] =
{
    0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11, 0x04, 0x00, 0x00,
    0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x01, 0x01, 0x01,
    0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04,
    0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, 0x04, 0x04, 0x04,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

// Fields: opcode, size, size with 16 bit operands, mod/rm offset, relative offset, flags, function
const CDetourDis::COPYENTRY CDetourDis::s_rceCopyTable [257] =
{
    { 0x00, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x01, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x02, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x03, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x04, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x05, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x06, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x07, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x08, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x09, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x0a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x0b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x0c, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x0d, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x0e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x0f, 1, 1, 0, 0, 0, &CDetourDis::Copy0F },
    { 0x10, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x11, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x12, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x13, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x14, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x15, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x16, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x17, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x18, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x19, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x1a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x1b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x1c, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x1d, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x1e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x1f, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x20, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x21, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x22, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x23, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x24, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x25, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x26, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0x27, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x28, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x29, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x2a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x2b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x2c, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x2d, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x2e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0x2f, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x30, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x31, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x32, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x33, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x34, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x35, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x36, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0x37, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x38, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x39, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x3a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x3b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x3c, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x3d, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x3e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0x3f, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x40, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x41, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x42, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x43, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x44, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x45, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x46, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x47, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x48, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x49, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x4a, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x4b, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x4c, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x4d, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x4e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x4f, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x50, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x51, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x52, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x53, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x54, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x55, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x56, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x57, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x58, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x59, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x5a, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x5b, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x5c, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x5d, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x5e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x5f, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x60, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x61, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x62, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x63, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x64, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0x65, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0x66, 1, 1, 0, 0, 0, &CDetourDis::Copy66 },
    { 0x67, 1, 1, 0, 0, 0, &CDetourDis::Copy67 },
    { 0x68, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x69, 6, 4, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x6a, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x6b, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x6c, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x6d, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x6e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x6f, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x70, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x71, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x72, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x73, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x74, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x75, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x76, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x77, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x78, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x79, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x7a, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x7b, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x7c, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x7d, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x7e, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x7f, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x80, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x81, 6, 4, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x82, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x83, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x84, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x85, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x86, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x87, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x88, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x89, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x8a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x8b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x8c, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x8d, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x8e, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x8f, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x90, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x91, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x92, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x93, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x94, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x95, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x96, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x97, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x98, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x99, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x9a, 7, 5, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0x9b, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x9c, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x9d, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x9e, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x9f, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa0, 5, 3, 0, 0, ADDRESS, &CDetourDis::CopyBytes },
    { 0xa1, 5, 3, 0, 0, ADDRESS, &CDetourDis::CopyBytes },
    { 0xa2, 5, 3, 0, 0, ADDRESS, &CDetourDis::CopyBytes },
    { 0xa3, 5, 3, 0, 0, ADDRESS, &CDetourDis::CopyBytes },
    { 0xa4, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa5, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa6, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa7, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa8, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa9, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xaa, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xab, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xac, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xad, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xae, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xaf, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb0, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb1, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb2, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb3, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb4, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb5, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb6, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb7, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb8, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xb9, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xba, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xbb, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xbc, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xbd, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xbe, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xbf, 5, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xc0, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc1, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc2, 3, 3, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xc3, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xc4, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc5, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc6, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc7, 6, 4, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc8, 4, 4, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xc9, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xca, 3, 3, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0xcb, 1, 1, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0xcc, 1, 1, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0xcd, 2, 2, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0xce, 1, 1, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0xcf, 1, 1, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0xd0, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd1, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd2, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd3, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd4, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xd5, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xd6, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xd7, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xd8, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd9, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xda, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xdb, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xdc, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xdd, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xde, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xdf, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xe0, 2, 2, 0, 1, NOENLARGE, &CDetourDis::CopyBytes },
    { 0xe1, 2, 2, 0, 1, NOENLARGE, &CDetourDis::CopyBytes },
    { 0xe2, 2, 2, 0, 1, NOENLARGE, &CDetourDis::CopyBytes },
    { 0xe3, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0xe4, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xe5, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xe6, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xe7, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xe8, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0xe9, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0xea, 7, 5, 0, 0, DYNAMIC, &CDetourDis::CopyBytes },
    { 0xeb, 2, 2, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0xec, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xed, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xee, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xef, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xf0, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0xf1, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xf2, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0xf3, 1, 1, 0, 0, 0, &CDetourDis::CopyBytesPrefix },
    { 0xf4, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xf5, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xf6, 0, 0, 0, 0, 0, &CDetourDis::CopyF6 },
    { 0xf7, 0, 0, 0, 0, 0, &CDetourDis::CopyF7 },
    { 0xf8, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xf9, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xfa, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xfb, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xfc, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xfd, 1, 1, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xfe, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xff, 0, 0, 0, 0, 0, &CDetourDis::CopyFF },
    { 0 }
};

const CDetourDis::COPYENTRY CDetourDis::s_rceCopyTable0F [257] =
{
    { 0x00, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x01, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x02, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x03, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x04, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x05, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x06, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x07, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x08, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x09, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x0a, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x0b, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x0c, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x0d, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x0e, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x0f, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x10, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x11, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x12, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x13, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x14, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x15, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x16, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x17, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x18, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x19, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x1a, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x1b, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x1c, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x1d, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x1e, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x1f, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x20, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x21, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x22, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x23, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x24, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x25, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x26, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x27, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x28, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x29, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x2a, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x2b, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x2c, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x2d, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x2e, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x2f, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x30, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x31, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x32, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x33, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x34, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x35, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x36, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x37, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x38, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x39, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x3a, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x3b, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x3c, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x3d, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x3e, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x3f, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x40, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x41, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x42, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x43, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x44, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x45, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x46, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x47, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x48, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x49, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x4a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x4b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x4c, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x4d, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x4e, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x4f, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x50, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x51, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x52, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x53, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x54, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x55, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x56, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x57, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x58, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x59, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x5a, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x5b, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x5c, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x5d, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x5e, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x5f, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x60, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x61, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x62, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x63, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x64, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x65, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x66, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x67, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x68, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x69, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x6a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x6b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x6c, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x6d, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x6e, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x6f, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x70, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x71, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x72, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x73, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x74, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x75, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x76, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x77, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0x78, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x79, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x7a, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x7b, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x7c, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x7d, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0x7e, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x7f, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x80, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x81, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x82, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x83, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x84, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x85, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x86, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x87, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x88, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x89, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x8a, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x8b, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x8c, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x8d, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x8e, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x8f, 5, 3, 0, 1, 0, &CDetourDis::CopyBytes },
    { 0x90, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x91, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x92, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x93, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x94, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x95, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x96, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x97, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x98, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x99, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x9a, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x9b, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x9c, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x9d, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x9e, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0x9f, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xa0, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa1, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa2, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa3, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xa4, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xa5, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xa6, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xa7, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xa8, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xa9, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xaa, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xab, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xac, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xad, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xae, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xaf, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb0, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb1, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb2, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb3, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb4, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb5, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb6, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb7, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xb8, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xb9, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xba, 3, 3, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xbb, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xbc, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xbd, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xbe, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xbf, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc0, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc1, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc2, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xc3, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xc4, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xc5, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xc6, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xc7, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xc8, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xc9, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xca, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xcb, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xcc, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xcd, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xce, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xcf, 2, 2, 0, 0, 0, &CDetourDis::CopyBytes },
    { 0xd0, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xd1, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd2, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd3, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd4, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xd5, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd6, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xd7, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xd8, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xd9, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xda, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xdb, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xdc, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xdd, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xde, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xdf, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xe0, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xe1, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xe2, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xe3, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xe4, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xe5, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xe6, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xe7, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xe8, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xe9, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xea, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xeb, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xec, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xed, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xee, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xef, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xf0, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xf1, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xf2, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xf3, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xf4, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xf5, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xf6, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xf7, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xf8, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xf9, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xfa, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xfb, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0xfc, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xfd, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xfe, 2, 2, 1, 0, 0, &CDetourDis::CopyBytes },
    { 0xff, 1, 1, 0, 0, 0, &CDetourDis::Invalid },
    { 0 }
};
