/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CAntiCheatDefinitions.cpp
*  PURPOSE:     Anti-cheat checks, read from the definitions file
*
*****************************************************************************/

#include "StdInc.h"
#include "CAntiCheatDefinitions.h"

// The original module is not optimized here, and most of it is protected with EXECryptor. The protected functions were
// recreated from their observed behaviour in a CPU emulator.
#pragma optimize ( "", off )

template < class T > static T ReadValue ( FILE* pFile )
{
    T Value = 0;
    fread ( &Value, sizeof ( T ), 1, pFile );
    return Value;
}


CAntiCheatCheck::CAntiCheatCheck ( void )
{
    m_ulType = 0;
    m_ulValueType = 0;
    m_ulAddress = 0;
    m_ulCompareFlags = 0;
    m_usOffset = 0;
    m_ucShift = 0;
    m_ulChecksumLength = 0;
    m_bJoinCheck = false;
    m_bPermanentCheck = false;
    m_bUnreadableExpected = false;
    m_bUnreadableAllowed = false;
    m_ulGameVersion = 0;
    m_usChecksumBlocks = 1;
    m_usChecksumGap = 0;
}


CAntiCheatCheck::CAntiCheatCheck ( const CAntiCheatCheck& Check )
{
    m_ulType = Check.m_ulType;
    m_ulValueType = Check.m_ulValueType;
    m_ulAddress = Check.m_ulAddress;
    m_ulCompareFlags = Check.m_ulCompareFlags;
    m_Values = Check.m_Values;
    m_usOffset = Check.m_usOffset;
    m_ucShift = Check.m_ucShift;
    m_ulChecksumLength = Check.m_ulChecksumLength;
    m_bJoinCheck = Check.m_bJoinCheck;
    m_bPermanentCheck = Check.m_bPermanentCheck;
    m_bUnreadableExpected = Check.m_bUnreadableExpected;
    // The original does not copy m_bUnreadableAllowed
    m_ulGameVersion = Check.m_ulGameVersion;
    m_usChecksumBlocks = Check.m_usChecksumBlocks;
    m_usChecksumGap = Check.m_usChecksumGap;
}


void CAntiCheatCheck::SetFlags ( unsigned long ulFlags )
{
    m_bJoinCheck = ( ulFlags & 1 ) != 0;
    m_bPermanentCheck = ( ulFlags & 2 ) != 0;
    m_bUnreadableExpected = ( ulFlags & 4 ) != 0;
    m_bUnreadableAllowed = ( ulFlags & 8 ) != 0;
}


CAntiCheatDefinitions::CAntiCheatDefinitions ( void )
{
    m_bLoaded = false;
    m_szFilename = NULL;
}


CAntiCheatDefinitions::~CAntiCheatDefinitions ( void )
{
    Clear ();
}


void CAntiCheatDefinitions::Clear ( void )
{
    ClearChecks ();
    if ( m_szFilename )
    {
        delete [] m_szFilename;
        m_szFilename = NULL;
    }
    m_bLoaded = false;
}


bool CAntiCheatDefinitions::Load ( const char* szFilename )
{
    Clear ();

    FILE* pFile = fopen ( szFilename, "rb" );
    if ( pFile )
    {
        bool bResult = Parse ( pFile );
        fclose ( pFile );
        if ( bResult )
        {
            m_szFilename = new char [ strlen ( szFilename ) + 1 ];
            strcpy ( m_szFilename, szFilename );
            m_bLoaded = true;
            return true;
        }
    }
    return false;
}


