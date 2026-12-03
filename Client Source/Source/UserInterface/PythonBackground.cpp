#include "stdafx.h"

#include "../EterLib/CullingManager.h"
#include "../EterLib/Camera.h"
#include "../EterPack/EterPackManager.h"

#include "../GameLib/MapOutDoor.h"
#include "../GameLib/PropertyLoader.h"
#include "../SpeedTreeLib/SpeedTreeForestDirectX8.h"
#include "../SpeedTreeLib/SpeedTreeForestDirectX8.h"

#include "PythonBackground.h"
#include "PythonCharacterManager.h"
#include "PythonNetworkStream.h"
#include "PythonMiniMap.h"
#include "PythonSystem.h"

std::string g_strEffectName = "d:/ymir work/effect/etc/direction/direction_land.mse";

DWORD CPythonBackground::GetRenderShadowTime()
{
	return m_dwRenderShadowTime;
}

bool CPythonBackground::SetVisiblePart(int eMapOutDoorPart, bool isVisible)
{
	if (!m_pkMap)
		return false;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.SetVisiblePart(eMapOutDoorPart, isVisible);
	return true;
}


void CPythonBackground::EnableTerrainOnlyForHeight()
{
	if (!m_pkMap)
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.EnableTerrainOnlyForHeight(TRUE);
}

bool CPythonBackground::SetSplatLimit(int iSplatNum)
{
	if (!m_pkMap)
		return false;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.SetSplatLimit(iSplatNum);
	return true;
}


void CPythonBackground::CreateCharacterShadowTexture()
{
	if (!m_pkMap)
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.CreateCharacterShadowTexture();
}

void CPythonBackground::ReleaseCharacterShadowTexture()
{
	if (!m_pkMap)
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.ReleaseCharacterShadowTexture();
}

static int s_iSavedAtmospherePreset = -1;

static int LoadSavedAtmospherePreset()
{
	if (s_iSavedAtmospherePreset >= 0)
		return s_iSavedAtmospherePreset;
	s_iSavedAtmospherePreset = 0;
	FILE* fp = fopen("atmosphere.cfg", "r");
	if (fp)
	{
		int val = 0;
		if (fscanf(fp, "%d", &val) == 1 && val >= 0 && val <= 5)
			s_iSavedAtmospherePreset = val;
		fclose(fp);
	}
	return s_iSavedAtmospherePreset;
}

static void SaveAtmospherePresetToFile(int iPreset)
{
	s_iSavedAtmospherePreset = iPreset;
	FILE* fp = fopen("atmosphere.cfg", "w");
	if (fp)
	{
		fprintf(fp, "%d\n", iPreset);
		fclose(fp);
	}
}

void CPythonBackground::RefreshShadowLevel()
{
#if defined(ENABLE_SHADOW_RENDER_QUALITY_OPTION)
	SetShadowQualityLevel(CPythonSystem::Instance().GetShadowQualityLevel());
	SetShadowTargetLevel(CPythonSystem::Instance().GetShadowTargetLevel());
#else
	SetShadowLevel(CPythonSystem::Instance().GetShadowLevel());
#endif
	SetAtmospherePreset(LoadSavedAtmospherePreset());
}

bool CPythonBackground::SetShadowLevel(int eLevel)
{
	if (!m_pkMap)
		return false;

	if (m_eShadowLevel == eLevel)
		return true;

	CMapOutdoor& rkMap = GetMapOutdoorRef();

	m_eShadowLevel = eLevel;

	switch (m_eShadowLevel)
	{
	case SHADOW_NONE:
		rkMap.SetDrawShadow(false);
		rkMap.SetDrawCharacterShadow(false);
		break;

	case SHADOW_GROUND:
	case SHADOW_GROUND_AND_SOLO:
		rkMap.SetDrawShadow(true);
		rkMap.SetDrawCharacterShadow(m_eShadowLevel == SHADOW_GROUND_AND_SOLO);
		rkMap.SetShadowTextureSize(2048);
		rkMap.CreateCharacterShadowTexture();
		break;

	case SHADOW_ALL:
	case SHADOW_ALL_HIGH:
	case SHADOW_ALL_MAX:
		rkMap.SetDrawShadow(true);
		rkMap.SetDrawCharacterShadow(true);
		rkMap.SetShadowTextureSize(8192);
		rkMap.CreateCharacterShadowTexture();
		break;
	}

	return true;
}


#if defined(ENABLE_SHADOW_RENDER_QUALITY_OPTION)
bool CPythonBackground::SetShadowQualityLevel(int eLevel)
{
	if (!m_pkMap)
		return false;

	CMapOutdoor& rkMap = GetMapOutdoorRef();

	m_eShadowQualityLevel = eLevel;

	switch (eLevel)
	{
	case SHADOW_QUALITY_BAD:
		rkMap.SetShadowQuality(0);
		rkMap.SetShadowTextureSize(2048);
		rkMap.CreateCharacterShadowTexture();
		break;
	case SHADOW_QUALITY_AVERAGE:
		rkMap.SetShadowQuality(1);
		rkMap.SetShadowTextureSize(4096);
		rkMap.CreateCharacterShadowTexture();
		break;
	case SHADOW_QUALITY_GOOD:
		rkMap.SetShadowQuality(2);
		rkMap.SetShadowTextureSize(4096);
		rkMap.CreateCharacterShadowTexture();
		break;
	}

	return true;
}


