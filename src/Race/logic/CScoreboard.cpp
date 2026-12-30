/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, mods/race/Client.dll
*  FILE:        logic/CScoreboard.cpp
*  PURPOSE:     Player list that the tab key shows
*
*****************************************************************************/

#include "StdInc.h"

CScoreboard::CScoreboard ( CClientManager* pManager, CRanking* pRanking )
{
    m_pManager = pManager;
    m_pPlayerManager = pManager->GetPlayerManager ();
    m_pRanking = pRanking;

    m_fVerticalSize = 0.1f;
    m_fHorizontalSize = 0.0f;
    m_fResWidth = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportWidth () );
    m_fResHeight = static_cast < float > ( g_pCore->GetGraphics ()->GetViewportHeight () );
    m_iUnknown1C = static_cast < int > ( m_fResWidth / ( m_fResWidth * ( 1.0f / 110.0f ) + 50.0f ) );
    m_bShowRanking = false;
    m_bForced = false;
}


void CScoreboard::Hide ( void )
{
    if ( m_fVerticalSize > 0.2f )
    {
        float fHalfWidth = m_fResWidth * 0.5f;
        float fHalfHeight = m_fResHeight * 0.5f;
        float fHeight = ( static_cast < int > ( m_pManager->GetPlayerManager ()->Count () ) * 0.01f + 0.021f ) * m_fResHeight;
        float fWidth;
        if ( m_bShowRanking )
        {
            fWidth = m_fResWidth * 0.205f;
        }
        else
        {
            fWidth = m_fResWidth * 0.1325f;
        }

        CHud* pHud = g_pGame->GetHud ();
        float fBottom = fHalfHeight + fHeight * m_fVerticalSize;
        float fRight = fHalfWidth + fWidth * m_fHorizontalSize;
        float fLeft = fHalfWidth - fWidth * m_fHorizontalSize;
        float fTop = fHalfHeight - fHeight * m_fVerticalSize;
        pHud->Draw2DPolygon ( fLeft, fTop, fRight, fTop, fLeft, fBottom, fRight, fBottom, 0x78000000 );

        m_fVerticalSize -= 0.2f;
    }
    else if ( m_fHorizontalSize > 0.1f )
    {
        float fHalfWidth = m_fResWidth * 0.5f;
        float fHalfHeight = m_fResHeight * 0.5f;
        float fHeight = ( static_cast < int > ( m_pManager->GetPlayerManager ()->Count () ) * 0.01f + 0.021f ) * m_fResHeight;
        float fWidth;
        if ( m_bShowRanking )
        {
            fWidth = m_fResWidth * 0.205f;
        }
        else
        {
            fWidth = m_fResWidth * 0.1325f;
        }

        CHud* pHud = g_pGame->GetHud ();
        float fBottom = fHalfHeight + fHeight * m_fVerticalSize;
        float fRight = fHalfWidth + fWidth * m_fHorizontalSize;
        float fLeft = fHalfWidth - fWidth * m_fHorizontalSize;
        float fTop = fHalfHeight - fHeight * m_fVerticalSize;
        pHud->Draw2DPolygon ( fLeft, fTop, fRight, fTop, fLeft, fBottom, fRight, fBottom, 0x78000000 );

        m_fHorizontalSize -= 0.25f;
    }
}