bool CAntiCheatDefinitions::Parse ( FILE* pFile )
{
    while ( !feof ( pFile ) )
    {
        long lPosition = ftell ( pFile );

        unsigned char ucType = 0xFF;
        fread ( &ucType, 1, 1, pFile );
        if ( feof ( pFile ) )
            break;

        // The types of records in the first 32 bytes are stored with 9 added
        if ( lPosition < 32 )
        {
            if ( ucType < 9 )
                return false;
            ucType -= 9;
        }

        unsigned char ucGameVersion = ReadValue < unsigned char > ( pFile );
        if ( ucGameVersion != 0 && ucGameVersion != 5 && ucGameVersion != 11 )
            return false;

        // The address is stored shifted to the left by one bit, with a filler byte in the middle. It is inverted if the lowest bit is set
        unsigned long ulAddress = 0;
        fread ( &ulAddress, 2, 1, pFile );
        unsigned char ucFiller = fgetc ( pFile );
        fread ( ( (char*) &ulAddress ) + 2, 2, 1, pFile );
        if ( ulAddress & 1 )
            ulAddress = ~ulAddress;
        ulAddress >>= 1;

        unsigned char ucFlags = ~fgetc ( pFile );
        if ( ucFlags < 0xA0 )
            return false;
        ucFlags -= 0xA0;

        unsigned char ucCount = fgetc ( pFile );
        if ( ucCount < 0x7C )
            return false;
        ucCount -= 0x7C;

        if ( ucType == CHECK_PATCH )
        {
            CAntiCheatPatch Patch;
            Patch.SetAddress ( ulAddress );
            Patch.SetGameVersion ( ucGameVersion );
            Patch.SetUnknown0 ( ReadValue < unsigned char > ( pFile ) );
            Patch.SetUnknown8 ( ReadValue < unsigned char > ( pFile ) );
            Patch.SetUnknownC ( ReadValue < unsigned char > ( pFile ) );
            m_Patches.push_back ( Patch );
        }
        else if ( ucType == CHECK_DATA )
        {
            CAntiCheatData Data;
            SAntiCheatData Contents;
            Contents.ulData [0] = 0;
            Contents.ulData [1] = 0;
            fread ( &Contents, sizeof ( Contents ), 1, pFile );
            Data.SetAddress ( ulAddress );
            Data.SetData ( Contents );
            m_Data.push_back ( Data );
        }
        else
        {
            CAntiCheatCheck Check;
            Check.SetType ( ucType );
            Check.SetAddress ( ulAddress );
            Check.SetCompareFlags ( ucFlags );
            Check.SetGameVersion ( ucGameVersion );

            unsigned char ucValueType = 0xFF;
            fread ( &ucValueType, 1, 1, pFile );
            if ( ucValueType > CAntiCheatCheck::VALUE_CHECKSUM )
                return false;

            if ( ucType == CHECK_POINTER )
            {
                Check.SetOffset ( ReadValue < unsigned short > ( pFile ) );
            }

            // The bytes of a value are stored in the order 2, 0, 3, 1, or 2, 3, 0, 1 if the first one is at least 0x9C.
            // They are inverted if the address is odd
            for ( int i = 0; i < ucCount; i++ )
            {
                unsigned char ucFirst = fgetc ( pFile );
                unsigned char uc0 = fgetc ( pFile );
                unsigned char uc3 = fgetc ( pFile );
                unsigned char uc1 = fgetc ( pFile );
                if ( ucFirst >= 0x9C )
                {
                    unsigned char ucTemp = uc0;
                    uc0 = uc3;
                    uc3 = ucTemp;
                }
                unsigned long ulValue = uc0;
                ulValue |= uc1 << 8;
                ulValue |= ucFirst << 16;
                ulValue |= uc3 << 24;
                if ( ulAddress & 1 )
                    ulValue = ~ulValue;
                Check.AddValue ( ulValue );
            }

            Check.SetValueType ( ucValueType );
            if ( ucValueType == CAntiCheatCheck::VALUE_BIT )
            {
                unsigned char ucShift = 0xFF;
                fread ( &ucShift, 1, 1, pFile );
                if ( ucShift > 31 )
                    return false;
                Check.SetShift ( ucShift );
            }
            else if ( ucValueType == CAntiCheatCheck::VALUE_CHECKSUM )
            {
                unsigned long ulLength = ReadValue < unsigned long > ( pFile );
                unsigned short usBlocks = ReadValue < unsigned short > ( pFile );
                unsigned short usGap = ReadValue < unsigned short > ( pFile );
                if ( usBlocks == 0 )
                    return false;
                Check.SetChecksumLength ( ulLength );
                Check.SetChecksumBlocks ( usBlocks );
                Check.SetChecksumGap ( usGap );
            }

            Check.SetFlags ( ReadValue < unsigned long > ( pFile ) );
            m_Checks.push_back ( Check );
        }
    }
    return true;
}
