/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLNodeImpl.cpp
*  PURPOSE:     XML node class
*
*****************************************************************************/

#include "CXMLNodeImpl.h"
#include "CXMLFileImpl.h"
#include "CXMLString.h"

#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

XERCES_CPP_NAMESPACE_USE

using std::list;


CXMLNodeImpl::CXMLNodeImpl ( CXMLFileImpl* pFile, CXMLNodeImpl* pParent, DOMElement* pNode )
{
    // Init
    m_pFile = pFile;
    m_pParent = pParent;
    m_pNode = pNode;
    m_pDocument = pFile->GetDocument ();
    m_bCanRemoveFromList = true;
    m_pAttributes = new CXMLAttributesImpl ( pNode );

    // Add to parent list
    if ( m_pParent )
    {
        m_pParent->AddToList ( this );
    }
}


void CXMLNodeImpl::DeleteSubNode ( CXMLNode* pNode )
{
    delete pNode;
}


CXMLAttributes* CXMLNodeImpl::GetAttributes ( void )
{
    return m_pAttributes;
}


CXMLNode* CXMLNodeImpl::GetParent ( void )
{
    return m_pParent;
}


void CXMLNodeImpl::GetTagContent ( char* szBuffer, unsigned int uiBufferSize )
{
    CXMLLocalString Content ( m_pNode->getTextContent () );
    strncpy ( szBuffer, Content, uiBufferSize - 1 );
    szBuffer [uiBufferSize - 1] = 0;
}


bool CXMLNodeImpl::GetTagContent ( bool& bContent )
{
    // Must be a single character
    const XMLCh* szContent = m_pNode->getTextContent ();
    unsigned int uiLength = XMLString::stringLen ( szContent );
    if ( uiLength != 0 && uiLength < 2 )
    {
        if ( szContent [0] == '1' )
        {
            bContent = true;
            return true;
        }
        else if ( szContent [0] == '0' )
        {
            bContent = false;
            return true;
        }
    }

    return false;   // Invalid
}


bool CXMLNodeImpl::GetTagContent ( int& iContent )
{
    CXMLLocalString Content ( m_pNode->getTextContent () );
    long lValue;
    if ( !StringToLong ( Content, lValue ) )
        return false;

    // Check the range
    if ( lValue < INT_MIN || lValue > INT_MAX )
        return false;

    iContent = static_cast < int > ( lValue );
    return true;
}


bool CXMLNodeImpl::GetTagContent ( unsigned int& uiContent )
{
    CXMLLocalString Content ( m_pNode->getTextContent () );
    long lValue;
    if ( !StringToLong ( Content, lValue ) )
        return false;

    // Check the range
    if ( lValue < 0 || lValue > UINT_MAX )
        return false;

    uiContent = static_cast < unsigned int > ( lValue );
    return true;
}


bool CXMLNodeImpl::GetTagContent ( float& fContent )
{
    CXMLLocalString Content ( m_pNode->getTextContent () );
    fContent = static_cast < float > ( atof ( Content ) );
    return true;
}


void CXMLNodeImpl::SetTagContent ( const char* szContent )
{
    m_pNode->setTextContent ( CXMLString ( szContent ) );
}


void CXMLNodeImpl::SetTagContent ( bool bContent )
{
    // Convert to string and set it
    char szBuffer [2];
    szBuffer [1] = 0;
    szBuffer [0] = bContent ? '1' : '0';
    SetTagContent ( szBuffer );
}


void CXMLNodeImpl::SetTagContent ( int iContent )
{
    // Convert to string and set it
    char szBuffer [40];
    _snprintf ( szBuffer, sizeof ( szBuffer ), "%i", iContent );
    SetTagContent ( szBuffer );
}


void CXMLNodeImpl::SetTagContent ( unsigned int uiContent )
{
    // Convert to string and set it
    char szBuffer [40];
    _snprintf ( szBuffer, sizeof ( szBuffer ), "%u", uiContent );
    SetTagContent ( szBuffer );
}


void CXMLNodeImpl::SetTagContent ( float fContent )
{
    // Convert to string and set it
    char szBuffer [40];
    _snprintf ( szBuffer, sizeof ( szBuffer ), "%f", fContent );
    SetTagContent ( szBuffer );
}


void CXMLNodeImpl::SetTagContentf ( const char* szFormat, ... )
{
    // Convert the formatted string to a string (MAX 1024 BYTES) and set it
    char szBuffer [1024];
    va_list va;
    va_start ( va, szFormat );
    _vsnprintf ( szBuffer, sizeof ( szBuffer ), szFormat, va );
    va_end ( va );
    SetTagContent ( szBuffer );
}


DOMElement* CXMLNodeImpl::GetNode ( void )
{
    return m_pNode;
}


bool CXMLNodeImpl::StringToLong ( const char* szString, long& lValue )
{
    // Convert to string
    char szBuffer [33];
    char* pEnd;
    strncpy ( szBuffer, szString, sizeof ( szBuffer ) );
    lValue = strtol ( szBuffer, &pEnd, 0 );

    if ( errno == ERANGE )
    {
        return false;
    }
    else if ( pEnd == szBuffer )
    {
        return false;
    }

    return true;
}


