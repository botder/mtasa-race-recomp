/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CExceptionInformation_Impl.h
*  PURPOSE:     Header file for exception information parser class
*  DEVELOPERS:  Christian Myhre Lundheim <>
*               Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#ifndef __CEXCEPTIONINFORMATION_IMPL_H
#define __CEXCEPTIONINFORMATION_IMPL_H

#include "sdk/core/CExceptionInformation.h"
#include <windows.h>

class CExceptionInformation_Impl : public CExceptionInformation
{
public:
                            CExceptionInformation_Impl  ( void );
                            ~CExceptionInformation_Impl ( void );

    inline unsigned int     GetCode                     ( void )            { return m_uiCode; };
    inline void*            GetOffset                   ( void )            { return m_pOffset; };
    inline void*            GetReferencingOffset        ( void )            { return m_pReferencingOffset; };

    inline unsigned long    GetEAX                      ( void )            { return m_ulEAX; };
    inline unsigned long    GetEBX                      ( void )            { return m_ulEBX; };
    inline unsigned long    GetECX                      ( void )            { return m_ulECX; };
    inline unsigned long    GetEDX                      ( void )            { return m_ulEDX; };
    inline unsigned long    GetESI                      ( void )            { return m_ulESI; };
    inline unsigned long    GetESP                      ( void )            { return m_ulESP; };

    void                    Set                         ( unsigned int iCode, _EXCEPTION_POINTERS* pException );

private:
    unsigned int            m_uiCode;
    void*                   m_pOffset;
    void*                   m_pReferencingOffset;
    unsigned long           m_ulEAX;
    unsigned long           m_ulEBX;
    unsigned long           m_ulECX;
    unsigned long           m_ulEDX;
    unsigned long           m_ulESI;
    unsigned long           m_ulESP;
};

#endif