bool CPythonBackground::SetShadowTargetLevel(int eLevel)
{
	if (!m_pkMap)
		return false;

	CMapOutdoor& rkMap = GetMapOutdoorRef();

	m_eShadowTargetLevel = eLevel;

	switch (eLevel)
	{
	case SHADOW_TARGET_NONE:
		rkMap.SetDrawShadow(false);
		break;
	case SHADOW_TARGET_GROUND:
		rkMap.SetDrawShadow(true);
		rkMap.SetDrawCharacterShadow(false);
		break;
	case SHADOW_TARGET_GROUND_AND_SOLO:
	case SHADOW_TARGET_ALL:
		rkMap.SetDrawShadow(true);
		rkMap.SetDrawCharacterShadow(true);
		break;
	}

	return true;
}

#endif

void CPythonBackground::SelectViewDistanceNum(int eNum)
{
	if (!m_pkMap)
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();

	if (!mc_pcurEnvironmentData)
	{
		TraceError("CPythonBackground::SelectViewDistanceNum(int eNum=%d) mc_pcurEnvironmentData is NULL", eNum);
		return;
	}

	m_eViewDistanceNum = eNum;

	TEnvironmentData* env = ((TEnvironmentData*)mc_pcurEnvironmentData);

	if (env->bReserve)
	{
		env->m_fFogNearDistance = m_ViewDistanceSet[m_eViewDistanceNum].m_fFogStart;
		env->m_fFogFarDistance = m_ViewDistanceSet[m_eViewDistanceNum].m_fFogEnd;
		env->v3SkyBoxScale = m_ViewDistanceSet[m_eViewDistanceNum].m_v3SkyBoxScale;
		rkMap.SetEnvironmentSkyBox();
	}
}

void CPythonBackground::SetViewDistanceSet(int eNum, float fFarClip)
{
	if (!m_pkMap)
		return;

	// Extend FarPlane and fog distances for wider view and smoother horizon fade
	float fExtendedFarClip = fFarClip * 1.8f;
	if (fExtendedFarClip < 45000.0f)
		fExtendedFarClip = 45000.0f;

	m_ViewDistanceSet[eNum].m_fFogStart = fExtendedFarClip * 0.55f;
	m_ViewDistanceSet[eNum].m_fFogEnd = fExtendedFarClip * 0.92f;

	float fSkyBoxScale = fExtendedFarClip * 0.6f; //0.5773502f;
	m_ViewDistanceSet[eNum].m_v3SkyBoxScale = D3DXVECTOR3(fSkyBoxScale, fSkyBoxScale, fSkyBoxScale);
	m_ViewDistanceSet[eNum].m_fFarClip = fExtendedFarClip;

	if (eNum == m_eViewDistanceNum)
		SelectViewDistanceNum(eNum);
}

float CPythonBackground::GetFarClip()
{
	if (!m_pkMap)
		return 65000.0f;

	if (m_ViewDistanceSet[m_eViewDistanceNum].m_fFarClip == 0.0f)
	{
		TraceError("CPythonBackground::GetFarClip m_eViewDistanceNum=%d", m_eViewDistanceNum);
		m_ViewDistanceSet[m_eViewDistanceNum].m_fFarClip = 45000.0f;
	}

	return m_ViewDistanceSet[m_eViewDistanceNum].m_fFarClip;
}

void CPythonBackground::GetDistanceSetInfo(int* peNum, float* pfStart, float* pfEnd, float* pfFarClip)
{
	if (!m_pkMap)
	{
		*peNum = 4;
		*pfStart = 10000.0f;
		*pfEnd = 15000.0f;
		*pfFarClip = 50000.0f;
		return;
	}
	*peNum = m_eViewDistanceNum;
	*pfStart = m_ViewDistanceSet[m_eViewDistanceNum].m_fFogStart;
	*pfEnd = m_ViewDistanceSet[m_eViewDistanceNum].m_fFogEnd;
	*pfFarClip = m_ViewDistanceSet[m_eViewDistanceNum].m_fFarClip;
}

//////////////////////////////////////////////////////////////////////
// Construction / Destruction
//////////////////////////////////////////////////////////////////////

CPythonBackground::CPythonBackground()
{
	m_dwRenderShadowTime = 0;
	m_eViewDistanceNum = 0;
	m_eViewDistanceNum = 0;
	m_eViewDistanceNum = 0;
	m_eShadowLevel = SHADOW_NONE;
#if defined(ENABLE_SHADOW_RENDER_QUALITY_OPTION)
	m_eShadowQualityLevel = SHADOW_QUALITY_BAD;
	m_eShadowTargetLevel = SHADOW_TARGET_NONE;
#endif
	m_dwBaseX = 0;
	m_dwBaseY = 0;
	m_strMapName = "";
	m_iDayMode = DAY_MODE_LIGHT;
	m_iXMasTreeGrade = 0;
	m_iXMasShowEvent = 0;
	m_bVisibleGuildArea = FALSE;

	SetViewDistanceSet(4, 25600.0f);
	SetViewDistanceSet(3, 25600.0f);
	SetViewDistanceSet(2, 25600.0f);
	SetViewDistanceSet(1, 25600.0f);
	SetViewDistanceSet(0, 25600.0f);
	Initialize();
}

CPythonBackground::~CPythonBackground()
{
	Tracen("CPythonBackground Clear");
}

void CPythonBackground::Initialize()
{
	const std::string stAtlasInfoFileName = "locale/common/AtlasInfo.txt";
	SetAtlasInfoFileName(stAtlasInfoFileName.c_str());
	CMapManager::Initialize();
}

void CPythonBackground::__CreateProperty()
{
	if (CEterPackManager::SEARCH_FILE_FIRST == CEterPackManager::Instance().GetSearchMode() &&
		_access("property", 0) == 0)
	{
		m_PropertyManager.Initialize(NULL);

		CPropertyLoader PropertyLoader;
		PropertyLoader.SetPropertyManager(&m_PropertyManager);
		PropertyLoader.Create("*.*", "Property");
	}
	else
	{
		m_PropertyManager.Initialize("pack/property");
	}
}

