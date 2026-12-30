/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/MTA Server.exe
*  FILE:        sdk/net/ns_bitstream.h
*  PURPOSE:     Net server bitstream interface
*
*****************************************************************************/

#ifndef __NS_BITSTREAM_H
#define __NS_BITSTREAM_H

class NetServerBitStreamInterface
{
public:
    virtual             ~NetServerBitStreamInterface ( void ) {};

    virtual int         GetReadOffset               ( void ) = 0;
    virtual void        Reset                       ( void ) = 0;
    virtual void        ResetReadPointer            ( void ) = 0;

    virtual void        Write                       ( const bool input ) = 0;
    virtual void        Write                       ( const unsigned char input ) = 0;
    virtual void        Write                       ( const char input ) = 0;
    virtual void        Write                       ( const unsigned short input ) = 0;
    virtual void        Write                       ( const short input ) = 0;
    virtual void        Write                       ( const unsigned int input ) = 0;
    virtual void        Write                       ( const int input ) = 0;
    virtual void        Write                       ( const unsigned long input ) = 0;
    virtual void        Write                       ( const long input ) = 0;
    virtual void        Write                       ( const float input ) = 0;
    virtual void        Write                       ( const double input ) = 0;
    virtual void        Write                       ( const char* input, const int numberOfBytes ) = 0;

    virtual void        WriteCompressed             ( const unsigned char input ) = 0;
    virtual void        WriteCompressed             ( const char input ) = 0;
    virtual void        WriteCompressed             ( const unsigned short input ) = 0;
    virtual void        WriteCompressed             ( const short input ) = 0;
    virtual void        WriteCompressed             ( const unsigned int input ) = 0;
    virtual void        WriteCompressed             ( const int input ) = 0;
    virtual void        WriteCompressed             ( const unsigned long input ) = 0;
    virtual void        WriteCompressed             ( const long input ) = 0;
    virtual void        WriteCompressed             ( const float input ) = 0;
    virtual void        WriteCompressed             ( const double input ) = 0;

    virtual bool        Read                        ( bool& output ) = 0;
    virtual bool        Read                        ( unsigned char& output ) = 0;
    virtual bool        Read                        ( char& output ) = 0;
    virtual bool        Read                        ( unsigned short& output ) = 0;
    virtual bool        Read                        ( short& output ) = 0;
    virtual bool        Read                        ( unsigned int& output ) = 0;
    virtual bool        Read                        ( int& output ) = 0;
    virtual bool        Read                        ( unsigned long& output ) = 0;
    virtual bool        Read                        ( long& output ) = 0;
    virtual bool        Read                        ( float& output ) = 0;
    virtual bool        Read                        ( double& output ) = 0;
    virtual bool        Read                        ( char* output, const int numberOfBytes ) = 0;

    virtual bool        ReadCompressed              ( unsigned char& output ) = 0;
    virtual bool        ReadCompressed              ( char& output ) = 0;
    virtual bool        ReadCompressed              ( unsigned short& output ) = 0;
    virtual bool        ReadCompressed              ( short& output ) = 0;
    virtual bool        ReadCompressed              ( unsigned int& output ) = 0;
    virtual bool        ReadCompressed              ( int& output ) = 0;
    virtual bool        ReadCompressed              ( unsigned long& output ) = 0;
    virtual bool        ReadCompressed              ( long& output ) = 0;
    virtual bool        ReadCompressed              ( float& output ) = 0;
    virtual bool        ReadCompressed              ( double& output ) = 0;

    virtual int         GetNumberOfBitsUsed         ( void ) const = 0;
    virtual int         GetNumberOfBytesUsed        ( void ) const = 0;
    virtual int         GetNumberOfUnreadBits       ( void ) const = 0;
};

#endif
