#include "StdInc.h"

void CTestObjects::DoPulse ( void )
{
}


void CTestObjects::Reset ( void )
{
    m_List.clear ();
    m_pData->ReCreateObjects ();
}


CTestObjects::~CTestObjects ( void )
{
    Reset ();
}


CTestObjects::CTestObjects ( CClientManager* pManager, CEditorData* pData )
{
    m_pManager = pManager;
    m_pData = pData;
}


void CTestObjects::Start ( void )
{
    Reset ();

    list < CEditorElement* > ::iterator iter;
    CEditorElement* pElement = m_pData->First ( iter );
    while ( pElement )
    {
        if ( pElement->GetType () == ELEMENT_OBJECT )
        {
            m_List.push_back ( static_cast < CEditorObject* > ( pElement ) );
            pElement->SetVisible ( true );
        }

        pElement = m_pData->Next ( iter );
    }
}