//////////////////////////////////////////////////////////////////////
// Normal Functions
//////////////////////////////////////////////////////////////////////

bool CPythonBackground::GetPickingPoint(D3DXVECTOR3* v3IntersectPt)
{
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	return rkMap.GetPickingPoint(v3IntersectPt);
}

bool CPythonBackground::GetPickingPointWithRay(const CRay& rRay, D3DXVECTOR3* v3IntersectPt)
{
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	return rkMap.GetPickingPointWithRay(rRay, v3IntersectPt);
}

bool CPythonBackground::GetPickingPointWithRayOnlyTerrain(const CRay& rRay, D3DXVECTOR3* v3IntersectPt)
{
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	return rkMap.GetPickingPointWithRayOnlyTerrain(rRay, v3IntersectPt);
}

BOOL CPythonBackground::GetLightDirection(D3DXVECTOR3& rv3LightDirection)
{
	if (!mc_pcurEnvironmentData)
		return FALSE;

	rv3LightDirection.x = mc_pcurEnvironmentData->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction.x;
	rv3LightDirection.y = mc_pcurEnvironmentData->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction.y;
	rv3LightDirection.z = mc_pcurEnvironmentData->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction.z;
	return TRUE;
}

//////////////////////////////////////////////////////////////////////
// Construction / Destruction
//////////////////////////////////////////////////////////////////////

void CPythonBackground::Destroy()
{
	CMapManager::Destroy();
	m_SnowEnvironment.Destroy();
	m_bVisibleGuildArea = FALSE;
}

void CPythonBackground::Create()
{
	static int s_isCreateProperty = false;

	if (!s_isCreateProperty)
	{
		s_isCreateProperty = true;
		__CreateProperty();
	}

	CMapManager::Create();

	m_SnowEnvironment.Create();
}

struct FGetPortalID
{
	float m_fRequestX, m_fRequestY;
	std::set<int> m_kSet_iPortalID;
	FGetPortalID(float fRequestX, float fRequestY)
	{
		m_fRequestX = fRequestX;
		m_fRequestY = fRequestY;
	}
	void operator () (CGraphicObjectInstance* pObject)
	{
		for (int i = 0; i < PORTAL_ID_MAX_NUM; ++i)
		{
			int iID = pObject->GetPortal(i);
			if (0 == iID)
				break;

			m_kSet_iPortalID.insert(iID);
		}
	}
};

void CPythonBackground::Update(float fCenterX, float fCenterY, float fCenterZ)
{
	if (!IsMapReady())
		return;
#ifdef __PERFORMANCE_CHECKER__
	DWORD t1 = ELTimer_GetMSec();
#endif
	UpdateMap(fCenterX, fCenterY, fCenterZ);
#ifdef __PERFORMANCE_CHECKER__
	DWORD t2 = ELTimer_GetMSec();
#endif
	UpdateAroundAmbience(fCenterX, fCenterY, fCenterZ);
#ifdef __PERFORMANCE_CHECKER__
	DWORD t3 = ELTimer_GetMSec();
#endif
	m_SnowEnvironment.Update(D3DXVECTOR3(fCenterX, -fCenterY, fCenterZ));

#ifdef __PERFORMANCE_CHECKER__
	{
		static FILE* fp = fopen("perf_bg_update.txt", "w");
		if (t3 - t1 > 5)
		{
			fprintf(fp, "BG.Total %d (Time %f)\n", t3 - t1, ELTimer_GetMSec() / 1000.0f);
			fprintf(fp, "BG.UpdateMap %d\n", t2 - t1);
			fprintf(fp, "BG.UpdateAmb %d\n", t3 - t2);
			fflush(fp);
		}
	}
#endif

	// Portal Process
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	if (rkMap.IsEnablePortal())
	{
		CCullingManager& rkCullingMgr = CCullingManager::Instance();
		FGetPortalID kGetPortalID(fCenterX, -fCenterY);

		Vector3d aVector3d;
		aVector3d.Set(fCenterX, -fCenterY, fCenterZ);

		Vector3d toTop;
		toTop.Set(0, 0, 25000.0f);

		rkCullingMgr.ForInRay(aVector3d, toTop, &kGetPortalID);

		std::set<int>::iterator itor = kGetPortalID.m_kSet_iPortalID.begin();
		if (!__IsSame(kGetPortalID.m_kSet_iPortalID, m_kSet_iShowingPortalID))
		{
			ClearPortal();
			std::set<int>::iterator itor = kGetPortalID.m_kSet_iPortalID.begin();
			for (; itor != kGetPortalID.m_kSet_iPortalID.end(); ++itor)
			{
				AddShowingPortalID(*itor);
			}
			RefreshPortal();

			m_kSet_iShowingPortalID = kGetPortalID.m_kSet_iPortalID;
		}
	}

	// Target Effect Process
	{
		std::map<DWORD, DWORD>::iterator itor = m_kMap_dwTargetID_dwChrID.begin();
		for (; itor != m_kMap_dwTargetID_dwChrID.end(); ++itor)
		{
			DWORD dwTargetID = itor->first;
			DWORD dwChrID = itor->second;

			CInstanceBase* pInstance = CPythonCharacterManager::Instance().GetInstancePtr(dwChrID);

			if (!pInstance)
				continue;

			TPixelPosition kPixelPosition;
			pInstance->NEW_GetPixelPosition(&kPixelPosition);

			CreateSpecialEffect(dwTargetID,
				+kPixelPosition.x,
				-kPixelPosition.y,
				+kPixelPosition.z,
				g_strEffectName.c_str());
		}
	}

	// Reserve Target Effect
	{
		std::map<DWORD, SReserveTargetEffect>::iterator itor = m_kMap_dwID_kReserveTargetEffect.begin();
		for (; itor != m_kMap_dwID_kReserveTargetEffect.end();)
		{
			DWORD dwID = itor->first;
			SReserveTargetEffect& rReserveTargetEffect = itor->second;

			float ilx = float(rReserveTargetEffect.ilx);
			float ily = float(rReserveTargetEffect.ily);

			float fHeight = rkMap.GetHeight(ilx, ily);
			if (0.0f == fHeight)
			{
				++itor;
				continue;
			}

			CreateSpecialEffect(dwID, ilx, ily, fHeight, g_strEffectName.c_str());

			itor = m_kMap_dwID_kReserveTargetEffect.erase(itor);
		}
	}
}
bool CPythonBackground::__IsSame(std::set<int>& rleft, std::set<int>& rright)
{
	std::set<int>::iterator itor_l;
	std::set<int>::iterator itor_r;

	for (itor_l = rleft.begin(); itor_l != rleft.end(); ++itor_l)
	{
		if (rright.end() == rright.find(*itor_l))
			return false;
	}

	for (itor_r = rright.begin(); itor_r != rright.end(); ++itor_r)
	{
		if (rleft.end() == rleft.find(*itor_r))
			return false;
	}

	return true;
}


