#pragma once

#include "../UserInterface/Locale_inc.h"

class CMapBase : public CScreen
{
public:
	enum EMAPTYPE
	{
		MAPTYPE_INVALID,
		MAPTYPE_INDOOR,
		MAPTYPE_OUTDOOR,
	};

#if defined(ENABLE_SUNGMA_ATTR)
	struct SSungmaAttr { int str, hp, move, immune; };
#endif

public:
	CMapBase();
	virtual ~CMapBase();

	virtual void Clear();
	virtual bool Initialize() = 0;
	virtual bool Destroy() = 0;
	virtual bool Load(float x, float y, float z) = 0;

	virtual bool Update(float fX, float fY, float fZ) = 0;
	virtual void UpdateAroundAmbience(float fX, float fY, float fZ) = 0;
	virtual float GetHeight(float fx, float fy) = 0;
	virtual void OnBeginEnvironment() = 0; // Called at render time, this is where you set things related to the environment.

	virtual void ApplyLight(DWORD dwVersion, const D3DLIGHT8& c_rkLight) = 0;

protected:
	virtual void OnRender() = 0;
	virtual void OnSetEnvironmentDataPtr() = 0; // Environment data is called when it is set.
	virtual void OnResetEnvironmentDataPtr() = 0;

public:
	void Render();
	void SetEnvironmentDataPtr(const TEnvironmentData* c_pEnvironmentData);
	void ResetEnvironmentDataPtr(const TEnvironmentData* c_pEnvironmentData);
	bool Enter();
	bool Leave();
	bool IsReady() { return m_bReady; }

	bool LoadProperty();

#if defined(ENABLE_SUNGMA_ATTR)
	bool LoadSungMaAttr();
	bool HasSungMaAttr() const;
	const SSungmaAttr& GetSungMaAttrData() const;
#endif

	//////////////////////////////////////////////////////////////////////////
	// Setting
	//////////////////////////////////////////////////////////////////////////
	EMAPTYPE GetType() const { return m_eType; }
	void SetType(EMAPTYPE eType) { m_eType = eType; }

	const std::string& GetName() const { return m_strName; }
	void SetName(const std::string& cr_strName) { m_strName = cr_strName; }

	bool IsCopiedMap() const { return m_strParentMapName.length() > 0; } // Is this a copy map with ¡°no original data¡±?
	const std::string& GetParentMapName() const { return m_strParentMapName; } // Returns the name of the map that holds the original data (must be set to required for copy maps)
	const std::string& GetMapDataDirectory() const { return IsCopiedMap() ? m_strParentMapName : m_strName; }

protected:
	EMAPTYPE m_eType; // Map type... Currently, we have Indoor and Ourdoor.
	std::string m_strName; // Map name. Can a map name be a map identifier?
	std::string m_strParentMapName; // The name of the source map. If this value is set, all actual map data is read from the ParentMap/* path. Pass because we don't need the ability to read only part of the map.
	bool m_bReady;

	const TEnvironmentData* mc_pEnvironmentData;

#if defined(ENABLE_SUNGMA_ATTR)
	bool m_bHasSungmaAttr;
	SSungmaAttr m_kSungmaAttr;
#endif
};
