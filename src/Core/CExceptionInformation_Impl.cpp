/*****************************************************************************
*
*  PROJECT:     Multi Theft Auto v1.0
*  LICENSE:     See LICENSE in the top level directory
*  FILE:        core/CExceptionInformation_Impl.cpp
*  PURPOSE:     Exception information parser
*  DEVELOPERS:  Christian Myhre Lundheim <>
*               Derek Abdine <>
*
*  Multi Theft Auto is available from http://www.multitheftauto.com/
*
*****************************************************************************/

#include "StdInc.h"
#include "CExceptionInformation_Impl.h"

CExceptionInformation_Impl::CExceptionInformation_Impl ( void )
{
    m_uiCode = 0;
    m_pOffset = NULL;
    m_pReferencingOffset = NULL;
    m_ulEAX = 0;
    m_ulEBX = 0;
    m_ulECX = 0;
    m_ulEDX = 0;
    m_ulESI = 0;
    m_ulESP = 0;
}


CExceptionInformation_Impl::~CExceptionInformation_Impl ( void )
{
}


void CExceptionInformation_Impl::Set ( unsigned int iCode, _EXCEPTION_POINTERS* pException )
{
    m_uiCode = iCode;
    m_pOffset = pException->ExceptionRecord->ExceptionAddress;
    m_pReferencingOffset = reinterpret_cast < void* > ( pException->ContextRecord->Eax );
    // The original stores all registers in the same member.
    m_ulEAX = pException->ContextRecord->Eax;
    m_ulEAX = pException->ContextRecord->Ebx;
    m_ulEAX = pException->ContextRecord->Ecx;
    m_ulEAX = pException->ContextRecord->Edx;
    m_ulEAX = pException->ContextRecord->Esi;
    m_ulEAX = pException->ContextRecord->Esp;
}