void CPythonBackground::Render()
{
	if (!IsMapReady())
		return;

	m_SnowEnvironment.Deform();

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.Render();
	if (m_bVisibleGuildArea)
		rkMap.RenderMarkedArea();
}

void CPythonBackground::RenderSnow()
{
	m_SnowEnvironment.Render();
}

void CPythonBackground::SetRainMode(bool bEnable)
{
	if (m_pkMap)
		((CMapOutdoor*)m_pkMap)->SetRainMode(bEnable);
}

bool CPythonBackground::IsRainMode() const
{
	if (!m_pkMap)
		return false;
	return ((CMapOutdoor*)m_pkMap)->IsRainMode();
}

void CPythonBackground::RenderRain()
{
	if (!IsMapReady())
		return;
	GetMapOutdoorRef().RenderRain();
}

void CPythonBackground::RenderPCBlocker()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderPCBlocker();
}

void CPythonBackground::RenderCollision()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderCollision();
}

void CPythonBackground::RenderCharacterShadowToTexture()
{
	extern bool GRAPHICS_CAPS_CAN_NOT_DRAW_SHADOW;
	if (GRAPHICS_CAPS_CAN_NOT_DRAW_SHADOW)
		return;

	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	DWORD t1 = ELTimer_GetMSec();

	static DWORD s_dwShadowFrame = 0;
	static D3DXVECTOR3 s_vLastFarCamTarget(0.0f, 0.0f, 0.0f);
	++s_dwShadowFrame;

	bool bUpdateFarCascade = true;
	if (rkMap.HasFarShadowCascade())
	{
		CCamera* pCam = CCameraManager::Instance().GetCurrentCamera();
		const D3DXVECTOR3 vCurTarget = pCam ? pCam->GetTarget() : D3DXVECTOR3(0.0f, 0.0f, 0.0f);
		const float dx = vCurTarget.x - s_vLastFarCamTarget.x;
		const float dy = vCurTarget.y - s_vLastFarCamTarget.y;
		if ((s_dwShadowFrame & 1) != 0 && (dx * dx + dy * dy) < (128.0f * 128.0f))
			bUpdateFarCascade = false;
		else
			s_vLastFarCamTarget = vCurTarget;
	}

#if defined(ENABLE_SHADOW_RENDER_QUALITY_OPTION)
	switch (m_eShadowTargetLevel)
	{
	case SHADOW_TARGET_GROUND_AND_SOLO:
	case SHADOW_TARGET_ALL:
	{
		D3DXMATRIX matWorld;
		STATEMANAGER.GetTransform(D3DTS_WORLD, &matWorld);
		CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
		const int iCascadeCount = (rkMap.HasFarShadowCascade() && bUpdateFarCascade) ? 2 : 1;
		for (int iCascade = 0; iCascade < iCascadeCount; ++iCascade)
		{
			if (rkMap.BeginRenderCharacterShadowToTexture(iCascade))
			{
				if (m_eShadowTargetLevel == SHADOW_TARGET_GROUND_AND_SOLO)
					rkChrMgr.RenderShadowMainInstance();
				else
					rkChrMgr.RenderShadowAllInstances(iCascade);

				rkMap.RenderDirectionalShadowCasters();
			}
			rkMap.EndRenderCharacterShadowToTexture();
		}
		STATEMANAGER.SetTransform(D3DTS_WORLD, &matWorld);
	}
	break;

	}
#else
	if (m_eShadowLevel == SHADOW_ALL ||
		m_eShadowLevel == SHADOW_ALL_HIGH ||
		m_eShadowLevel == SHADOW_ALL_MAX ||
		m_eShadowLevel == SHADOW_GROUND_AND_SOLO)
	{
		D3DXMATRIX matWorld;
		STATEMANAGER.GetTransform(D3DTS_WORLD, &matWorld);
		CPythonCharacterManager& rkChrMgr = CPythonCharacterManager::Instance();
		const int iCascadeCount = (rkMap.HasFarShadowCascade() && bUpdateFarCascade) ? 2 : 1;
		for (int iCascade = 0; iCascade < iCascadeCount; ++iCascade)
		{
			if (rkMap.BeginRenderCharacterShadowToTexture(iCascade))
			{
				if (m_eShadowLevel == SHADOW_GROUND_AND_SOLO)
					rkChrMgr.RenderShadowMainInstance();
				else
					rkChrMgr.RenderShadowAllInstances(iCascade);

				rkMap.RenderDirectionalShadowCasters();
			}
			rkMap.EndRenderCharacterShadowToTexture();
		}
		STATEMANAGER.SetTransform(D3DTS_WORLD, &matWorld);
	}
#endif

	DWORD t2 = ELTimer_GetMSec();

	m_dwRenderShadowTime = t2 - t1;
}

