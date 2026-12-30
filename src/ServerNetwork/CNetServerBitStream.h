/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, server/net.dll
*  FILE:        CNetServerBitStream.h
*  PURPOSE:     Net server bitstream, a wrapper around the RakNet bitstream
*
*****************************************************************************/

#ifndef __CNETSERVERBITSTREAM_H
#define __CNETSERVERBITSTREAM_H

#include "sdk/net/ns_bitstream.h"
#include "raknet/BitStream.h"

class CNetServerBitStream : public NetServerBitStreamInterface
{
public:
                        CNetServerBitStream         ( void ) { m_pBitStream = new RakNet::BitStream; };
                        CNetServerBitStream         ( const char* szData, unsigned int uiLength, bool bCopyData ) { m_pBitStream = new RakNet::BitStream ( szData, uiLength, bCopyData ); };
                        ~CNetServerBitStream        ( void ) { delete m_pBitStream; };

    virtual int         GetReadOffset               ( void ) { return m_pBitStream->GetReadOffset (); };
    virtual void        Reset                       ( void ) { m_pBitStream->Reset (); };
    virtual void        ResetReadPointer            ( void ) { m_pBitStream->ResetReadPointer (); };

    virtual void        Write                       ( const bool input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const unsigned char input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const char input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const unsigned short input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const short input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const unsigned int input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const int input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const unsigned long input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const long input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const float input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const double input ) { m_pBitStream->Write ( input ); };
    virtual void        Write                       ( const char* input, const int numberOfBytes ) { m_pBitStream->Write ( input, numberOfBytes ); };

    virtual void        WriteCompressed             ( const unsigned char input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const char input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const unsigned short input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const short input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const unsigned int input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const int input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const unsigned long input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const long input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const float input ) { m_pBitStream->WriteCompressed ( input ); };
    virtual void        WriteCompressed             ( const double input ) { m_pBitStream->WriteCompressed ( input ); };

    virtual bool        Read                        ( bool& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( unsigned char& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( char& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( unsigned short& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( short& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( unsigned int& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( int& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( unsigned long& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( long& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( float& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( double& output ) { return m_pBitStream->Read ( output ); };
    virtual bool        Read                        ( char* output, const int numberOfBytes ) { return m_pBitStream->Read ( output, numberOfBytes ); };

    virtual bool        ReadCompressed              ( unsigned char& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( char& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( unsigned short& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( short& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( unsigned int& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( int& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( unsigned long& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( long& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( float& output ) { return m_pBitStream->ReadCompressed ( output ); };
    virtual bool        ReadCompressed              ( double& output ) { return m_pBitStream->ReadCompressed ( output ); };

    virtual int         GetNumberOfBitsUsed         ( void ) const { return m_pBitStream->GetNumberOfBitsUsed (); };
    virtual int         GetNumberOfBytesUsed        ( void ) const { return m_pBitStream->GetNumberOfBytesUsed (); };
    virtual int         GetNumberOfUnreadBits       ( void ) const { return m_pBitStream->GetNumberOfUnreadBits (); };

    RakNet::BitStream*  m_pBitStream;
};

#endif
