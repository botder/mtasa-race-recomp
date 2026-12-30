#include "StdInc.h"

CObjectBrowser* g_pObjectBrowser = NULL;


void CObjectBrowser::Callback_Escape ( CMenuPage* pPage )
{
    g_pObjectBrowser->Hide ();
}


void CObjectBrowser::Callback_Item ( CMenuItem* pItem )
{
    if ( pItem )
    {
        if ( g_pObjectBrowser->m_pObject )
        {
            unsigned long ulModelID = g_pObjectBrowser->m_pObject->GetModel ();
            if ( !g_pGame->GetModelInfo ( ulModelID )->IsValid () )
            {
                char szBuffer [ 255 ] = "";
                sprintf ( szBuffer, "Invalid model (%d)", ulModelID );
                g_pEditor->GetMessageBox ()->Show ( szBuffer, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
                return;
            }

            delete g_pObjectBrowser->m_pObject;
            g_pObjectBrowser->m_pObject = NULL;

            CEditorObject* pObject = g_pEditor->GetRaceEditor ()->GetData ()->CreateObject ( ulModelID );
            if ( pObject )
            {
                g_pEditor->GetRaceEditor ()->PlaceNew ( pObject );
                if ( g_pObjectBrowser->m_pMenu )
                {
                    g_pObjectBrowser->m_pMenu->Back ();
                }

                g_pObjectBrowser->Hide ();
            }
        }

        if ( g_pObjectBrowser->m_pVehicle )
        {
            unsigned short usModelID = g_pObjectBrowser->m_pVehicle->GetModel ();
            if ( !g_pGame->GetModelInfo ( usModelID )->IsValid () )
            {
                char szBuffer [ 255 ] = "";
                sprintf ( szBuffer, "Invalid vehicle model (%u)", usModelID );
                g_pEditor->GetMessageBox ()->Show ( szBuffer, 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
                return;
            }

            delete g_pObjectBrowser->m_pVehicle;
            g_pObjectBrowser->m_pVehicle = NULL;

            g_pObjectBrowser->m_pMenu->Back ();
            g_pObjectBrowser->Hide ();

            if ( g_pObjectBrowser->m_pfnVehicle )
            {
                g_pObjectBrowser->m_pfnVehicle ( usModelID );
                g_pObjectBrowser->m_pfnVehicle = NULL;
            }
        }
    }
}


void CObjectBrowser::Callback_Select ( CMenuPage* pPage, CMenuItem* pItem )
{
    float fDistance = 0;
    unsigned long ulModelID = reinterpret_cast < unsigned long > ( pItem->GetData () );
    if ( g_pGame->GetModelInfo ( ulModelID )->IsValid () )
    {
        if ( g_pObjectBrowser->m_pObject )
        {
            delete g_pObjectBrowser->m_pObject;
            g_pObjectBrowser->m_pObject = NULL;
        }

        if ( g_pObjectBrowser->m_pVehicle )
        {
            delete g_pObjectBrowser->m_pVehicle;
            g_pObjectBrowser->m_pVehicle = NULL;
        }

        if ( g_pObjectBrowser->m_iType == BROWSER_OBJECTS )
        {
            g_pObjectBrowser->m_pObject = g_pEditor->GetManager ()->GetObjectManager ()->Create ( ulModelID, 0xFFFFFFFF );
            fDistance = 5.0f;
        }
        else if ( g_pObjectBrowser->m_iType == BROWSER_VEHICLES )
        {
            CClientVehicle* pVehicle = g_pEditor->GetManager ()->GetVehicleManager ()->Create ( ulModelID, 0xFFFFFFFF );
            pVehicle->SetStreamable ( false );
            pVehicle->SetFrozen ( true );
            g_pObjectBrowser->m_pVehicle = pVehicle;

            CBoundingBox* pBoundingBox = pVehicle->GetBoundingBox ();
            if ( pBoundingBox )
            {
                fDistance = pBoundingBox->fRadius + 5.0f;
            }
        }

        // Put it in front of the camera
        CVector vecSource, vecTarget;
        g_pEditor->GetManager ()->GetCamera ()->GetView ( vecSource, vecTarget );
        CVector vecDirection ( vecTarget.fX - vecSource.fX, vecTarget.fY - vecSource.fY, vecTarget.fZ - vecSource.fZ );
        vecDirection.Normalize ();
        CVector vecPosition ( vecDirection.fX * fDistance + vecSource.fX, vecDirection.fY * fDistance + vecSource.fY, vecDirection.fZ * fDistance + vecSource.fZ );
        vecTarget.fX = vecPosition.fX;
        vecTarget.fY = vecPosition.fY;
        vecTarget.fZ = vecPosition.fZ;
        vecPosition.fZ -= 0.7f;

        if ( g_pObjectBrowser->m_pObject )
        {
            CClientObject* pObject = g_pObjectBrowser->m_pObject;
            if ( pObject->GetBoundingBox () )
            {
                pObject->SetScale ( 2.0f / pObject->GetBoundingBox ()->fRadius );
            }

            pObject->SetPosition ( vecPosition );
        }
        else if ( g_pObjectBrowser->m_pVehicle )
        {
            g_pObjectBrowser->m_pVehicle->SetPosition ( vecPosition );
            g_pObjectBrowser->m_pVehicle->SetCollisionEnabled ( false );
        }

        g_pObjectBrowser->DoPulse ();
    }
}


CObjectBrowser::CObjectBrowser ( CClientManager* pManager )
{
    g_pObjectBrowser = this;

    m_pManager = pManager;

    m_pPage = new CMenuPage ( m_pManager, NULL, MENUPAGE_LIST );
    m_pPage->SetTitle ( "Object Browser" );
    m_pPage->SetEscapeCallback ( Callback_Escape );
    m_pPage->SetSelectCallback ( Callback_Select );

    m_bActive = false;
    m_szFilename = NULL;
    m_pObject = NULL;
    m_pVehicle = NULL;
    m_iRotation = 0;
    m_pfnVehicle = NULL;
    m_szError [ 0 ] = 0;
    m_fViewportWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    m_fViewportHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );
    m_iLastSelected = 0;
    m_szLastFilename [ 0 ] = 0;
}


CObjectBrowser::~CObjectBrowser ( void )
{
    if ( m_bActive )
    {
        g_pMultiplayer->Unknown0C ( false );
        g_pGame->GetHud ()->Disable ( false );
    }

    if ( m_pObject )
    {
        delete m_pObject;
        m_pObject = NULL;
    }

    if ( m_pVehicle )
    {
        delete m_pVehicle;
        m_pVehicle = NULL;
    }

    if ( m_szFilename )
    {
        delete m_szFilename;
        m_szFilename = NULL;
    }

    delete m_pPage;
    g_pObjectBrowser = NULL;
}


bool CObjectBrowser::ParseLine ( const char* szLine, int iLine )
{
    unsigned int uiLength = strlen ( szLine );
    if ( uiLength > 0 )
    {
        char* szCopy = new char [ strlen ( szLine ) + 1 ];
        strcpy ( szCopy, szLine );

        char* szID = strtok ( szCopy, " " );
        char* szName = strtok ( NULL, "\0" );

        if ( ( m_iType == BROWSER_OBJECTS && ( !szID || !szName ) ) || ( m_iType == BROWSER_VEHICLES && !szID ) )
        {
            delete [] szCopy;
            sprintf ( m_szError, "syntax error at line %i", iLine );
            return false;
        }

        unsigned long ulModelID = atoi ( szID );
        if ( !ulModelID )
        {
            delete [] szCopy;
            sprintf ( m_szError, "invalid model id specified at line %i", iLine );
            return false;
        }

        CMenuItem* pItem = m_pPage->AddItem ( Callback_Item );
        if ( m_iType == BROWSER_VEHICLES )
        {
            pItem->SetText ( g_pGame->GetModelInfo ( ulModelID )->GetNameIfVehicle () );
        }
        else
        {
            pItem->SetText ( szName );
        }

        pItem->SetData ( reinterpret_cast < void* > ( ulModelID ) );
        delete [] szCopy;
        return true;
    }

    return true;
}


bool CObjectBrowser::Load ( const char* szFilename )
{
    m_pPage->DeleteAll ();

    FILE* pFile = fopen ( szFilename, "r" );
    if ( pFile )
    {
        int iLength = 0;
        int iLine = 1;
        char szLine [ 64 ];
        memset ( szLine, 0, sizeof ( szLine ) );
        bool bComment = false;
        while ( !feof ( pFile ) )
        {
            if ( iLength < 63 )
            {
                int iChar = fgetc ( pFile );
                if ( feof ( pFile ) )
                {
                    break;
                }

                iLength++;
                if ( iChar == '\n' )
                {
                    iLine++;
                    if ( !ParseLine ( szLine, iLine ) )
                    {
                        fclose ( pFile );
                        return false;
                    }

                    memset ( szLine, 0, sizeof ( szLine ) );
                    iLength = 0;
                    bComment = false;
                }
                else if ( iChar == '#' )
                {
                    bComment = true;
                }
                else if ( !bComment )
                {
                    szLine [ iLength - 1 ] = iChar;
                }
            }
            else
            {
                fclose ( pFile );
                sprintf ( m_szError, "line %i exceeds 63 characters", iLine );
                return false;
            }
        }

        if ( iLength > 0 )
        {
            iLine++;
            ParseLine ( szLine, iLine );
        }

        fclose ( pFile );
        return true;
    }

    strcpy ( m_szError, "couldn't open file" );
    return false;
}


bool CObjectBrowser::Show ( CMenu* pMenu, const char* szFilename, int iType, const char* szTitle )
{
    m_pMenu = pMenu;

    if ( szTitle )
    {
        m_pPage->SetTitle ( szTitle );
    }

    if ( iType == BROWSER_OBJECTS )
    {
        g_pEditor->GetMessageBox ()->Show ( "To use an object, press enter. To exit the browser press escape", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }
    else if ( iType == BROWSER_VEHICLES )
    {
        g_pEditor->GetMessageBox ()->Show ( "To use a vehicle, press enter. To exit the browser press escape", 5000, 0xAA80FFFF, 0xFF000000, 0.035f );
    }

    m_iType = iType;
    g_pMultiplayer->SetAmbientColor ( 0, 0, 0, 0x55, 0x55, 0x55 );

    if ( !m_bActive )
    {
        if ( m_szFilename )
        {
            delete m_szFilename;
            m_szFilename = NULL;
        }

        m_szFilename = new char [ strlen ( szFilename ) + 1 ];
        strcpy ( m_szFilename, szFilename );

        if ( Load ( szFilename ) )
        {
            g_pGame->GetHud ()->Disable ( true );
            g_pMultiplayer->Unknown0C ( true );
            g_pEditor->GetRaceEditor ()->Disable ();
            m_bActive = true;
            pMenu->SetPage ( m_pPage );
            m_pPage->SetMenu ( pMenu );

            // Return to the last item when the same file is shown again
            if ( strcmp ( szFilename, m_szLastFilename ) == 0 )
            {
                m_pPage->SelectIndex ( m_iLastSelected );
            }
            else
            {
                strcpy ( m_szLastFilename, szFilename );
            }

            return true;
        }
        else
        {
            Hide ();
            return false;
        }
    }

    return true;
}


void CObjectBrowser::Render ( void )
{
}


void CObjectBrowser::DoPulse ( void )
{
    if ( m_bActive )
    {
        CVector vecPosition ( -2377.0f, -1636.0f, 700.0f );
        CVector vecLookAt ( 0.0f, 0.0f, 720.0f );
        g_pEditor->GetManager ()->GetCamera ()->SetView ( &vecPosition, &vecLookAt );
    }

    if ( m_bActive && m_pObject )
    {
        CVector vecPosition;
        m_pObject->GetPosition ( vecPosition );
        CVector vecNewPosition = vecPosition;
        m_pObject->SetPosition ( vecNewPosition );
        m_pObject->SetRotationDegrees ( m_iRotation, 0, 0 );

        // F10 writes the object to a file
        static bool bKeyDown = false;
        if ( GetAsyncKeyState ( VK_F10 ) & 0x80000000 )
        {
            if ( !bKeyDown )
            {
                bKeyDown = true;

                FILE* pFile = fopen ( "output_objects.models", "a+" );
                if ( pFile )
                {
                    CMenuItem* pItem = m_pPage->GetSelected ();
                    if ( pItem )
                    {
                        unsigned short usModelID = m_pObject->GetModel ();
                        fprintf ( pFile, "%u %s\n", usModelID, pItem->GetText () );
                    }

                    fclose ( pFile );
                }
            }
        }
        else
        {
            bKeyDown = false;
        }
    }
    else if ( m_bActive && m_pVehicle )
    {
        CVector vecPosition;
        m_pVehicle->GetPosition ( vecPosition );
        m_pVehicle->SetPosition ( vecPosition );
        CVector vecRotation ( 0, 0, static_cast < float > ( m_iRotation ) );
        m_pVehicle->SetRotationDegrees ( vecRotation );
    }

    m_iRotation += 4;
    if ( m_iRotation >= 360 )
    {
        m_iRotation = 0;
    }
}


void CObjectBrowser::Hide ( void )
{
    if ( m_bActive )
    {
        m_iLastSelected = m_pPage->GetSelectedIndex ();
        g_pMultiplayer->ResetAmbientColor ();
        m_pMenu = NULL;
        g_pEditor->GetRaceEditor ()->GetCamera ()->SetLocked ( false );
        m_bActive = false;
        g_pMultiplayer->Unknown0C ( false );

        if ( m_pObject )
        {
            delete m_pObject;
            m_pObject = NULL;
        }

        if ( m_pVehicle )
        {
            delete m_pVehicle;
            m_pVehicle = NULL;
        }

        if ( m_szFilename )
        {
            delete m_szFilename;
            m_szFilename = NULL;
        }

        g_pGame->GetHud ()->Disable ( false );
        g_pEditor->GetRaceEditor ()->Enable ();
    }
}


bool CObjectBrowser::IsActive ( void )
{
    return m_bActive;
}


void CObjectBrowser::SetVehicleCallback ( ObjectBrowserCallback pfnCallback )
{
    m_pfnVehicle = pfnCallback;
}