inline float Interpolate(float fStart, float fEnd, float fPercent)
{
	return fStart + (fEnd - fStart) * fPercent;
}
struct CollisionChecker
{
	bool isBlocked;
	CInstanceBase* pInstance;
	CollisionChecker(CInstanceBase* pInstance) : pInstance(pInstance), isBlocked(false) {}
	void operator () (CGraphicObjectInstance* pOpponent)
	{
		if (isBlocked)
			return;

		if (!pOpponent)
			return;

		if (pInstance->IsBlockObject(*pOpponent))
			isBlocked = true;
	}
};

struct CollisionAdjustChecker
{
	bool isBlocked;
	CInstanceBase* pInstance;
	CollisionAdjustChecker(CInstanceBase* pInstance) : pInstance(pInstance), isBlocked(false) {}
	void operator () (CGraphicObjectInstance* pOpponent)
	{
		if (!pOpponent)
			return;

		if (pInstance->AvoidObject(*pOpponent))
			isBlocked = true;
	}
};

bool CPythonBackground::CheckAdvancing(CInstanceBase* pInstance)
{
	if (!IsMapReady())
		return true;

#if defined(__GM_THROUGH_EVERYTHING__)
	if (pInstance->IsPC() && pInstance->IsGameMaster() && pInstance->IsWalking())
		return false;
#endif

	Vector3d center;
	float radius;
	pInstance->GetGraphicThingInstanceRef().GetBoundingSphere(center, radius);

	CCullingManager& rkCullingMgr = CCullingManager::Instance();

	CollisionAdjustChecker kCollisionAdjustChecker(pInstance);
	rkCullingMgr.ForInRange(center, radius, &kCollisionAdjustChecker);
	if (kCollisionAdjustChecker.isBlocked)
	{
		CollisionChecker kCollisionChecker(pInstance);
		rkCullingMgr.ForInRange(center, radius, &kCollisionChecker);
		if (kCollisionChecker.isBlocked)
		{
			pInstance->BlockMovement();
			return true;
		}
		else
		{
			pInstance->NEW_MoveToDestPixelPositionDirection(pInstance->NEW_GetDstPixelPositionRef());
		}
		return false;
	}
	return false;
}

void CPythonBackground::RenderSky()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderSky();
}

void CPythonBackground::RenderCloud()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderCloud();
}

void CPythonBackground::RenderWater()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderWater();
}

void CPythonBackground::RenderEffect()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderEffect();
}

void CPythonBackground::RenderBeforeLensFlare()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderBeforeLensFlare();
}

void CPythonBackground::RenderAfterLensFlare()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderAfterLensFlare();
}

void CPythonBackground::RenderGodRays()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RenderGodRays();
}

void CPythonBackground::ClearGuildArea()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.ClearGuildArea();
}

void CPythonBackground::RegisterGuildArea(int isx, int isy, int iex, int iey)
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.RegisterGuildArea(isx, isy, iex, iey);
}

void CPythonBackground::SetCharacterDirLight()
{
	if (!IsMapReady())
		return;

	if (!mc_pcurEnvironmentData)
		return;

	if (GetAtmospherePreset() != 4)
		SetAtmospherePreset(GetAtmospherePreset());

	STATEMANAGER.SetLight(0, &mc_pcurEnvironmentData->DirLights[ENV_DIRLIGHT_CHARACTER]);
}

void CPythonBackground::SetBackgroundDirLight()
{
	if (!IsMapReady())
		return;
	if (!mc_pcurEnvironmentData)
		return;

	if (GetAtmospherePreset() != 4)
		SetAtmospherePreset(GetAtmospherePreset());

	STATEMANAGER.SetLight(0, &mc_pcurEnvironmentData->DirLights[ENV_DIRLIGHT_BACKGROUND]);
}

void CPythonBackground::GlobalPositionToLocalPosition(LONG& rGlobalX, LONG& rGlobalY)
{
	rGlobalX -= m_dwBaseX;
	rGlobalY -= m_dwBaseY;
}

void CPythonBackground::LocalPositionToGlobalPosition(LONG& rLocalX, LONG& rLocalY)
{
	rLocalX += m_dwBaseX;
	rLocalY += m_dwBaseY;
}

void CPythonBackground::RegisterDungeonMapName(const char* c_szMapName)
{
	m_kSet_strDungeonMapName.insert(c_szMapName);
}

CPythonBackground::TMapInfo* CPythonBackground::GlobalPositionToMapInfo(DWORD dwGlobalX, DWORD dwGlobalY)
{
	TMapInfoVector::iterator f = std::find_if(m_kVct_kMapInfo.begin(), m_kVct_kMapInfo.end(), SFindWarpMapName(dwGlobalX, dwGlobalY));
	if (f == m_kVct_kMapInfo.end())
		return NULL;

	return &(*f);
}

