#ifndef __CEditorData_H
#define __CEditorData_H

enum
{
    RESPAWN_NONE = 0,
    RESPAWN_TIMELIMIT = 1,
    RESPAWN_WAVES = 2
};

class CEditorData
{
public:
    CEditorData ( CClientManager* pManager, CPickupManager* pPickupManager );
    ~CEditorData ( void );

    CEditorCheckpoint* CreateCheckpoint ( void );
    CEditorObject* CreateObject ( unsigned short usModelID );
    CEditorPickup* CreatePickup ( CPickup* pPickup );
    CEditorSpawnpoint* CreateSpawnpoint ( void );

    CMetaInfo* GetMetaInfo ( void );

    CEditorCheckpoint* GetFirstCheckpoint ( void );
    void SetFirstCheckpoint ( CEditorCheckpoint* pCheckpoint );
    CEditorCheckpoint* GetLastCheckpoint ( void );
    CEditorCheckpoint* GetPreviousCheckpoint ( CEditorCheckpoint* pCheckpoint );
    void UpdateCheckpoints ( void );

    unsigned long GetWeather ( void );
    void SetWeather ( unsigned long ulWeather );

    unsigned char GetHour ( void );
    unsigned char GetMinute ( void );
    void SetTime ( unsigned char ucHour, unsigned char ucMinute );


    int GetRespawn ( void ) { return m_iRespawn; }
    void SetRespawn ( int iRespawn ) { m_iRespawn = iRespawn; }
    unsigned long GetRespawnTime ( void ) { return m_ulRespawnTime; }
    void SetRespawnTime ( unsigned long ulRespawnTime ) { m_ulRespawnTime = ulRespawnTime; }
    unsigned long GetDuration ( void ) { return m_ulDuration; }
    void SetDuration ( unsigned long ulDuration ) { m_ulDuration = ulDuration; }

    CEditorSpawnpoint* GetSpawnpoint ( void );
    unsigned long GetVehicle ( void );
    void SetVehicle ( unsigned long ulVehicleID );

    unsigned int CountSpawnpoints ( void );
    unsigned int CountCheckpoints ( void );

    void ReCreateObjects ( void );
    void Draw ( void );

    CEditorElement* Find ( void* pGameEntity );
    CEditorElement* FindNearest ( const CVector& vecPosition, float* pfDistance );
    CEditorElement* FindNearest ( const CVector& vecPosition, float* pfDistance, int iType, unsigned int* puiIndex );

    void SetVisible ( bool bVisible );
    void SetVisible ( bool bVisible, int iType );
    void SetIcons ( bool bIcons );

    void Add ( CEditorElement* pElement );
    void Remove ( CEditorElement* pElement );
    void Delete ( CEditorElement* pElement );

    CEditorElement* First ( list < CEditorElement* > ::iterator& iter );
    CEditorElement* Next ( list < CEditorElement* > ::iterator& iter );

    bool Load ( const char* szFilename );
    bool Save ( const char* szFilename );
    void Reset ( void );

private:
    bool LoadOptions ( CXMLNode* pNode );
    void SaveOptions ( CXMLNode* pNode );

    bool LoadElement ( CXMLNode* pNode );
    bool LoadElements ( CXMLNode* pNode );

    void AddCheckpoint ( CEditorCheckpoint* pCheckpoint );
    void RemoveCheckpoint ( CEditorCheckpoint* pCheckpoint );

    void DeleteAll ( void )
    {
        while ( m_List.size () > 0 )
        {
            delete *m_List.begin ();
        }
    }

    CClientManager* m_pManager;
    CPickupManager* m_pPickupManager;
    CMetaInfo* m_pMetaInfo;
    list < CEditorElement* > m_List;
    unsigned long m_ulVehicleID;
    CEditorCheckpoint* m_pFirstCheckpoint;
    unsigned long m_ulWeather;
    unsigned char m_ucHour;
    unsigned char m_ucMinute;
    int m_iRespawn;
    unsigned long m_ulRespawnTime;
    unsigned long m_ulDuration;
};

#endif
