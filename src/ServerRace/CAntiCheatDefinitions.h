/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, race.dll
*  FILE:        CAntiCheatDefinitions.h
*  PURPOSE:     Anti-cheat checks, read from the definitions file
*
*****************************************************************************/

#ifndef __CANTICHEATDEFINITIONS_H
#define __CANTICHEATDEFINITIONS_H

#include <stdio.h>
#include <list>
#include <vector>

// Check types with a meaning of their own. All others are sent to the client as they are, or not at all.
#define CHECK_MEMORY                4
#define CHECK_PLAYER_13             13
#define CHECK_VEHICLE_55            55
#define CHECK_PLAYER_56             56
#define CHECK_VEHICLE_79            79
#define CHECK_POINTER               147
#define CHECK_PATCH                 148
#define CHECK_DATA                  150

// How the answer of the client is compared with the expected values
#define COMPARE_NOT                 1
#define COMPARE_EQUAL               2
#define COMPARE_GREATER             4
#define COMPARE_LESS                8

class CAntiCheatCheck
{
public:
    enum eValueType
    {
        VALUE_DWORD,
        VALUE_WORD,
        VALUE_BYTE,
        VALUE_FLOAT,
        VALUE_BIT,
        VALUE_CHECKSUM,
    };

                            CAntiCheatCheck             ( void );
                            CAntiCheatCheck             ( const CAntiCheatCheck& Check );

    unsigned long           GetType                     ( void ) const                                              { return m_ulType; };
    unsigned long           GetValueType                ( void ) const                                              { return m_ulValueType; };
    unsigned long           GetAddress                  ( void ) const                                              { return m_ulAddress; };
    unsigned long           GetCompareFlags             ( void ) const                                              { return m_ulCompareFlags; };
    unsigned short          GetOffset                   ( void ) const                                              { return m_usOffset; };
    unsigned char           GetShift                    ( void ) const                                              { return m_ucShift; };
    unsigned long           GetChecksumLength           ( void ) const                                              { return m_ulChecksumLength; };
    bool                    IsJoinCheck                 ( void ) const                                              { return m_bJoinCheck; };
    bool                    IsPermanentCheck            ( void ) const                                              { return m_bPermanentCheck; };
    bool                    IsUnreadableExpected        ( void ) const                                              { return m_bUnreadableExpected; };
    bool                    IsUnreadableAllowed         ( void ) const                                              { return m_bUnreadableAllowed; };
    unsigned long           GetGameVersion              ( void ) const                                              { return m_ulGameVersion; };
    unsigned short          GetChecksumBlocks           ( void ) const                                              { return m_usChecksumBlocks; };
    unsigned short          GetChecksumGap              ( void ) const                                              { return m_usChecksumGap; };

    void                    SetType                     ( unsigned long ulType )                                    { m_ulType = ulType; };
    void                    SetValueType                ( unsigned long ulValueType )                               { m_ulValueType = ulValueType; };
    void                    SetAddress                  ( unsigned long ulAddress )                                 { m_ulAddress = ulAddress; };
    void                    SetCompareFlags             ( unsigned long ulFlags )                                   { m_ulCompareFlags = ulFlags; };
    void                    SetOffset                   ( unsigned short usOffset )                                 { m_usOffset = usOffset; };
    void                    SetShift                    ( unsigned char ucShift )                                   { m_ucShift = ucShift; };
    void                    SetChecksumLength           ( unsigned long ulLength )                                  { m_ulChecksumLength = ulLength; };
    void                    SetFlags                    ( unsigned long ulFlags );
    void                    SetGameVersion              ( unsigned long ulVersion )                                 { m_ulGameVersion = ulVersion; };
    void                    SetChecksumBlocks           ( unsigned short usBlocks )                                 { m_usChecksumBlocks = usBlocks; };
    void                    SetChecksumGap              ( unsigned short usGap )                                    { m_usChecksumGap = usGap; };