void CPythonBackground::Warp(DWORD dwX, DWORD dwY)
{
	TMapInfo* pkMapInfo = GlobalPositionToMapInfo(dwX, dwY);
	if (!pkMapInfo)
	{
		TraceError("NOT_FOUND_GLOBAL_POSITION(%d, %d)", dwX, dwY);
		return;
	}

	RefreshShadowLevel();
	TMapInfo& rMapInfo = *pkMapInfo;
	assert((dwX >= rMapInfo.m_dwBaseX) && (dwY >= rMapInfo.m_dwBaseY));

	if (!LoadMap(rMapInfo.m_strName, float(dwX - rMapInfo.m_dwBaseX), float(dwY - rMapInfo.m_dwBaseY), 0))
	{
		// LOAD_MAP_ERROR_HANDLING
		PostQuitMessage(0);
		// END_OF_LOAD_MAP_ERROR_HANDLING
		return;
	}

	CPythonMiniMap::Instance().LoadAtlas();

	m_dwBaseX = rMapInfo.m_dwBaseX;
	m_dwBaseY = rMapInfo.m_dwBaseY;

	m_strMapName = rMapInfo.m_strName;

	SetXMaxTree(m_iXMasTreeGrade);

	if (m_kSet_strDungeonMapName.end() != m_kSet_strDungeonMapName.find(m_strMapName))
	{
		EnableTerrainOnlyForHeight();

		CMapOutdoor& rkMap = GetMapOutdoorRef();
		rkMap.EnablePortal(TRUE);
	}

	m_kSet_iShowingPortalID.clear();
	m_kMap_dwTargetID_dwChrID.clear();
	m_kMap_dwID_kReserveTargetEffect.clear();
}

void CPythonBackground::VisibleGuildArea()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.VisibleMarkedArea();

	m_bVisibleGuildArea = TRUE;
}

void CPythonBackground::DisableGuildArea()
{
	if (!IsMapReady())
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.DisableMarkedArea();

	m_bVisibleGuildArea = FALSE;
}

const char* CPythonBackground::GetWarpMapName()
{
	return m_strMapName.c_str();
}

#if defined(ENABLE_ENVIRONMENT_EFFECT_OPTION)
bool CPythonBackground::IsBoomMap()
{
	std::vector<std::string> mapVec{
		"season1/metin2_map_sungzi_flame_hill_01",
		"season1/metin2_map_sungzi_flame_hill_02",
		"season1/metin2_map_sungzi_flame_hill_03",
		"season1/metin2_map_sungzi_desert_01",
		"season1/metin2_map_sungzi_desert_hill_01",
		"season1/metin2_map_sungzi_desert_hill_02",
		"season1/metin2_map_sungzi_desert_hill_03",
		"season2/metin2_map_empirewar03",
		"metin2_map_devilsCatacomb",
		"metin2_map_Mt_Thunder",
		"metin2_map_n_flame_dungeon_01",
		"metin2_map_n_snow_dungeon_01",
		"metin2_map_spiderdungeon_01",
		"metin2_map_spiderdungeon_02",
		"metin2_map_spiderdungeon_03",
		"metin2_map_deviltower1",
		"metin2_map_dawnmist_dungeon_01",
		"metin2_map_Mt_Th_dungeon_01",
		"metin2_12zi_stage",
		"metin2_map_n_flame_dragon",
		"metin2_map_defensewave",
		"metin2_map_defensewave_port",
		"metin2_map_mists_of_island",
		"metin2_map_miniboss_01",
		"metin2_map_miniboss_02",
		"metin2_map_labyrinth",
		"metin2_map_boss_crack_skipia",
		"metin2_map_boss_crack_flame",
		"metin2_map_boss_crack_snow",
		"metin2_map_boss_crack_dawnmist",
		"metin2_map_boss_awaken_skipia",
		"metin2_map_boss_awaken_flame",
		"metin2_map_boss_awaken_snow",
		"metin2_map_boss_awaken_dawnmist",
		"metin2_map_elemental_01",
		"metin2_map_elemental_02",
		"metin2_map_elemental_03",
		"metin2_map_elemental_04",
		"metin2_map_smhdungeon_01",
		"metin2_map_smhdungeon_02",
		"metin2_map_snake_temple_02",
		"metin2_map_whitedragoncave_01",
		"metin2_map_whitedragoncave_02",
		"metin2_map_whitedragoncave_boss",
		"metin2_map_anglar_dungeon_01",
		"metin2_map_otherworld_01",
		"metin2_map_otherworld_02",
		"metin2_map_otherworld_03",
		"metin2_map_otherworld_04",
		"metin2_map_smhgate_a1",
		"metin2_map_smhgate_b1",
		"metin2_map_smhgate_c1",
		"metin2_map_smhgate_threeway",
		"metin2_map_smhgate_desert",
		"metin2_map_smhgate_flame",
		"metin2_map_smhgate_snow",
		"metin2_map_smhgate_devils",
		"metin2_map_smhgate_dawnmist"
	};

	if (std::find(std::begin(mapVec), std::end(mapVec), m_strMapName.c_str()) != std::end(mapVec))
		return false;

	return true;
}

