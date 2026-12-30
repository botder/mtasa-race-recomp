/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        xml/CXMLAttributesImpl.cpp
*  PURPOSE:     XML attribute container class
*
*****************************************************************************/

#include "CXMLAttributesImpl.h"
#include "CXMLString.h"

#include <stdarg.h>
#include <stdio.h>

XERCES_CPP_NAMESPACE_USE

using std::list;

CXMLAttributesImpl::CXMLAttributesImpl ( DOMElement* pNode )
{
    // Init
    m_bCanRemoveFromList = true;
    m_pNode = pNode;
    m_pNodeMap = pNode->getAttributes ();

    // Create the attributes
    CreateAttributes ();
}


CXMLAttributesImpl::~CXMLAttributesImpl ( void )
{
    DeleteAll ();
}


void CXMLAttributesImpl::CreateAttributes ( void )
{
    // Create a wrapper for every attribute of our node
    unsigned int uiCount = m_pNodeMap->getLength ();
    for ( unsigned int i = 0; i < uiCount; i++ )
    {
        DOMNode* pNode = m_pNodeMap->item ( i );
        if ( pNode && pNode->getNodeType () == DOMNode::ATTRIBUTE_NODE )
        {
            CreateAttribute ( static_cast < DOMAttr* > ( pNode ) );
        }
    }
}


CXMLAttributeImpl* CXMLAttributesImpl::CreateAttribute ( DOMAttr* pAttribute )
{
    return new CXMLAttributeImpl ( this, pAttribute );
}


unsigned int CXMLAttributesImpl::Count ( void )
{
    return static_cast < unsigned int > ( m_Attributes.size () );
}


CXMLAttribute* CXMLAttributesImpl::Get ( unsigned int uiIndex )
{
    // Find the given index in the list
    unsigned int uiTemp = 0;
    list < CXMLAttributeImpl* > ::iterator iter;
    for ( iter = m_Attributes.begin (); iter != m_Attributes.end (); iter++ )
    {
        if ( uiTemp == uiIndex )
        {
            return *iter;
        }

        ++uiTemp;
    }

    // Couldn't find it
    return NULL;
}


CXMLAttribute* CXMLAttributesImpl::Find ( const char* szName )
{
    CXMLString Name ( szName );

    // Find the attribute with the given name
    list < CXMLAttributeImpl* > ::iterator iter;
    for ( iter = m_Attributes.begin (); iter != m_Attributes.end (); iter++ )
    {
        const XMLCh* szTemp = (*iter)->GetAttribute ()->getName ();
        if ( XMLString::compareIString ( Name, szTemp ) == 0 )
        {
            return *iter;
        }
    }

    // Couldn't find it
    return NULL;
}


void CXMLAttributesImpl::Set ( const char* szName, const char* szValue )
{
    CXMLString Name ( szName );
    CXMLString Value ( szValue );
    m_pNode->setAttribute ( Name, Value );
}


void CXMLAttributesImpl::Set ( const char* szName, bool bValue )
{
    // Convert to string and set it
    char szBuffer [2];
    szBuffer [1] = 0;
    szBuffer [0] = bValue ? '1' : '0';
    Set ( szName, szBuffer );
}


void CXMLAttributesImpl::Set ( const char* szName, int iValue )
{
    // Convert to string and set it
    char szBuffer [40];
    sprintf ( szBuffer, "%i", iValue );
    Set ( szName, szBuffer );
}


void CXMLAttributesImpl::Set ( const char* szName, unsigned int uiValue )
{
    // Convert to string and set it
    char szBuffer [40];
    sprintf ( szBuffer, "%u", uiValue );
    Set ( szName, szBuffer );
}


void CXMLAttributesImpl::Set ( const char* szName, float fValue )
{
    // Convert to string and set it
    char szBuffer [40];
    sprintf ( szBuffer, "%f", fValue );
    Set ( szName, szBuffer );
}


void CXMLAttributesImpl::Setf ( const char* szName, const char* szFormat, ... )
{
    // Convert the formatted string to a string (MAX 1024 BYTES) and set it
    char szBuffer [1024];
    va_list va;
    va_start ( va, szFormat );
    vsprintf ( szBuffer, szFormat, va );
    va_end ( va );
    Set ( szName, szBuffer );
}


void CXMLAttributesImpl::Delete ( CXMLAttribute* pAttribute )
{
    delete pAttribute;
}


void CXMLAttributesImpl::DeleteAll ( void )
{
    // Don't let the attributes remove themselves from this list
    m_bCanRemoveFromList = false;

    // Delete each item in the list
    list < CXMLAttributeImpl* > ::iterator iter;
    for ( iter = m_Attributes.begin (); iter != m_Attributes.end (); iter++ )
    {
        delete *iter;
    }

    // Clear the list
    m_Attributes.clear ();
    m_bCanRemoveFromList = true;
}


DOMElement* CXMLAttributesImpl::GetNode ( void )
{
    return m_pNode;
}


void CXMLAttributesImpl::DeleteWrapper ( void )
{
    // Don't let the attributes remove themselves from this list
    m_bCanRemoveFromList = false;

    // Delete each wrapper item in the list
    list < CXMLAttributeImpl* > ::iterator iter;
    for ( iter = m_Attributes.begin (); iter != m_Attributes.end (); iter++ )
    {
        (*iter)->DeleteWrapper ();
    }

    // Clear the list
    m_Attributes.clear ();
    m_bCanRemoveFromList = true;

    // Delete us
    delete this;
}


CXMLAttributeImpl* CXMLAttributesImpl::AddToList ( CXMLAttributeImpl* pAttribute )
{
    m_Attributes.push_back ( pAttribute );
    return pAttribute;
}


void CXMLAttributesImpl::RemoveFromList ( CXMLAttributeImpl* pAttribute )
{
    if ( m_bCanRemoveFromList )
    {
        m_Attributes.remove ( pAttribute );
    }
}


// Dropped by the linker, so not in the program. It stands in for an unknown unused function, see "Inferred parts" in README.md.
int UnusedAdd ( int a )
{
    a += 103;
    return a;
}
