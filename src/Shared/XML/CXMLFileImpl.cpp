/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll and server/MTA Server.exe
*  FILE:        Shared/XML/CXMLFileImpl.cpp
*  PURPOSE:     XML file class
*
*****************************************************************************/

#include "CXMLFileImpl.h"
#include "CXMLNodeImpl.h"
#include "CXMLString.h"

#include <xercesc/framework/LocalFileFormatTarget.hpp>

#include <string.h>

XERCES_CPP_NAMESPACE_USE

CXMLFileImpl::CXMLFileImpl ( const char* szFilename )
{
    // Init
    m_pDocument = NULL;
    m_pRootNode = NULL;
    m_bBuilderOwnsDocument = false;
    m_errLastError = CXMLErrorCodes::NoError;
    m_szLastError [0] = 0;

    // Set the filename
    if ( szFilename )
    {
        m_szFilename = new char [strlen ( szFilename ) + 1];
        strcpy ( m_szFilename, szFilename );
    }
    else
    {
        m_szFilename = NULL;
    }

    // Create the builder
    m_pImplementation = DOMImplementationRegistry::getDOMImplementation ( CXMLString ( "LS" ) );
    m_pBuilder = m_pImplementation->createDOMBuilder ( DOMImplementationLS::MODE_SYNCHRONOUS, 0 );

    // Set its features
    if ( m_pBuilder->canSetFeature ( XMLUni::fgDOMValidation, true ) )
        m_pBuilder->setFeature ( XMLUni::fgDOMValidation, true );
    if ( m_pBuilder->canSetFeature ( XMLUni::fgDOMNamespaces, true ) )
        m_pBuilder->setFeature ( XMLUni::fgDOMNamespaces, true );
    if ( m_pBuilder->canSetFeature ( XMLUni::fgDOMDatatypeNormalization, true ) )
        m_pBuilder->setFeature ( XMLUni::fgDOMDatatypeNormalization, true );
}


CXMLFileImpl::~CXMLFileImpl ( void )
{
    // Delete our wrappers
    ClearWrapperTree ();

    // Delete the document and the builder
    if ( m_pDocument )
    {
        if ( m_bBuilderOwnsDocument )
            m_pBuilder->resetDocumentPool ();
        else
            m_pDocument->release ();

        m_pDocument = NULL;
    }

    delete m_pBuilder;

    // Delete the filename
    if ( m_szFilename )
    {
        delete [] m_szFilename;
    }
}


const char* CXMLFileImpl::GetFilename ( void )
{
    return m_szFilename;
}


void CXMLFileImpl::SetFilename ( const char* szFilename )
{
    // Delete the old filename. The original uses the scalar delete here
    if ( m_szFilename )
    {
        delete m_szFilename;
        m_szFilename = NULL;
    }

    // Store the new one
    if ( szFilename )
    {
        m_szFilename = new char [strlen ( szFilename ) + 1];
        strcpy ( m_szFilename, szFilename );
    }
}


bool CXMLFileImpl::Parse ( void )
{
    // Do we have a filename?
    if ( m_szFilename )
    {
        // Reset previous file
        Reset ();

        // Parse from the current file
        bool bErrors = false;
        try
        {
            m_pDocument = m_pBuilder->parseURI ( m_szFilename );
            if ( m_pDocument )
            {
                // Build our wrapper
                m_bBuilderOwnsDocument = true;
                BuildWrapperTree ();
                m_errLastError = CXMLErrorCodes::NoError;
            }
            else
            {
                bErrors = true;
            }
        }
        catch ( const XMLException& )
        {
            SetLastError ( CXMLErrorCodes::OtherError, "TODO" );
            bErrors = true;
        }

        return !bErrors;
    }

    // No filename specified
    SetLastError ( CXMLErrorCodes::NoFileSpecified, "No file specified" );
    return false;
}


