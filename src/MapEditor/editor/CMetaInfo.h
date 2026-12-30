#ifndef __CMetaInfo_H
#define __CMetaInfo_H

class CMetaInfo
{
public:
    CMetaInfo ( void );
    ~CMetaInfo ( void );

    void Save ( CXMLNode* pNode );
    void Reset ( void );

    void SetAuthor ( const char* szAuthor );
    void SetDescription ( const char* szDescription );
    void SetVersion ( const char* szVersion );

    const char* GetAuthor ( void ) { return m_szAuthor; }
    const char* GetDescription ( void ) { return m_szDescription; }
    const char* GetVersion ( void ) { return m_szVersion; }

    bool Load ( CXMLNode* pNode );

private:
    bool LoadAuthor ( CXMLNode* pNode );
    bool LoadDescription ( CXMLNode* pNode );
    bool LoadVersion ( CXMLNode* pNode );

    unsigned long m_ulUnknown0;
    char* m_szAuthor;
    char* m_szDescription;
    char* m_szVersion;
};

#endif