unsigned int CXMLNodeImpl::GetSubNodeCount ( void )
{
    return static_cast < unsigned int > ( m_Children.size () );
}


void CXMLNodeImpl::GetTagName ( char* szBuffer, unsigned int uiBufferSize )
{
    CXMLLocalString TagName ( m_pNode->getTagName () );
    strncpy ( szBuffer, TagName, uiBufferSize - 1 );
    szBuffer [uiBufferSize - 1] = 0;
}


void CXMLNodeImpl::DeleteAllSubNodes ( void )
{
    // Don't let the nodes remove themselves from this list
    m_bCanRemoveFromList = false;

    // Delete each item in the list
    list < CXMLNodeImpl* > ::iterator iter;
    for ( iter = m_Children.begin (); iter != m_Children.end (); iter++ )
    {
        delete *iter;
    }

    // Clear the list
    m_bCanRemoveFromList = true;
    m_Children.clear ();
}


CXMLNode* CXMLNodeImpl::GetSubNode ( unsigned int uiIndex )
{
    // Find the given index in the list
    unsigned int uiTemp = 0;
    list < CXMLNodeImpl* > ::iterator iter;
    for ( iter = m_Children.begin (); iter != m_Children.end (); iter++ )
    {
        if ( uiIndex == uiTemp )
        {
            return *iter;
        }

        ++uiTemp;
    }

    // Couldn't find it
    return NULL;
}


CXMLNode* CXMLNodeImpl::FindSubNode ( const char* szTagName, unsigned int uiIndex )
{
    CXMLString TagName ( szTagName );

    // Find the item with the given name
    unsigned int uiTemp = 0;
    list < CXMLNodeImpl* > ::iterator iter;
    for ( iter = m_Children.begin (); iter != m_Children.end (); iter++ )
    {
        const XMLCh* szTemp = (*iter)->m_pNode->getTagName ();
        if ( XMLString::compareIString ( TagName, szTemp ) == 0 )
        {
            if ( uiTemp == uiIndex )
            {
                return *iter;
            }

            ++uiTemp;
        }
    }

    // Couldn't find it
    return NULL;
}


CXMLNodeImpl::~CXMLNodeImpl ( void )
{
    // Delete our children
    DeleteAllSubNodes ();

    // Delete our attributes
    if ( m_pAttributes )
    {
        delete m_pAttributes;
        m_pAttributes = NULL;
    }

    if ( m_pParent )
    {
        // Remove our node from the parent's node
        DOMElement* pParentNode = m_pParent->m_pNode;
        if ( pParentNode )
        {
            try
            {
                pParentNode->removeChild ( m_pNode );
                m_pNode->release ();
                m_pNode = NULL;
            }
            catch ( const DOMException& )
            {
            }
        }

        // Remove from parent list
        m_pParent->RemoveFromList ( this );
    }
    else if ( m_pNode )
    {
        // We are the root node, remove our node from the document
        DOMDocument* pDocument = m_pNode->getOwnerDocument ();
        if ( pDocument )
        {
            try
            {
                pDocument->removeChild ( m_pNode );
                m_pNode->release ();
                m_pNode = NULL;
            }
            catch ( const DOMException& )
            {
            }

            // NULL it in the file
            m_pFile->SetRootNode ( NULL );
        }
    }
}


void CXMLNodeImpl::DeleteWrapper ( void )
{
    // Don't let the nodes remove themselves from this list
    m_bCanRemoveFromList = false;

    // Delete each wrapper item in the list
    list < CXMLNodeImpl* > ::iterator iter;
    for ( iter = m_Children.begin (); iter != m_Children.end (); iter++ )
    {
        (*iter)->DeleteWrapper ();
    }

    // Clear the list
    m_bCanRemoveFromList = true;
    m_Children.clear ();

    // Delete our attribute wrappers
    m_pAttributes->DeleteWrapper ();
    m_pAttributes = NULL;

    // Prevent our destructor from deleting the node
    m_pNode = NULL;

    // Remove from parent list
    if ( m_pParent )
    {
        m_pParent->RemoveFromList ( this );
        m_pParent = NULL;
    }

    // Delete us
    delete this;
}


void CXMLNodeImpl::AddToList ( CXMLNodeImpl* pNode )
{
    m_Children.push_back ( pNode );
}


void CXMLNodeImpl::RemoveFromList ( CXMLNodeImpl* pNode )
{
    if ( m_bCanRemoveFromList )
    {
        m_Children.remove ( pNode );
    }
}


CXMLNode* CXMLNodeImpl::CreateSubNode ( const char* szTagName )
{
    // Create the element and add it to our node
    DOMElement* pElement = m_pDocument->createElement ( CXMLString ( szTagName ) );
    m_pNode->appendChild ( pElement );

    // Create and return the wrapper element
    return new CXMLNodeImpl ( m_pFile, this, pElement );
}
