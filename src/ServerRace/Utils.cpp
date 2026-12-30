/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        Utils.cpp
*  PURPOSE:     Helper functions
*
*****************************************************************************/

#include <windows.h>
#include <winsock.h>
#include <stdio.h>
#include <string.h>
#include <new>
#include "Utils.h"
#include "CLogger.h"
#include <math.h>

LONGLONG g_lTimeCounts;


char* RemoveFormatCharacters ( char* szText )
{
    size_t sizeText = strlen ( szText );
    for ( size_t i = 0; i < sizeText; i++ )
    {
        if ( szText [i] == '%' || szText [i] == '\\' )
        {
            szText [i] = '_';
        }
    }

    return szText;
}


char* uppercase ( char* s )
{
    size_t sizeText = strlen ( s );
    for ( size_t i = 0; i < sizeText; i++ )
    {
        s [i] = toupper ( s [i] );
    }

    return s;
}


void RemoveUnprintable ( char* szText )
{
    if ( szText )
    {
        size_t sizeRemoved = 0;
        size_t sizeText = strlen ( szText );
        size_t i = 0;
        for ( ; i < sizeText; i++ )
        {
            char c = szText [i];
            if ( c >= 32 && c <= 126 )
            {
                szText [i - sizeRemoved] = c;
            }
            else
            {
                sizeRemoved++;
            }
        }

        szText [i - sizeRemoved] = 0;
    }
}


bool IsNumericString ( const char* szString )
{
    char szNumbers [] = "-1234567890";
    size_t sizeString = strlen ( szString );
    return strspn ( szString, szNumbers ) == sizeString;
}


void InitializeTime ( void )
{
    LARGE_INTEGER lFrequency;
    if ( QueryPerformanceFrequency ( &lFrequency ) )
    {
        g_lTimeCounts = lFrequency.QuadPart / 1000;
    }
    else
    {
        CLogger::ErrorPrintf ( "High-resolution frequency counter unsupported!\n" );
        ExitProcess ( 1 );
    }
}


unsigned long GetTime ( void )
{
    LARGE_INTEGER lPerf;
    QueryPerformanceCounter ( &lPerf );
    return static_cast < unsigned long > ( lPerf.QuadPart / g_lTimeCounts );
}


bool InitializeSockets ( void )
{
    WSADATA WSAData;
    if ( WSAStartup ( MAKEWORD ( 2, 2 ), &WSAData ) == SOCKET_ERROR )
    {
        WSACleanup ();
        return false;
    }

    return true;
}


bool CleanupSockets ( void )
{
    WSACleanup ();
    return true;
}


float DistanceBetweenPoints2D ( const CVector& vecPosition1, const CVector& vecPosition2 )
{
    float fDistanceX = vecPosition2.fX - vecPosition1.fX;
    float fDistanceY = vecPosition2.fY - vecPosition1.fY;
    return static_cast < float > ( sqrt ( fDistanceX * fDistanceX + fDistanceY * fDistanceY ) );
}


float DistanceBetweenPoints3D ( const CVector& vecPosition1, const CVector& vecPosition2 )
{
    float fDistanceX = vecPosition2.fX - vecPosition1.fX;
    float fDistanceY = vecPosition2.fY - vecPosition1.fY;
    float fDistanceZ = vecPosition2.fZ - vecPosition1.fZ;
    return static_cast < float > ( sqrt ( fDistanceX * fDistanceX + fDistanceY * fDistanceY + fDistanceZ * fDistanceZ ) );
}


bool IsPointNearPoint2D ( const CVector& vecPosition1, const CVector& vecPosition2, float fDistance )
{
    float fDistanceX = vecPosition2.fX - vecPosition1.fX;
    float fDistanceY = vecPosition2.fY - vecPosition1.fY;
    if ( sqrt ( fDistanceX * fDistanceX + fDistanceY * fDistanceY ) <= fDistance )
        return true;

    return false;
}


bool IsIn ( const char* szShortText, const char* szLongText )
{
    if ( szShortText && szLongText )
    {
        char* szShort = new char [ strlen ( szShortText ) + 1 ];
        char* szLong = new char [ strlen ( szLongText ) + 1 ];
        strcpy ( szShort, szShortText );
        strcpy ( szLong, szLongText );

        if ( strstr ( uppercase ( szLong ), uppercase ( szShort ) ) )
        {
            delete [] szShort;
            delete [] szLong;
            return true;
        }

        delete [] szShort;
        delete [] szLong;
    }

    return false;
}