    void                    AddValue                    ( unsigned long ulValue )                                   { m_Values.push_back ( ulValue ); };
    std::vector < unsigned long > ::iterator ValuesBegin ( void )                                                   { return m_Values.begin (); };
    std::vector < unsigned long > ::iterator ValuesEnd  ( void )                                                    { return m_Values.end (); };

private:
    unsigned long           m_ulType;
    unsigned long           m_ulValueType;
    unsigned long           m_ulAddress;
    unsigned long           m_ulCompareFlags;
    unsigned short          m_usOffset;
    unsigned char           m_ucShift;
    unsigned long           m_ulChecksumLength;
    bool                    m_bJoinCheck;
    bool                    m_bPermanentCheck;
    bool                    m_bUnreadableExpected;
    bool                    m_bUnreadableAllowed;
    unsigned long           m_ulGameVersion;
    unsigned short          m_usChecksumBlocks;
    unsigned short          m_usChecksumGap;
    std::vector < unsigned long > m_Values;
};

// The records of the types 148 and 150 are loaded, but nothing in race.dll uses them
class CAntiCheatPatch
{
public:
                            CAntiCheatPatch             ( void )                                                    { m_ucUnknown0 = 0; m_ulAddress = 0; m_ucUnknown8 = 0; m_ulUnknownC = 0; m_ulGameVersion = 0; };
    // The original does not copy m_ulUnknownC
                            CAntiCheatPatch             ( const CAntiCheatPatch& Patch )                            { m_ucUnknown0 = Patch.m_ucUnknown0; m_ulAddress = Patch.m_ulAddress; m_ucUnknown8 = Patch.m_ucUnknown8; m_ulGameVersion = Patch.m_ulGameVersion; };

    void                    SetUnknown0                 ( unsigned char ucUnknown )                                 { m_ucUnknown0 = ucUnknown; };
    void                    SetAddress                  ( unsigned long ulAddress )                                 { m_ulAddress = ulAddress; };
    void                    SetUnknown8                 ( unsigned char ucUnknown )                                 { m_ucUnknown8 = ucUnknown; };
    void                    SetUnknownC                 ( unsigned long ulUnknown )                                 { m_ulUnknownC = ulUnknown; };
    void                    SetGameVersion              ( unsigned long ulVersion )                                 { m_ulGameVersion = ulVersion; };

private:
    unsigned char           m_ucUnknown0;
    unsigned long           m_ulAddress;
    unsigned char           m_ucUnknown8;
    unsigned long           m_ulUnknownC;
    unsigned long           m_ulGameVersion;
};

struct SAntiCheatData
{
    unsigned long           ulData [2];
};

class CAntiCheatData
{
public:
    void                    SetAddress                  ( unsigned long ulAddress )                                 { m_ulAddress = ulAddress; };
    void                    SetData                     ( SAntiCheatData Data )                                     { m_Data = Data; };

private:
    unsigned long           m_ulAddress;
    unsigned long           m_ulUnknown4;
    SAntiCheatData          m_Data;
};

class CAntiCheatDefinitions
{
public:
                            CAntiCheatDefinitions       ( void );
                            ~CAntiCheatDefinitions      ( void );

    bool                    Load                        ( const char* szFilename );
    void                    Clear                       ( void );

    unsigned int            Count                       ( void )                                                    { return m_Checks.size (); };
    std::list < CAntiCheatCheck > ::iterator IterBegin  ( void )                                                    { return m_Checks.begin (); };
    std::list < CAntiCheatCheck > ::iterator IterEnd    ( void )                                                    { return m_Checks.end (); };

private:
    void                    ClearChecks                 ( void )                                                    { m_Checks.clear (); };
    bool                    Parse                       ( FILE* pFile );

    bool                    m_bLoaded;
    char*                   m_szFilename;
    std::list < CAntiCheatCheck > m_Checks;
    std::list < CAntiCheatPatch > m_Patches;
    std::list < CAntiCheatData > m_Data;
};

#endif