void CPythonBackground::SetAtmospherePreset(int iPreset)
{
	SaveAtmospherePresetToFile(iPreset);
	if (!m_pkMap)
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.SetAtmospherePreset(iPreset);

	if (mc_pcurEnvironmentData)
	{
		struct TOrigEnvLight
		{
			D3DVECTOR Direction;
			D3DCOLORVALUE Diffuse;
			D3DCOLORVALUE Ambient;
			D3DMATERIAL9 Material;
			D3DXCOLOR FogColor;
		};
		static std::map<const TEnvironmentData*, TOrigEnvLight> s_origEnvMap;

		TEnvironmentData* pEnv = (TEnvironmentData*)mc_pcurEnvironmentData;
		if (s_origEnvMap.find(pEnv) == s_origEnvMap.end())
		{
			TOrigEnvLight orig;
			orig.Direction = pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction;
			orig.Diffuse   = pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Diffuse;
			orig.Ambient   = pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Ambient;
			orig.Material  = pEnv->Material;
			orig.FogColor  = pEnv->FogColor;
			s_origEnvMap[pEnv] = orig;
		}

		if (iPreset == 4)
		{
			const TOrigEnvLight& orig = s_origEnvMap[pEnv];
			pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction = orig.Direction;
			pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Diffuse   = orig.Diffuse;
			pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Ambient   = orig.Ambient;
			pEnv->DirLights[ENV_DIRLIGHT_CHARACTER].Direction  = orig.Direction;
			pEnv->DirLights[ENV_DIRLIGHT_CHARACTER].Diffuse    = orig.Diffuse;
			pEnv->DirLights[ENV_DIRLIGHT_CHARACTER].Ambient    = orig.Ambient;
			pEnv->Material = orig.Material;
			pEnv->FogColor = orig.FogColor;
			STATEMANAGER.SetAtmosphereLightTint(D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f));
			STATEMANAGER.SetSunDirection(D3DXVECTOR3(orig.Direction.x, orig.Direction.y, orig.Direction.z));
			STATEMANAGER.SetRenderState(D3DRS_FOGCOLOR, (DWORD)orig.FogColor);
			CSpeedTreeForestDirectX8::Instance().SetAtmosphereTint(D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f));
			const float afDir[3] = { orig.Direction.x, orig.Direction.y, orig.Direction.z };
			const float afAmb[4] = { orig.Ambient.r, orig.Ambient.g, orig.Ambient.b, 1.0f };
			const float afDif[4] = { orig.Diffuse.r, orig.Diffuse.g, orig.Diffuse.b, 1.0f };
			CSpeedTreeForestDirectX8::Instance().SetLight(afDir, afAmb, afDif);
		}
		else
		{
			D3DXVECTOR3 v3SunDir;
			D3DXCOLOR kSunCol, kZenithCol, kHorizonCol, kFogCol;
			float fStars = 0.0f;
			rkMap.GetActiveAtmosphere(v3SunDir, kSunCol, kZenithCol, kHorizonCol, kFogCol, fStars);

			D3DXCOLOR kAmbient(0.50f, 0.52f, 0.56f, 1.0f);
			if (iPreset == 1) // Sunset
				kAmbient = D3DXCOLOR(0.45f, 0.34f, 0.28f, 1.0f);
			else if (iPreset == 2) // Dawn
				kAmbient = D3DXCOLOR(0.44f, 0.34f, 0.36f, 1.0f);
			else if (iPreset == 3) // Moonlit Night
				kAmbient = D3DXCOLOR(0.24f, 0.28f, 0.38f, 1.0f);
			else if (iPreset == 5) // Zifiri Gece (Pitch-Black Night)
				kAmbient = D3DXCOLOR(0.08f, 0.08f, 0.10f, 1.0f);

			pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction = v3SunDir;
			pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Diffuse   = kSunCol;
			pEnv->DirLights[ENV_DIRLIGHT_BACKGROUND].Ambient   = kAmbient;

			pEnv->DirLights[ENV_DIRLIGHT_CHARACTER].Direction  = v3SunDir;
			pEnv->DirLights[ENV_DIRLIGHT_CHARACTER].Diffuse    = kSunCol;
			pEnv->DirLights[ENV_DIRLIGHT_CHARACTER].Ambient    = kAmbient;

			D3DXCOLOR kTint(1.0f, 1.0f, 1.0f, 1.0f);
			if (iPreset == 1) // Sunset: warm golden-orange * 0.78
				kTint = D3DXCOLOR(0.78f, 0.56f, 0.39f, 1.0f);
			else if (iPreset == 2) // Dawn: soft crimson-purple * 0.72
				kTint = D3DXCOLOR(0.684f, 0.518f, 0.590f, 1.0f);
			else if (iPreset == 3) // Moonlit Night: cool silver-blue
				kTint = D3DXCOLOR(0.42f, 0.48f, 0.65f, 1.0f);
			else if (iPreset == 5) // Zifiri Gece: pitch-black night
				kTint = D3DXCOLOR(0.14f, 0.15f, 0.20f, 1.0f);

			pEnv->Material.Diffuse  = kTint;
			pEnv->Material.Ambient  = D3DXCOLOR(kTint.r * 0.75f, kTint.g * 0.75f, kTint.b * 0.75f, 1.0f);
			pEnv->Material.Emissive = D3DXCOLOR(0.0f, 0.0f, 0.0f, 0.0f);
			STATEMANAGER.SetAtmosphereLightTint(kTint);
			STATEMANAGER.SetSunDirection(v3SunDir);

			D3DXCOLOR kTreeTint(1.0f, 1.0f, 1.0f, 1.0f);
			if (iPreset == 1)
				kTreeTint = D3DXCOLOR(1.0f, 0.72f, 0.55f, 1.0f);
			else if (iPreset == 2)
				kTreeTint = D3DXCOLOR(0.95f, 0.75f, 0.80f, 1.0f);
			else if (iPreset == 3)
				kTreeTint = D3DXCOLOR(0.45f, 0.52f, 0.70f, 1.0f);
			else if (iPreset == 5)
				kTreeTint = D3DXCOLOR(0.16f, 0.16f, 0.22f, 1.0f);

			CSpeedTreeForestDirectX8::Instance().SetAtmosphereTint(kTreeTint);
			const float afDir[3] = { v3SunDir.x, v3SunDir.y, v3SunDir.z };
			const float afAmb[4] = { kAmbient.r, kAmbient.g, kAmbient.b, 1.0f };
			const float afDif[4] = { kSunCol.r, kSunCol.g, kSunCol.b, 1.0f };
			CSpeedTreeForestDirectX8::Instance().SetLight(afDir, afAmb, afDif);

			pEnv->FogColor = kFogCol;
			STATEMANAGER.SetRenderState(D3DRS_FOGCOLOR, (DWORD)kFogCol);
		}
	}
}

int CPythonBackground::GetAtmospherePreset() const
{
	if (!m_pkMap)
		return LoadSavedAtmospherePreset();

	return ((CMapOutdoor*)m_pkMap)->GetAtmospherePreset();
}

