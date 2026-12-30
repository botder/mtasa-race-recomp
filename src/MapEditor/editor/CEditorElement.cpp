#include "StdInc.h"

CEditorElement::CEditorElement ( void )
{
    m_iType = ELEMENT_NONE;
    m_szName = NULL;

    g_pEditor->GetRaceEditor ()->SetModified ( true );
}


CEditorElement::~CEditorElement ( void )
{
    if ( m_szName )
    {
        delete [] m_szName;
        m_szName = NULL;
    }
}


char* CEditorElement::GetName ( char* szBuffer, unsigned int uiSize )
{
    if ( m_szName )
    {
        if ( strlen ( m_szName ) < uiSize )
        {
            return strcpy ( szBuffer, m_szName );
        }
        else if ( uiSize > 0 )
        {
            szBuffer [ 0 ] = 0;
            return szBuffer;
        }

        return NULL;
    }

    if ( uiSize > 0 )
    {
        szBuffer [ 0 ] = 0;
        return szBuffer;
    }

    return NULL;
}


void CEditorElement::SetName ( const char* szName )
{
    if ( m_szName )
    {
        delete [] m_szName;
        m_szName = NULL;
    }

    if ( szName )
    {
        m_szName = new char [ strlen ( szName ) + 1 ];
        if ( m_szName )
        {
            strcpy ( m_szName, szName );
        }
    }
}