bool CXMLFileImpl::Write ( void )
{
    // Got anything to write?
    if ( m_pDocument && m_pRootNode )
    {
        // Create the writer and set its features
        DOMWriter* pWriter = m_pImplementation->createDOMWriter ();
        if ( pWriter->canSetFeature ( XMLUni::fgDOMWRTDiscardDefaultContent, true ) )
            pWriter->setFeature ( XMLUni::fgDOMWRTDiscardDefaultContent, true );
        if ( pWriter->canSetFeature ( XMLUni::fgDOMWRTFormatPrettyPrint, true ) )
            pWriter->setFeature ( XMLUni::fgDOMWRTFormatPrettyPrint, true );

        // Write to our file
        XMLFormatTarget* pTarget = new LocalFileFormatTarget ( m_szFilename );
        bool bSuccess = false;
        try
        {
            pWriter->writeNode ( pTarget, *m_pRootNode->GetNode () );
            bSuccess = true;
        }
        catch ( const XMLException& e )
        {
            char* szMessage = XMLString::transcode ( e.getMessage () );
            XMLString::release ( &szMessage );
        }
        catch ( const DOMException& e )
        {
            char* szMessage = XMLString::transcode ( e.msg );
            XMLString::release ( &szMessage );
        }

        // Clean up
        delete pWriter;
        delete pTarget;

        return bSuccess;
    }

    return false;
}


void CXMLFileImpl::Clear ( void )
{
    if ( m_pRootNode )
    {
        delete m_pRootNode;
        m_pRootNode = NULL;
    }
}


void CXMLFileImpl::Reset ( void )
{
    // Clear our wrapper tree
    ClearWrapperTree ();

    // Delete our document
    if ( m_pDocument )
    {
        if ( m_bBuilderOwnsDocument )
            m_pBuilder->resetDocumentPool ();
        else
            m_pDocument->release ();

        m_pDocument = NULL;
    }
}


CXMLNode* CXMLFileImpl::CreateRootNode ( const char* szTagName )
{
    // Make sure we have a document
    if ( !m_pDocument )
    {
        m_pDocument = m_pImplementation->createDocument ();
        m_bBuilderOwnsDocument = false;
    }

    // Create the root node if we don't have one yet
    if ( !m_pRootNode )
    {
        DOMElement* pElement = m_pDocument->createElement ( CXMLString ( szTagName ) );
        m_pDocument->appendChild ( pElement );
        m_pRootNode = new CXMLNodeImpl ( this, NULL, pElement );
        return m_pRootNode;
    }

    return NULL;
}


CXMLNode* CXMLFileImpl::GetRootNode ( void )
{
    return m_pRootNode;
}


CXMLErrorCodes::Code CXMLFileImpl::GetLastError ( char* szBuffer, unsigned int uiBufferSize )
{
    // Copy the last error string if there is enough space for it
    if ( szBuffer )
    {
        if ( strlen ( m_szLastError ) < uiBufferSize )
            strcpy ( szBuffer, m_szLastError );
        else
            szBuffer [0] = 0;
    }

    return m_errLastError;
}


void CXMLFileImpl::SetLastError ( CXMLErrorCodes::Code errCode, const char* szDescription )
{
    // Set the code and the string
    m_errLastError = errCode;
    strcpy ( m_szLastError, szDescription );
}


DOMDocument* CXMLFileImpl::GetDocument ( void )
{
    return m_pDocument;
}


void CXMLFileImpl::SetRootNode ( CXMLNodeImpl* pNode )
{
    m_pRootNode = pNode;
}


void CXMLFileImpl::BuildWrapperTree ( void )
{
    // Clear the previous tree
    ClearWrapperTree ();

    // Grab the root element
    DOMElement* pElement = m_pDocument->getDocumentElement ();
    if ( pElement )
    {
        // Create the wrapper for it and build all sub-nodes
        m_pRootNode = new CXMLNodeImpl ( this, NULL, pElement );
        BuildSubElements ( m_pRootNode );
    }
}


void CXMLFileImpl::BuildSubElements ( CXMLNodeImpl* pNode )
{
    // Grab the node
    DOMElement* pElement = pNode->GetNode ();
    if ( pElement )
    {
        // Iterate the children
        DOMNodeList* pChildren = pElement->getChildNodes ();
        unsigned int uiCount = pChildren->getLength ();
        for ( unsigned int i = 0; i < uiCount; i++ )
        {
            // Create a wrapper for every element and build its sub-nodes
            DOMNode* pChild = pChildren->item ( i );
            if ( pChild->getNodeType () == DOMNode::ELEMENT_NODE )
            {
                CXMLNodeImpl* pChildNode = new CXMLNodeImpl ( this, pNode, static_cast < DOMElement* > ( pChild ) );
                BuildSubElements ( pChildNode );
            }
        }
    }
}


void CXMLFileImpl::ClearWrapperTree ( void )
{
    // Delete the previous wrapper tree
    if ( m_pRootNode )
    {
        m_pRootNode->DeleteWrapper ();
        m_pRootNode = NULL;
    }
}