void CPythonBackground::SetShadowDistance(int iLevel)
{
	if (!m_pkMap)
		return;

	GetMapOutdoorRef().SetShadowDistance(iLevel);
}

void CPythonBackground::SetShadowDistanceFloat(float fDistance)
{
	if (!m_pkMap)
		return;

	GetMapOutdoorRef().SetShadowDistanceFloat(fDistance);
}

int CPythonBackground::GetShadowDistance() const
{
	if (!m_pkMap)
		return 2;

	return ((CMapOutdoor*)m_pkMap)->GetShadowDistance();
}
#endif

void CPythonBackground::ChangeToDay()
{
	m_iDayMode = DAY_MODE_LIGHT;
}

void CPythonBackground::ChangeToNight()
{
	m_iDayMode = DAY_MODE_DARK;
}

void CPythonBackground::EnableSnowEnvironment()
{
	m_SnowEnvironment.Enable();
}

void CPythonBackground::DisableSnowEnvironment()
{
	m_SnowEnvironment.Disable();
}

const D3DXVECTOR3 c_v3TreePos = D3DXVECTOR3(76500.0f, -60900.0f, 20215.0f);

void CPythonBackground::SetXMaxTree(int iGrade)
{
	if (!m_pkMap)
		return;

	assert(iGrade >= 0 && iGrade <= 3);
	m_iXMasTreeGrade = iGrade;

	CMapOutdoor& rkMap = GetMapOutdoorRef();

	if ("map_n_snowm_01" != m_strMapName)
	{
		rkMap.XMasTree_Destroy();
		return;
	}

	if (0 == iGrade)
	{
		rkMap.XMasTree_Destroy();
		return;
	}

	//////////////////////////////////////////////////////////////////////

	iGrade -= 1;
	iGrade = max(iGrade, 0);
	iGrade = min(iGrade, 2);

	static std::string s_strTreeName[3] = {
		"d:/ymir work/tree/christmastree1.spt",
		"d:/ymir work/tree/christmastree2.spt",
		"d:/ymir work/tree/christmastree3.spt"
	};
	static std::string s_strEffectName[3] = {
		"d:/ymir work/effect/etc/christmas_tree/tree_1s.mse",
		"d:/ymir work/effect/etc/christmas_tree/tree_2s.mse",
		"d:/ymir work/effect/etc/christmas_tree/tree_3s.mse",
	};
	rkMap.XMasTree_Set(c_v3TreePos.x, c_v3TreePos.y, c_v3TreePos.z, s_strTreeName[iGrade].c_str(), s_strEffectName[iGrade].c_str());
}

void CPythonBackground::CreateTargetEffect(DWORD dwID, DWORD dwChrVID)
{
	m_kMap_dwTargetID_dwChrID.insert(std::make_pair(dwID, dwChrVID));
}

void CPythonBackground::CreateTargetEffect(DWORD dwID, long lx, long ly)
{
	if (m_kMap_dwTargetID_dwChrID.end() != m_kMap_dwTargetID_dwChrID.find(dwID))
		return;

	CMapOutdoor& rkMap = GetMapOutdoorRef();

	DWORD dwBaseX;
	DWORD dwBaseY;
	rkMap.GetBaseXY(&dwBaseX, &dwBaseY);

	int ilx = +(lx - int(dwBaseX));
	int ily = -(ly - int(dwBaseY));

	float fHeight = rkMap.GetHeight(float(ilx), float(ily));

	if (0.0f == fHeight)
	{
		SReserveTargetEffect ReserveTargetEffect;
		ReserveTargetEffect.ilx = ilx;
		ReserveTargetEffect.ily = ily;
		m_kMap_dwID_kReserveTargetEffect.insert(std::make_pair(dwID, ReserveTargetEffect));
		return;
	}

	CreateSpecialEffect(dwID, ilx, ily, fHeight, g_strEffectName.c_str());
}

void CPythonBackground::DeleteTargetEffect(DWORD dwID)
{
	if (m_kMap_dwID_kReserveTargetEffect.end() != m_kMap_dwID_kReserveTargetEffect.find(dwID))
		m_kMap_dwID_kReserveTargetEffect.erase(dwID);

	if (m_kMap_dwTargetID_dwChrID.end() != m_kMap_dwTargetID_dwChrID.find(dwID))
		m_kMap_dwTargetID_dwChrID.erase(dwID);

	DeleteSpecialEffect(dwID);
}

void CPythonBackground::CreateSpecialEffect(DWORD dwID, float fx, float fy, float fz, const char* c_szFileName)
{
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.SpecialEffect_Create(dwID, fx, fy, fz, c_szFileName);
}

void CPythonBackground::DeleteSpecialEffect(DWORD dwID)
{
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	rkMap.SpecialEffect_Delete(dwID);
}

#if defined(ENABLE_OX_RENDER_AREA)
void CPythonBackground::RenderOXEventArea(OXArea eArea)
{
	if (m_strMapName != "season1/metin2_map_oxevent")
		return;

	ClearGuildArea();
	DisableGuildArea();

	switch (eArea)
	{
	case OXArea::OXEVENT_AREA_O:
		RegisterGuildArea(26199, 22899, 29800, 26400);
		VisibleGuildArea();
		break;
	case OXArea::OXEVENT_AREA_X:
		RegisterGuildArea(22199, 22899, 25900, 26400);
		VisibleGuildArea();
		break;
	}
}
#endif

#if defined(ENABLE_SUNGMA_ATTR)
bool CPythonBackground::HasSungMaAttr()
{
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	return rkMap.HasSungMaAttr();
}

const CMapBase::SSungmaAttr& CPythonBackground::GetSungMaAttrData()
{
	CMapOutdoor& rkMap = GetMapOutdoorRef();
	return rkMap.GetSungMaAttrData();
}
#endif
