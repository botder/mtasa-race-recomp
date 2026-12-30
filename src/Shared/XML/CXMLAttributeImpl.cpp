/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLAttributeImpl.cpp
*  PURPOSE:     XML attribute class
*
*****************************************************************************/

#include "CXMLAttributeImpl.h"
#include "CXMLAttributesImpl.h"
#include "CXMLString.h"

#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

XERCES_CPP_NAMESPACE_USE

// The assertion below has to stay on line 29,
// because the line number is compiled in
CXMLAttributeImpl::CXMLAttributeImpl ( CXMLAttributesImpl* pAttributes, DOMAttr* pAttribute )
{
    // Init
    m_pAttributes = pAttributes;
    m_pAttribute = pAttribute;

    // Add us to the list
    assert ( pAttributes != NULL );
    pAttributes->AddToList ( this );
}


CXMLAttributeImpl::~CXMLAttributeImpl ( void )
{
    if ( m_pAttributes )
    {
        // Remove the attribute from its node
        if ( m_pAttribute )
        {
            DOMElement* pNode = m_pAttributes->GetNode ();
            if ( pNode )
            {
                try
                {
                    pNode->removeAttributeNode ( m_pAttribute );
                    m_pAttribute->release ();
                    m_pAttribute = NULL;
                }
                catch ( const DOMException& )
                {
                }
            }
        }

        // Remove us from the list
        m_pAttributes->RemoveFromList ( this );
        m_pAttributes = NULL;
    }
}


void CXMLAttributeImpl::GetName ( char* szBuffer, unsigned int uiBufferSize )
{
    CXMLLocalString Name ( m_pAttribute->getName () );
    strncpy ( szBuffer, Name, uiBufferSize - 1 );
    szBuffer [uiBufferSize - 1] = 0;
}


void CXMLAttributeImpl::GetValue ( char* szBuffer, unsigned int uiBufferSize )
{
    CXMLLocalString Value ( m_pAttribute->getValue () );
    strncpy ( szBuffer, Value, uiBufferSize - 1 );
    szBuffer [uiBufferSize - 1] = 0;
}


void CXMLAttributeImpl::SetValue ( const char* szValue )
{
    m_pAttribute->setValue ( CXMLString ( szValue ) );
}


void CXMLAttributeImpl::SetValue ( bool bValue )
{
    // Convert to string and set it
    char szBuffer [2];
    szBuffer [1] = 0;
    szBuffer [0] = bValue ? '1' : '0';
    SetValue ( szBuffer );
}


void CXMLAttributeImpl::SetValue ( int iValue )
{
    // Convert to string and set it
    char szBuffer [40];
    _snprintf ( szBuffer, sizeof ( szBuffer ), "%i", iValue );
    SetValue ( szBuffer );
}


void CXMLAttributeImpl::SetValue ( unsigned int uiValue )
{
    // Convert to string and set it
    char szBuffer [40];
    _snprintf ( szBuffer, sizeof ( szBuffer ), "%u", uiValue );
    SetValue ( szBuffer );
}


void CXMLAttributeImpl::SetValue ( float fValue )
{
    // Convert to string and set it
    char szBuffer [40];
    _snprintf ( szBuffer, sizeof ( szBuffer ), "%f", fValue );
    SetValue ( szBuffer );
}


void CXMLAttributeImpl::SetValuef ( const char* szFormat, ... )
{
    // Convert the formatted string to a string (MAX 1024 BYTES) and set it
    char szBuffer [1024];
    va_list va;
    va_start ( va, szFormat );
    _vsnprintf ( szBuffer, sizeof ( szBuffer ), szFormat, va );
    va_end ( va );
    SetValue ( szBuffer );
}


DOMAttr* CXMLAttributeImpl::GetAttribute ( void )
{
    return m_pAttribute;
}


void CXMLAttributeImpl::DeleteWrapper ( void )
{
    // Prevent our destructor from deleting the attribute
    m_pAttribute = NULL;

    // Remove us from the list
    m_pAttributes->RemoveFromList ( this );
    m_pAttributes = NULL;

    // Delete us
    delete this;
}