void CScoreboard::Show ( void )
{
    float fHalfWidth = m_fResWidth * 0.5f;
    float fHalfHeight = m_fResHeight * 0.5f;
    char szNames [ 1024 ] = { 0 };
    char szPings [ 1024 ] = { 0 };
    char szRanks [ 1024 ] = { 0 };
    char szTimes [ 1024 ] = { 0 };
    int iPlayers = m_pManager->GetPlayerManager ()->Count ();
    bool bNotFirst = false;

    float fPlayers = static_cast < float > ( iPlayers );
    float fHeight = ( fPlayers * 0.0105f + 0.02f ) * m_fResHeight;
    float fWidth;
    if ( m_bShowRanking )
    {
        fWidth = m_fResWidth * 0.205f;
    }
    else
    {
        fWidth = m_fResWidth * 0.1325f;
    }

    // Background
    CHud* pHud = g_pGame->GetHud ();
    float fOffset = fPlayers * m_fResHeight * 0.0022f;
    float fBottom = fHeight * m_fVerticalSize + fOffset + fHalfHeight;
    float fRight = fHalfWidth + fWidth * m_fHorizontalSize;
    float fLeft = fHalfWidth - fWidth * m_fHorizontalSize;
    float fTop = fHalfHeight - fHeight * m_fVerticalSize + fOffset;
    pHud->Draw2DPolygon ( fLeft, fTop, fRight, fTop, fLeft, fBottom, fRight, fBottom, 0x78000000 );

    if ( m_fHorizontalSize < 1.0f )
    {
        m_fHorizontalSize += 0.25f;
        return;
    }

    if ( m_fVerticalSize < 1.0f )
    {
        m_fVerticalSize += 0.2f;
    }
    else
    {
        // Headings
        g_pCore->GetGraphics ()->BeginDrawing ();

        int iRows = iPlayers - 1;
        double dRows = iRows;
        int iTop = static_cast < int > ( fHalfHeight - m_fResHeight * 0.024 - m_fResHeight * dRows * 0.0095 );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.01f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFEBDDB2, "Player Name", 1.0f, 0 );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.21f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFEBDDB2, "Ping", 1.0f, 0 );
        if ( m_bShowRanking )
        {
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.26f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFEBDDB2, "Rank", 1.0f, 0 );
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.31f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFEBDDB2, "Time", 1.0f, 0 );
        }

        g_pCore->GetGraphics ()->EndDrawing ();

        // Line below the headings
        pHud = g_pGame->GetHud ();
        pHud->Draw2DPolygon ( ( fHalfWidth - fWidth ) + m_fResWidth * 0.01f,
                              fHalfHeight - iRows * m_fResHeight * 0.0094f,
                              fWidth + fHalfWidth - m_fResWidth * 0.01f,
                              fHalfHeight - iRows * m_fResHeight * 0.0094f,
                              ( fHalfWidth - fWidth ) + m_fResWidth * 0.01f,
                              m_fResHeight * 0.002f + ( fHalfHeight - iRows * m_fResHeight * 0.0094f ),
                              fWidth + fHalfWidth - m_fResWidth * 0.01f,
                              m_fResHeight * 0.002f + ( fHalfHeight - iRows * m_fResHeight * 0.0094f ),
                              0xFF008BE3 );

        g_pCore->GetGraphics ()->BeginDrawing ();

        list < CClientPlayer* > ::const_iterator iter = m_pPlayerManager->IterBegin ();
        for ( ; iter != m_pPlayerManager->IterEnd (); iter++ )
        {
            CClientPlayer* pPlayer = *iter;
            bool bDead = pPlayer->IsDead ();
            const char* szNick = pPlayer->GetNick ();

            char szPing [ 256 ] = { 0 };
            sprintf ( szPing, "%u", static_cast < CClientNetPlayer* > ( pPlayer )->GetPing () );

            if ( szNick )
            {
                char szName [ 255 ] = { 0 };
                if ( bDead && !m_bShowRanking )
                {
                    sprintf ( szName, "%s (dead)", szNick );
                }
                else
                {
                    sprintf ( szName, "%s", szNick );
                }

                if ( !bNotFirst )
                {
                    sprintf ( szNames, "%s", szName );
                }
                else
                {
                    sprintf ( szNames, "%s\n%s", szNames, szName );
                }
            }

            if ( !bNotFirst )
            {
                sprintf ( szPings, "%s", szPing );
            }
            else
            {
                sprintf ( szPings, "%s\n%s", szPings, szPing );
            }

            if ( m_bShowRanking )
            {
                char szRank [ 48 ];
                char szTime [ 192 ];
                SRankingEntry* pEntry = m_pRanking->Get ( pPlayer );
                if ( pEntry )
                {
                    if ( pEntry->ucRank == 0 && !bDead )
                    {
                        strcpy ( szRank, "?" );
                    }
                    else if ( bDead && ( pEntry->ulTime == 0 || pEntry->ucRank == 0 ) )
                    {
                        strcpy ( szRank, "NA" );
                    }
                    else
                    {
                        sprintf ( szRank, "%u", pEntry->ucRank );
                    }

                    if ( pEntry->ulTime == 0 )
                    {
                            strcpy ( szTime, "---" );
                    }
                    else if ( pEntry->ulTime >= 3600000 )
                    {
                            sprintf ( szTime, "59:59:99" );
                    }
                    else 
                    {
                            unsigned long ulMinutes = pEntry->ulTime / 60000;
                            unsigned long ulRest = pEntry->ulTime % 60000;
                            unsigned long ulSeconds = ulRest / 1000;
                            unsigned long ulHundredths = ulRest % 1000 / 10;
                            sprintf ( szTime, "%02u:%02u:%02u", ulMinutes, ulSeconds, ulHundredths );
                    }
                }
                else
                {
                    sprintf ( szRank, "?" );
                    strcpy ( szTime, "---" );
                }

                if ( bDead )
                {
                    strcat ( szTime, " (dead)" );
                }

                if ( !bNotFirst )
                {
                    sprintf ( szRanks, "%s", szRank );
                    sprintf ( szTimes, "%s", szTime );
                }
                else
                {
                    sprintf ( szRanks, "%s\n%s", szRanks, szRank );
                    sprintf ( szTimes, "%s\n%s", szTimes, szTime );
                }
            }

            bNotFirst = true;
        }

        iTop = static_cast < int > ( m_fResHeight * 0.01 + fHalfHeight - m_fResHeight * dRows * 0.0095 );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.01f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFFFFFFF, szNames, 1.0f, 0 );
        g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.21f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFFFFFFF, szPings, 1.0f, 0 );
        if ( m_bShowRanking )
        {
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.26f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFFFFFFF, szRanks, 1.0f, 0 );
            g_pCore->GetGraphics ()->DrawText ( static_cast < int > ( m_fResWidth * 0.31f + ( fHalfWidth - fWidth ) ), iTop, static_cast < int > ( m_fResWidth ), static_cast < int > ( m_fResHeight ), 0xFFFFFFFF, szTimes, 1.0f, 0 );
        }
    }

    g_pCore->GetGraphics ()->EndDrawing ();
}


void CScoreboard::DoPulse ( void )
{
    if ( m_bForced || ( GetAsyncKeyState ( VK_TAB ) && g_pGame->GetSystemState () == 9 ) )
    {
        Show ();
    }
    else
    {
        Hide ();
    }
}
