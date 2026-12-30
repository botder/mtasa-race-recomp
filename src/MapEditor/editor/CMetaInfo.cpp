#include "StdInc.h"

CMetaInfo::CMetaInfo ( void )
{
    m_ulUnknown0 = 0;
    m_szAuthor = NULL;
    m_szDescription = NULL;
    m_szVersion = NULL;
}


void CMetaInfo::Save ( CXMLNode* pNode )
{
    CXMLNode* pMeta = pNode->CreateSubNode ( "meta" );

    if ( m_szAuthor && strlen ( m_szAuthor ) > 0 )
    {
        pMeta->CreateSubNode ( "author" )->SetTagContent ( m_szAuthor );
    }

    if ( m_szDescription && strlen ( m_szDescription ) > 0 )
    {
        pMeta->CreateSubNode ( "description" )->SetTagContent ( m_szDescription );
    }

    if ( m_szVersion && strlen ( m_szVersion ) > 0 )
    {
        pMeta->CreateSubNode ( "version" )->SetTagContent ( m_szVersion );
    }
}


void CMetaInfo::Reset ( void )
{
    m_ulUnknown0 = 0;

    if ( m_szAuthor )
    {
        delete m_szAuthor;
        m_szAuthor = NULL;
    }

    if ( m_szDescription )
    {
        delete m_szDescription;
        m_szDescription = NULL;
    }

    if ( m_szVersion )
    {
        delete m_szVersion;
        m_szVersion = NULL;
    }
}


void CMetaInfo::SetAuthor ( const char* szAuthor )
{
    if ( m_szAuthor )
    {
        delete [] m_szAuthor;
        m_szAuthor = NULL;
    }

    if ( szAuthor )
    {
        m_szAuthor = new char [ strlen ( szAuthor ) + 1 ];
        strcpy ( m_szAuthor, szAuthor );
    }
}


void CMetaInfo::SetDescription ( const char* szDescription )
{
    if ( m_szDescription )
    {
        delete [] m_szDescription;
        m_szDescription = NULL;
    }

    if ( szDescription )
    {
        m_szDescription = new char [ strlen ( szDescription ) + 1 ];
        strcpy ( m_szDescription, szDescription );
    }
}


void CMetaInfo::SetVersion ( const char* szVersion )
{
    if ( m_szVersion )
    {
        delete [] m_szVersion;
        m_szVersion = NULL;
    }

    if ( szVersion )
    {
        m_szVersion = new char [ strlen ( szVersion ) + 1 ];
        strcpy ( m_szVersion, szVersion );
    }
}


bool CMetaInfo::LoadAuthor ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "author", 0 );
    if ( pSubNode )
    {
        char szBuffer [ 256 ] = "";
        pSubNode->GetTagContent ( szBuffer, 256 );
        SetAuthor ( szBuffer );
    }

    return true;
}


bool CMetaInfo::LoadDescription ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "description", 0 );
    if ( pSubNode )
    {
        char szBuffer [ 256 ] = "";
        pSubNode->GetTagContent ( szBuffer, 256 );
        SetDescription ( szBuffer );
    }

    return true;
}


bool CMetaInfo::LoadVersion ( CXMLNode* pNode )
{
    CXMLNode* pSubNode = pNode->FindSubNode ( "version", 0 );
    if ( pSubNode )
    {
        char szBuffer [ 256 ] = "";
        pSubNode->GetTagContent ( szBuffer, 256 );
        SetVersion ( szBuffer );
    }

    return true;
}


CMetaInfo::~CMetaInfo ( void )
{
    Reset ();
}


bool CMetaInfo::Load ( CXMLNode* pNode )
{
    if ( !LoadAuthor ( pNode ) )
    {
        return false;
    }

    if ( !LoadDescription ( pNode ) )
    {
        return false;
    }

    if ( !LoadVersion ( pNode ) )
    {
        return false;
    }

    return true;
}
