#include "StdAfx.h"
#include "MapOutdoor.h"
#include "TerrainPatch.h"
#include "AreaTerrain.h"
#include "TerrainQuadtree.h"

#include "../EterLib/Camera.h"
#include "../EterLib/StateManager.h"

#define MAX_RENDER_SPALT 150

CArea::TCRCWithNumberVector m_dwRenderedCRCWithNumberVector;

CMapOutdoor::TTerrainNumVector CMapOutdoor::FSortPatchDrawStructWithTerrainNum::m_TerrainNumVector;

void CMapOutdoor::RenderTerrain()
{
	if (!IsVisiblePart(PART_TERRAIN))
		return;

	if (!m_bSettingTerrainVisible)
		return;

	// Inserted by levites
	if (!m_pTerrainPatchProxyList)
		return;

	CCamera* pCamera = CCameraManager::Instance().GetCurrentCamera();
	if (!pCamera)
		return;

	auto vv = ms_matView * ms_matProj;
	BuildViewFrustum(vv);

	D3DXVECTOR3 v3Eye = pCamera->GetEye();
	m_fXforDistanceCaculation = -v3Eye.x;
	m_fYforDistanceCaculation = -v3Eye.y;

	//////////////////////////////////////////////////////////////////////////
	// Push
	m_PatchVector.clear();

	__RenderTerrain_RecurseRenderQuadTree(m_pRootNode);

	// 거리순 정렬
	std::sort(m_PatchVector.begin(), m_PatchVector.end());

	// 그리기 위한 벡터 세팅
	if (CTerrainPatch::SOFTWARE_TRANSFORM_PATCH_ENABLE)
		__RenderTerrain_RenderSoftwareTransformPatch();
	else
		__RenderTerrain_RenderHardwareTransformPatch();
}

void CMapOutdoor::__RenderTerrain_RecurseRenderQuadTree(CTerrainQuadtreeNode* Node, bool bCullCheckNeed)
{
	if (bCullCheckNeed)
	{
		switch (__RenderTerrain_RecurseRenderQuadTree_CheckBoundingCircle(Node->center, Node->radius))
		{
		case VIEW_ALL:
			// all child nodes need not cull check
			bCullCheckNeed = false;
			break;
		case VIEW_PART:
			break;
		case VIEW_NONE:
			// no need to render
			return;
		}
		// if no need cull check more
		// -> bCullCheckNeed = false;
	}

	if (Node->Size == 1)
	{
		D3DXVECTOR3 v3Center = Node->center;
		float fDistance = fMAX(fabs(v3Center.x + m_fXforDistanceCaculation), fabs(-v3Center.y + m_fYforDistanceCaculation));
		__RenderTerrain_AppendPatch(v3Center, fDistance, Node->PatchNum);
	}
	else
	{
		if (Node->NW_Node != NULL)
			__RenderTerrain_RecurseRenderQuadTree(Node->NW_Node, bCullCheckNeed);
		if (Node->NE_Node != NULL)
			__RenderTerrain_RecurseRenderQuadTree(Node->NE_Node, bCullCheckNeed);
		if (Node->SW_Node != NULL)
			__RenderTerrain_RecurseRenderQuadTree(Node->SW_Node, bCullCheckNeed);
		if (Node->SE_Node != NULL)
			__RenderTerrain_RecurseRenderQuadTree(Node->SE_Node, bCullCheckNeed);
	}
}

int	CMapOutdoor::__RenderTerrain_RecurseRenderQuadTree_CheckBoundingCircle(const D3DXVECTOR3& c_v3Center, const float& c_fRadius)
{
	const int count = 6;

	D3DXVECTOR3 center = c_v3Center;
	center.y = -center.y;

	int i;

	float distance[count];
	for (i = 0; i < count; ++i)
	{
		distance[i] = D3DXPlaneDotCoord(&m_plane[i], &center);
		if (distance[i] <= -c_fRadius)
			return VIEW_NONE;
	}

	for (i = 0; i < count; ++i)
	{
		if (distance[i] <= c_fRadius)
			return VIEW_PART;
	}

	return VIEW_ALL;
}

void CMapOutdoor::__RenderTerrain_AppendPatch(const D3DXVECTOR3& c_rv3Center, float fDistance, long lPatchNum)
{
	assert(NULL != m_pTerrainPatchProxyList && "CMapOutdoor::__RenderTerrain_AppendPatch");
	if (!m_pTerrainPatchProxyList[lPatchNum].isUsed())
		return;

	m_pTerrainPatchProxyList[lPatchNum].SetCenterPosition(c_rv3Center);
	m_PatchVector.push_back(std::make_pair(fDistance, lPatchNum));
}

void CMapOutdoor::ApplyLight(DWORD dwVersion, const D3DLIGHT9& c_rkLight)
{
	m_kSTPD.m_dwLightVersion = dwVersion;
	STATEMANAGER.SetLight(0, &c_rkLight);
}

// 2004. 2. 17. myevan. 모든 부분을 보이게 초기화 한다
void CMapOutdoor::InitializeVisibleParts()
{
	m_dwVisiblePartFlags = 0xffffffff;
}

// 2004. 2. 17. myevan. 특정 부분을 보이게 하거나 감추는 함수
void CMapOutdoor::SetVisiblePart(int ePart, bool isVisible)
{
	DWORD dwMask = (1 << ePart);
	if (isVisible)
	{
		m_dwVisiblePartFlags |= dwMask;
	}
	else
	{
		DWORD dwReverseMask = ~dwMask;
		m_dwVisiblePartFlags &= dwReverseMask;
	}
}

// 2004. 2. 17. myevan. 특정 부분이 보이는지 알아내는 함수
bool CMapOutdoor::IsVisiblePart(int ePart)
{
	DWORD dwMask = (1 << ePart);
	if (dwMask & m_dwVisiblePartFlags)
		return true;

	return false;
}

// Splat 개수 제한
void CMapOutdoor::SetSplatLimit(int iSplatNum)
{
	m_iSplatLimit = iSplatNum;
}

std::vector<int>& CMapOutdoor::GetRenderedSplatNum(int* piPatch, int* piSplat, float* pfSplatRatio)
{
	*piPatch = m_iRenderedPatchNum;
	*piSplat = m_iRenderedSplatNum;
	*pfSplatRatio = m_iRenderedSplatNumSqSum / float(m_iRenderedPatchNum);

	return m_RenderedTextureNumVector;
}

CArea::TCRCWithNumberVector& CMapOutdoor::GetRenderedGraphicThingInstanceNum(DWORD* pdwGraphicThingInstanceNum, DWORD* pdwCRCNum)
{
	*pdwGraphicThingInstanceNum = m_dwRenderedGraphicThingInstanceNum;
	*pdwCRCNum = m_dwRenderedCRCNum;

	return m_dwRenderedCRCWithNumberVector;
}

void CMapOutdoor::RenderBeforeLensFlare()
{
	m_LensFlare.DrawBeforeFlare();

	if (!mc_pEnvironmentData)
	{
		TraceError("CMapOutdoor::RenderBeforeLensFlare mc_pEnvironmentData is NULL");
		return;
	}

	m_LensFlare.Compute(mc_pEnvironmentData->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction);
}

void CMapOutdoor::RenderAfterLensFlare()
{
	m_LensFlare.AdjustBrightness();
	m_LensFlare.DrawFlare();
}

void CMapOutdoor::RenderCollision()
{
	for (int i = 0; i < AROUND_AREA_NUM; ++i)
	{
		CArea* pArea;
		if (GetAreaPointer(i, &pArea))
			pArea->RenderCollision();
	}
}

void CMapOutdoor::RenderScreenFiltering()
{
	m_ScreenFilter.Render();
}

void CMapOutdoor::SetAtmospherePreset(int iPreset)
{
	if (iPreset < 0 || iPreset > 5)
		iPreset = 0;
	m_iAtmospherePreset = iPreset;
}

void CMapOutdoor::GetActiveAtmosphere(D3DXVECTOR3& v3SunDir, D3DXCOLOR& kSunCol, D3DXCOLOR& kZenithCol, D3DXCOLOR& kHorizonCol, D3DXCOLOR& kFogCol, float& fStars) const
{
	auto makeDir = [](float fElevDeg, float fAzimDeg) -> D3DXVECTOR3
	{
		float fElev = D3DXToRadian(fElevDeg);
		float fAzim = D3DXToRadian(fAzimDeg);
		// Direction FROM sun TO world
		D3DXVECTOR3 d(-cosf(fElev) * cosf(fAzim), -cosf(fElev) * sinf(fAzim), -sinf(fElev));
		D3DXVec3Normalize(&d, &d);
		return d;
	};

	fStars = 0.0f;
	switch (m_iAtmospherePreset)
	{
	case 0: // Clear Day (28 deg)
		v3SunDir    = makeDir(28.0f, 45.0f);
		kSunCol     = D3DXCOLOR(1.00f, 0.95f, 0.84f, 1.0f);
		kZenithCol  = D3DXCOLOR(0.14f, 0.40f, 0.85f, 1.0f);
		kHorizonCol = D3DXCOLOR(0.58f, 0.80f, 0.98f, 1.0f);
		kFogCol     = D3DXCOLOR(0.62f, 0.76f, 0.90f, 1.0f);
		break;

	case 1: // Golden Sunset (15 deg)
		v3SunDir    = makeDir(15.0f, 35.0f);
		kSunCol     = D3DXCOLOR(1.00f, 0.56f, 0.20f, 1.0f);
		kZenithCol  = D3DXCOLOR(0.16f, 0.14f, 0.36f, 1.0f);
		kHorizonCol = D3DXCOLOR(0.98f, 0.48f, 0.16f, 1.0f);
		kFogCol     = D3DXCOLOR(0.82f, 0.48f, 0.28f, 1.0f);
		fStars      = 0.10f;
		break;

	case 2: // Crimson Dawn (18 deg)
		v3SunDir    = makeDir(18.0f, 65.0f);
		kSunCol     = D3DXCOLOR(1.00f, 0.50f, 0.44f, 1.0f);
		kZenithCol  = D3DXCOLOR(0.20f, 0.16f, 0.38f, 1.0f);
		kHorizonCol = D3DXCOLOR(0.92f, 0.36f, 0.42f, 1.0f);
		kFogCol     = D3DXCOLOR(0.76f, 0.42f, 0.46f, 1.0f);
		fStars      = 0.15f;
		break;

	case 3: // Moonlit Night (32 deg)
		v3SunDir    = makeDir(32.0f, 50.0f);
		kSunCol     = D3DXCOLOR(0.45f, 0.60f, 0.88f, 1.0f);
		kZenithCol  = D3DXCOLOR(0.02f, 0.04f, 0.10f, 1.0f);
		kHorizonCol = D3DXCOLOR(0.08f, 0.14f, 0.26f, 1.0f);
		kFogCol     = D3DXCOLOR(0.06f, 0.10f, 0.18f, 1.0f);
		fStars      = 1.0f;
		break;

	case 5: // Zifiri Gece (Pitch-Black Night for Dynamic Effect Lights)
		v3SunDir    = makeDir(35.0f, 50.0f);
		kSunCol     = D3DXCOLOR(0.08f, 0.09f, 0.14f, 1.0f);
		kZenithCol  = D3DXCOLOR(0.005f, 0.008f, 0.018f, 1.0f);
		kHorizonCol = D3DXCOLOR(0.018f, 0.022f, 0.040f, 1.0f);
		kFogCol     = D3DXCOLOR(0.015f, 0.018f, 0.032f, 1.0f);
		fStars      = 1.0f;
		break;

	case 4: // Map Default (.msenv)
	default:
		v3SunDir    = D3DXVECTOR3(-0.577f, -0.408f, -0.707f);
		kSunCol     = D3DXCOLOR(1.00f, 0.95f, 0.85f, 1.0f);
		kZenithCol  = D3DXCOLOR(0.18f, 0.42f, 0.80f, 1.0f);
		kHorizonCol = D3DXCOLOR(0.55f, 0.72f, 0.90f, 1.0f);
		kFogCol     = D3DXCOLOR(0.55f, 0.65f, 0.75f, 1.0f);
		if (mc_pEnvironmentData)
		{
			D3DXVECTOR3 v3EnvDir = mc_pEnvironmentData->DirLights[ENV_DIRLIGHT_BACKGROUND].Direction;
			if (D3DXVec3LengthSq(&v3EnvDir) > 0.0001f)
				D3DXVec3Normalize(&v3SunDir, &v3EnvDir);
			kSunCol = mc_pEnvironmentData->DirLights[ENV_DIRLIGHT_BACKGROUND].Diffuse;
			kFogCol = mc_pEnvironmentData->FogColor;
			if (!mc_pEnvironmentData->SkyBoxGradientColorVector.empty())
			{
				const TColor& cTop = mc_pEnvironmentData->SkyBoxGradientColorVector[0].m_FirstColor;
				const TColor& cBot = mc_pEnvironmentData->SkyBoxGradientColorVector[0].m_SecondColor;
				kZenithCol  = D3DXCOLOR(cTop.r, cTop.g, cTop.b, 1.0f);
				kHorizonCol = D3DXCOLOR(cBot.r, cBot.g, cBot.b, 1.0f);
			}
			else
			{
				kHorizonCol = kFogCol;
			}
		}
		break;
	}
}

void CMapOutdoor::RenderSky()
{
	if (IsVisiblePart(PART_SKY))
	{
		D3DXVECTOR3 v3SunDir;
		D3DXCOLOR kSunCol, kZenithCol, kHorizonCol, kFogCol;
		float fStars = 0.0f;
		GetActiveAtmosphere(v3SunDir, kSunCol, kZenithCol, kHorizonCol, kFogCol, fStars);
		const float fGlareScale = (m_iAtmospherePreset == 0 || m_iAtmospherePreset == 4) ? 0.40f : 1.0f;
		m_SkyBox.RenderAtmospheric(v3SunDir, kSunCol, kZenithCol, kHorizonCol, fStars, fGlareScale);
	}
}

void CMapOutdoor::RenderCloud()
{
	if (IsVisiblePart(PART_CLOUD))
		m_SkyBox.RenderCloud();
}

void CMapOutdoor::RenderTree()
{
	if (IsVisiblePart(PART_TREE))
		CSpeedTreeForestDirectX8::Instance().Render();
}

void CMapOutdoor::SetInverseViewAndDynamicShaodwMatrices()
{
	CCamera* pCamera = CCameraManager::Instance().GetCurrentCamera();

	if (!pCamera)
		return;

	m_matViewInverse = pCamera->GetInverseViewMatrix();

	D3DXVECTOR3 v3LightEye, v3Target;
	GetShadowLightVectors(v3LightEye, v3Target);

	D3DXVECTOR3 v3SunDir = v3Target - v3LightEye;
	D3DXVec3Normalize(&v3SunDir, &v3SunDir);
	D3DXVECTOR3 vv(0.0f, 0.0f, 1.0f);
	if (fabsf(v3SunDir.z) > 0.99f)
		vv = D3DXVECTOR3(0.0f, 1.0f, 0.0f);

	D3DXMatrixLookAtRH(&m_matLightView, &v3LightEye, &v3Target, &vv);
	m_matDynamicShadow = m_matViewInverse * m_matLightView * m_matDynamicShadowScale;
}

void CMapOutdoor::OnRender()
{
#ifdef __PERFORMANCE_CHECKER__
	DWORD t1 = ELTimer_GetMSec();
	SetInverseViewAndDynamicShaodwMatrices();

	SetBlendOperation();
	DWORD t2 = ELTimer_GetMSec();
	RenderArea();
	DWORD t3 = ELTimer_GetMSec();
	if (!m_bEnableTerrainOnlyForHeight)
		RenderTerrain();
	DWORD t4 = ELTimer_GetMSec();
	RenderTree();
	DWORD t5 = ELTimer_GetMSec();
	DWORD tEnd = ELTimer_GetMSec();

	if (tEnd - t1 < 7)
		return;

	static FILE* fp = fopen("perf_map_render.txt", "w");
	fprintf(fp, "MAP.Total %d (Time %d)\n", tEnd - t1, ELTimer_GetMSec());
	fprintf(fp, "MAP.ENV %d\n", t2 - t1);
	fprintf(fp, "MAP.OBJ %d\n", t3 - t2);
	fprintf(fp, "MAP.TRN %d\n", t4 - t3);
	fprintf(fp, "MAP.TRE %d\n", t5 - t4);

#else
	SetInverseViewAndDynamicShaodwMatrices();

	SetBlendOperation();
	RenderArea();
	RenderTree();
	if (!m_bEnableTerrainOnlyForHeight)
		RenderTerrain();
	RenderBlendArea();
#endif
}

struct FAreaRenderShadow
{
	void operator () (CGraphicObjectInstance* pInstance)
	{
		pInstance->RenderShadow();
		pInstance->Hide();
	}
};

struct FPCBlockerHide
{
	void operator () (CGraphicObjectInstance* pInstance)
	{
		pInstance->Hide();
	}
};

struct FRenderPCBlocker
{
	void operator () (CGraphicObjectInstance* pInstance)
	{
		pInstance->Show();
		CGraphicThingInstance* pThingInstance = dynamic_cast <CGraphicThingInstance*> (pInstance);
		if (pThingInstance != NULL)
		{
			if (pThingInstance->HaveBlendThing())
			{
				STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
				pThingInstance->BlendRender();
				return;
			}
		}
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

		pInstance->RenderPCBlocker();
	}
};

void CMapOutdoor::RenderEffect()
{
	if (!IsVisiblePart(PART_OBJECT))
		return;
	for (int i = 0; i < AROUND_AREA_NUM; ++i)
	{
		CArea* pArea;
		if (GetAreaPointer(i, &pArea))
		{
			pArea->RenderEffect();
		}
	}
}

struct CMapOutdoor_LessThingInstancePtrRenderOrder
{
	bool operator() (CGraphicThingInstance* pkLeft, CGraphicThingInstance* pkRight)
	{
		// TODO : Camera위치기반으로 소팅
		CCamera* pCurrentCamera = CCameraManager::Instance().GetCurrentCamera();
		const D3DXVECTOR3& c_rv3CameraPos = pCurrentCamera->GetEye();
		const D3DXVECTOR3& c_v3LeftPos = pkLeft->GetPosition();
		const D3DXVECTOR3& c_v3RightPos = pkRight->GetPosition();
		const auto vv = D3DXVECTOR3(c_rv3CameraPos - c_v3RightPos);
		const auto vv2 = D3DXVECTOR3(c_rv3CameraPos - c_v3LeftPos);

		return D3DXVec3LengthSq(&vv2) < D3DXVec3LengthSq(&vv);
	}
};

struct CMapOutdoor_FOpaqueThingInstanceRender
{
	inline void operator () (CGraphicThingInstance* pkThingInst)
	{
		pkThingInst->Render();
	}
};
struct CMapOutdoor_FBlendThingInstanceRender
{
	inline void operator () (CGraphicThingInstance* pkThingInst)
	{
		pkThingInst->BlendRender();
	}
};

void CMapOutdoor::RenderArea(bool bRenderAmbience)
{
	if (!IsVisiblePart(PART_OBJECT))
		return;

	m_dwRenderedCRCNum = 0;
	m_dwRenderedGraphicThingInstanceNum = 0;
	m_dwRenderedCRCWithNumberVector.clear();

	// NOTE - 20041201.levites.던젼 그림자 추가
	for (int j = 0; j < AROUND_AREA_NUM; ++j)
	{
		CArea* pArea;
		if (GetAreaPointer(j, &pArea))
		{
			pArea->RenderDungeon();
		}
	}

#ifndef WORLD_EDITOR
	// PCBlocker
	std::for_each(m_PCBlockerVector.begin(), m_PCBlockerVector.end(), FPCBlockerHide());

	// Shadow Receiver (disabled on buildings/bridges to prevent self-shadowing darkening)
	if (false && m_bDrawShadow && m_bDrawChrShadow)
	{
		if (mc_pEnvironmentData != NULL)
			STATEMANAGER.SetRenderState(D3DRS_FOGCOLOR, 0xFFFFFFFF);

		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
		STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);

		// Transform
		STATEMANAGER.SaveTransform(D3DTS_TEXTURE1, &m_matDynamicShadow);
		STATEMANAGER.SetTexture(1, m_lpCharacterShadowMapTexture[0]);

		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_BORDER);
		STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_BORDER);
		STATEMANAGER.SaveSamplerState(1, D3DSAMP_BORDERCOLOR, 0xFFFFFFFF);

		std::for_each(m_ShadowReceiverVector.begin(), m_ShadowReceiverVector.end(), FAreaRenderShadow());

		STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXCOORDINDEX);
		STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS);
		STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSU);
		STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSV);
		STATEMANAGER.RestoreSamplerState(1, D3DSAMP_BORDERCOLOR);

		STATEMANAGER.RestoreTransform(D3DTS_TEXTURE1);

		if (mc_pEnvironmentData != NULL)
			STATEMANAGER.SetRenderState(D3DRS_FOGCOLOR, mc_pEnvironmentData->FogColor);
	}
#endif

	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, TRUE);

	bool m_isDisableSortRendering = false;

	if (m_isDisableSortRendering)
	{
		for (int i = 0; i < AROUND_AREA_NUM; ++i)
		{
			CArea* pArea;
			if (GetAreaPointer(i, &pArea))
			{
				pArea->Render();

				m_dwRenderedCRCNum += pArea->DEBUG_GetRenderedCRCNum();
				m_dwRenderedGraphicThingInstanceNum += pArea->DEBUG_GetRenderedGrapphicThingInstanceNum();

				CArea::TCRCWithNumberVector& rCRCWithNumberVector = pArea->DEBUG_GetRenderedCRCWithNumVector();

				CArea::TCRCWithNumberVector::iterator aIterator = rCRCWithNumberVector.begin();
				while (aIterator != rCRCWithNumberVector.end())
				{
					DWORD dwCRC = (*aIterator++).dwCRC;

					CArea::TCRCWithNumberVector::iterator aCRCWithNumberVectorIterator =
						std::find_if(m_dwRenderedCRCWithNumberVector.begin(), m_dwRenderedCRCWithNumberVector.end(), CArea::FFindIfCRC(dwCRC));

					if (m_dwRenderedCRCWithNumberVector.end() == aCRCWithNumberVectorIterator)
					{
						CArea::TCRCWithNumber aCRCWithNumber;
						aCRCWithNumber.dwCRC = dwCRC;
						aCRCWithNumber.dwNumber = 1;
						m_dwRenderedCRCWithNumberVector.push_back(aCRCWithNumber);
					}
					else
					{
						CArea::TCRCWithNumber& rCRCWithNumber = *aCRCWithNumberVectorIterator;
						rCRCWithNumber.dwNumber += 1;
					}
				}
#ifdef WORLD_EDITOR
				if (bRenderAmbience)
					pArea->RenderAmbience();
#endif
			}
		}

		std::sort(m_dwRenderedCRCWithNumberVector.begin(), m_dwRenderedCRCWithNumberVector.end(), CArea::CRCNumComp());
	}
	else
	{
		static std::vector<CGraphicThingInstance*> s_kVct_pkOpaqueThingInstSort;
		s_kVct_pkOpaqueThingInstSort.clear();

		for (int i = 0; i < AROUND_AREA_NUM; ++i)
		{
			CArea* pArea;
			if (GetAreaPointer(i, &pArea))
			{
				pArea->CollectRenderingObject(s_kVct_pkOpaqueThingInstSort);
#ifdef WORLD_EDITOR				
				if (bRenderAmbience)
					pArea->RenderAmbience();
#endif
			}

		}

		std::sort(s_kVct_pkOpaqueThingInstSort.begin(), s_kVct_pkOpaqueThingInstSort.end(), CMapOutdoor_LessThingInstancePtrRenderOrder());

		const D3DXCOLOR& kAtmosTint = STATEMANAGER.GetAtmosphereLightTint();
		const bool bTintBuildings = (kAtmosTint.r < 0.99f || kAtmosTint.g < 0.99f || kAtmosTint.b < 0.99f);
		D3DLIGHT9 kSavedLight0 = {};
		if (bTintBuildings)
		{
			STATEMANAGER.SaveRenderState(D3DRS_COLORVERTEX, FALSE);
			STATEMANAGER.SaveRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
			STATEMANAGER.SaveRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
			STATEMANAGER.SaveRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);

			const DWORD dwOldAmb = STATEMANAGER.GetRenderState(D3DRS_AMBIENT);
			D3DXCOLOR kAmbCol(dwOldAmb);
			kAmbCol.r *= kAtmosTint.r;
			kAmbCol.g *= kAtmosTint.g;
			kAmbCol.b *= kAtmosTint.b;
			STATEMANAGER.SaveRenderState(D3DRS_AMBIENT, (DWORD)kAmbCol);

			STATEMANAGER.GetLight(0, &kSavedLight0);
			D3DLIGHT9 kScaledLight = kSavedLight0;
			kScaledLight.Diffuse.r *= kAtmosTint.r;
			kScaledLight.Diffuse.g *= kAtmosTint.g;
			kScaledLight.Diffuse.b *= kAtmosTint.b;
			kScaledLight.Ambient.r *= kAtmosTint.r;
			kScaledLight.Ambient.g *= kAtmosTint.g;
			kScaledLight.Ambient.b *= kAtmosTint.b;
			kScaledLight.Specular.r *= kAtmosTint.r;
			kScaledLight.Specular.g *= kAtmosTint.g;
			kScaledLight.Specular.b *= kAtmosTint.b;
			STATEMANAGER.SetLight(0, &kScaledLight);

			D3DMATERIAL9 kCurMat = {};
			STATEMANAGER.GetMaterial(&kCurMat);
			kCurMat.Emissive.r = 0.0f;
			kCurMat.Emissive.g = 0.0f;
			kCurMat.Emissive.b = 0.0f;
			STATEMANAGER.SaveMaterial(&kCurMat);

			STATEMANAGER.SaveRenderState(D3DRS_TEXTUREFACTOR, (DWORD)kAtmosTint);
			STATEMANAGER.SetTexture(1, NULL);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_TFACTOR);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_MODULATE);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_CURRENT);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		}

		std::for_each(s_kVct_pkOpaqueThingInstSort.begin(), s_kVct_pkOpaqueThingInstSort.end(), CMapOutdoor_FOpaqueThingInstanceRender());

		if (bTintBuildings)
		{
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
			STATEMANAGER.RestoreRenderState(D3DRS_TEXTUREFACTOR);
			STATEMANAGER.RestoreMaterial();
			STATEMANAGER.SetLight(0, &kSavedLight0);
			STATEMANAGER.RestoreRenderState(D3DRS_AMBIENT);
			STATEMANAGER.RestoreRenderState(D3DRS_EMISSIVEMATERIALSOURCE);
			STATEMANAGER.RestoreRenderState(D3DRS_DIFFUSEMATERIALSOURCE);
			STATEMANAGER.RestoreRenderState(D3DRS_AMBIENTMATERIALSOURCE);
			STATEMANAGER.RestoreRenderState(D3DRS_COLORVERTEX);
		}
	}

	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);

#ifndef WORLD_EDITOR
	// Shadow Receiver (disabled on buildings/bridges to prevent self-shadowing darkening)
	if (false && m_bDrawShadow && m_bDrawChrShadow)
	{
		std::for_each(m_ShadowReceiverVector.begin(), m_ShadowReceiverVector.end(), std::mem_fn(&CGraphicObjectInstance::Show));
	}
#endif
}

void CMapOutdoor::RenderBlendArea()
{
	if (!IsVisiblePart(PART_OBJECT))
		return;

	static std::vector<CGraphicThingInstance*> s_kVct_pkBlendThingInstSort;
	s_kVct_pkBlendThingInstSort.clear();

	for (int i = 0; i < AROUND_AREA_NUM; ++i)
	{
		CArea* pArea;
		if (GetAreaPointer(i, &pArea))
		{
			pArea->CollectBlendRenderingObject(s_kVct_pkBlendThingInstSort);
		}
	}

	if (s_kVct_pkBlendThingInstSort.size() != 0)
	{


		//STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		//STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
		//STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		//STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		//STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
		//STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);

		//// Transform
		//STATEMANAGER.SaveTransform(D3DTS_TEXTURE1, &m_matDynamicShadow);
		//STATEMANAGER.SetTexture(1, m_lpCharacterShadowMapTexture);

		//STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		//STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
		//STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP,   D3DTOP_MODULATE);
		//STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP,   D3DTOP_DISABLE);
		//STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_BORDER);
		//STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_BORDER);
		//STATEMANAGER.SaveSamplerState(1, D3DSAMP_BORDERCOLOR, 0xFFFFFFFF);

		////std::for_each(m_ShadowReceiverVector.begin(), m_ShadowReceiverVector.end(), FAreaRenderShadow());

		//STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXCOORDINDEX);
		//STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS);
		//STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSU);
		//STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSV);
		//STATEMANAGER.RestoreSamplerState(1, D3DSAMP_BORDERCOLOR);

		//STATEMANAGER.RestoreTransform(D3DTS_TEXTURE1);


		std::sort(s_kVct_pkBlendThingInstSort.begin(), s_kVct_pkBlendThingInstSort.end(), CMapOutdoor_LessThingInstancePtrRenderOrder());

		STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, TRUE);
		STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
		STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

		std::for_each(s_kVct_pkBlendThingInstSort.begin(), s_kVct_pkBlendThingInstSort.end(), CMapOutdoor_FBlendThingInstanceRender());

		STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
		STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
		STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
		STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	}
}
void CMapOutdoor::RenderDungeon()
{
	for (int i = 0; i < AROUND_AREA_NUM; ++i)
	{
		CArea* pArea;
		if (!GetAreaPointer(i, &pArea))
			continue;
		pArea->RenderDungeon();
	}
}

void CMapOutdoor::RenderPCBlocker()
{
#ifndef WORLD_EDITOR
	// PCBlocker
	if (m_PCBlockerVector.size() != 0)
	{
		STATEMANAGER.SetTexture(0, NULL);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

		STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
		STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
		STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

		STATEMANAGER.SaveTransform(D3DTS_TEXTURE1, &m_matBuildingTransparent);
		STATEMANAGER.SetTexture(1, m_BuildingTransparentImageInstance.GetTexturePointer()->GetD3DTexture());

		std::for_each(m_PCBlockerVector.begin(), m_PCBlockerVector.end(), FRenderPCBlocker());

		STATEMANAGER.SetTexture(1, NULL);
		STATEMANAGER.RestoreTransform(D3DTS_TEXTURE1);

		STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXCOORDINDEX);
		STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSU);
		STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSV);
		STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	}
#endif
}

void CMapOutdoor::SelectIndexBuffer(BYTE byLODLevel, WORD* pwPrimitiveCount, D3DPRIMITIVETYPE* pePrimitiveType)
{
#ifdef WORLD_EDITOR
	* pwPrimitiveCount = m_wNumIndices - 2;
	*pePrimitiveType = D3DPT_TRIANGLESTRIP;
	STATEMANAGER.SetIndices(m_IndexBuffer.GetD3DIndexBuffer(), 0);
#else
	if (0 == byLODLevel)
	{
		*pwPrimitiveCount = m_wNumIndices[byLODLevel] - 2;
		*pePrimitiveType = D3DPT_TRIANGLESTRIP;
	}
	else
	{
		*pwPrimitiveCount = m_wNumIndices[byLODLevel] / 3;
		*pePrimitiveType = D3DPT_TRIANGLELIST;
	}
	STATEMANAGER.SetIndices(m_IndexBuffer[byLODLevel].GetD3DIndexBuffer(), 0);
#endif
}

void CMapOutdoor::SetPatchDrawVector()
{
	assert(NULL != m_pTerrainPatchProxyList && "CMapOutdoor::__SetPatchDrawVector");

	m_PatchDrawStructVector.clear();

	std::vector<std::pair<float, long> >::iterator aDistancePatchVectorIterator;

	TPatchDrawStruct aPatchDrawStruct;

	aDistancePatchVectorIterator = m_PatchVector.begin();
	while (aDistancePatchVectorIterator != m_PatchVector.end())
	{
		std::pair<float, long> adistancePatchPair = *aDistancePatchVectorIterator;

		CTerrainPatchProxy* pTerrainPatchProxy = &m_pTerrainPatchProxyList[adistancePatchPair.second];

		if (!pTerrainPatchProxy->isUsed())
		{
			++aDistancePatchVectorIterator;
			continue;
		}

		long lPatchNum = pTerrainPatchProxy->GetPatchNum();
		if (lPatchNum < 0)
		{
			++aDistancePatchVectorIterator;
			continue;
		}

		BYTE byTerrainNum = pTerrainPatchProxy->GetTerrainNum();
		if (0xFF == byTerrainNum)
		{
			++aDistancePatchVectorIterator;
			continue;
		}

		CTerrain* pTerrain;
		if (!GetTerrainPointer(byTerrainNum, &pTerrain))
		{
			++aDistancePatchVectorIterator;
			continue;
		}

		aPatchDrawStruct.fDistance = adistancePatchPair.first;
		aPatchDrawStruct.byTerrainNum = byTerrainNum;
		aPatchDrawStruct.lPatchNum = lPatchNum;
		aPatchDrawStruct.pTerrainPatchProxy = pTerrainPatchProxy;

		m_PatchDrawStructVector.push_back(aPatchDrawStruct);

		++aDistancePatchVectorIterator;
	}

	std::stable_sort(m_PatchDrawStructVector.begin(), m_PatchDrawStructVector.end(), FSortPatchDrawStructWithTerrainNum());
}

float CMapOutdoor::__GetNoFogDistance()
{
	return (float)(CTerrainImpl::CELLSCALE * m_lViewRadius) * 0.65f;
}

float CMapOutdoor::__GetFogDistance()
{
	return (float)(CTerrainImpl::CELLSCALE * m_lViewRadius) * 0.95f;
}

struct FPatchNumMatch
{
	long m_lPatchNumToCheck;
	FPatchNumMatch(long lPatchNum)
	{
		m_lPatchNumToCheck = lPatchNum;
	}
	bool operator() (std::pair<long, BYTE> aPair)
	{
		return m_lPatchNumToCheck == aPair.first;
	}
};

void CMapOutdoor::NEW_DrawWireFrame(CTerrainPatchProxy* pTerrainPatchProxy, WORD wPrimitiveCount, D3DPRIMITIVETYPE ePrimitiveType)
{
	DWORD dwFillMode = STATEMANAGER.GetRenderState(D3DRS_FILLMODE);
	STATEMANAGER.SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);

	DWORD dwFogEnable = STATEMANAGER.GetRenderState(D3DRS_FOGENABLE);
	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, FALSE);

	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.SetTexture(1, NULL);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_DISABLE);

	STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);

	STATEMANAGER.SetRenderState(D3DRS_FILLMODE, dwFillMode);
	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, dwFogEnable);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
}

void CMapOutdoor::DrawWireFrame(long patchnum, WORD wPrimitiveCount, D3DPRIMITIVETYPE ePrimitiveType)
{
	assert(NULL != m_pTerrainPatchProxyList && "CMapOutdoor::DrawWireFrame");

	CTerrainPatchProxy* pTerrainPatchProxy = &m_pTerrainPatchProxyList[patchnum];

	if (!pTerrainPatchProxy->isUsed())
		return;

	long sPatchNum = pTerrainPatchProxy->GetPatchNum();
	if (sPatchNum < 0)
		return;
	BYTE ucTerrainNum = pTerrainPatchProxy->GetTerrainNum();
	if (0xFF == ucTerrainNum)
		return;

	DWORD dwFillMode = STATEMANAGER.GetRenderState(D3DRS_FILLMODE);
	STATEMANAGER.SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);

	DWORD dwFogEnable = STATEMANAGER.GetRenderState(D3DRS_FOGENABLE);
	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, FALSE);

	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.SetTexture(1, NULL);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_DISABLE);

	STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);

	STATEMANAGER.SetRenderState(D3DRS_FILLMODE, dwFillMode);
	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, dwFogEnable);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
}

// Attr
void CMapOutdoor::RenderMarkedArea()
{
	if (!m_pTerrainPatchProxyList)
		return;

	m_matWorldForCommonUse._41 = 0.0f;
	m_matWorldForCommonUse._42 = 0.0f;
	STATEMANAGER.SetTransform(D3DTS_WORLD, &m_matWorldForCommonUse);

	WORD wPrimitiveCount;
	D3DPRIMITIVETYPE eType;
	SelectIndexBuffer(0, &wPrimitiveCount, &eType);

	D3DXMATRIX matTexTransform, matTexTransformTemp;

	D3DXMatrixScaling(&matTexTransform, m_fTerrainTexCoordBase * 32.0f, -m_fTerrainTexCoordBase * 32.0f, 0.0f);
	D3DXMatrixMultiply(&matTexTransform, &m_matViewInverse, &matTexTransform);
	STATEMANAGER.SaveTransform(D3DTS_TEXTURE0, &matTexTransform);
	STATEMANAGER.SaveTransform(D3DTS_TEXTURE1, &matTexTransform);

	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	static long lStartTime = timeGetTime();
	float fTime = float((timeGetTime() - lStartTime) % 3000) / 3000.0f;
	float fAlpha = fabs(fTime - 0.5f) / 2.0f + 0.1f;
	STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, D3DXCOLOR(1.0f, 1.0f, 1.0f, fAlpha));
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
	STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_POINT);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

	STATEMANAGER.SetTexture(0, m_attrImageInstance.GetTexturePointer()->GetD3DTexture());

	RecurseRenderAttr(m_pRootNode);

	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_TEXCOORDINDEX);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS);
	STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXCOORDINDEX);
	STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_MINFILTER);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_MAGFILTER);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_MIPFILTER);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSU);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSV);

	STATEMANAGER.RestoreTransform(D3DTS_TEXTURE0);
	STATEMANAGER.RestoreTransform(D3DTS_TEXTURE1);

	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
}

void CMapOutdoor::RecurseRenderAttr(CTerrainQuadtreeNode* Node, bool bCullEnable)
{
	if (bCullEnable)
	{
		if (__RenderTerrain_RecurseRenderQuadTree_CheckBoundingCircle(Node->center, Node->radius) == VIEW_NONE)
			return;
	}

	{
		if (Node->Size == 1)
		{
			DrawPatchAttr(Node->PatchNum);
		}
		else
		{
			if (Node->NW_Node != NULL)
				RecurseRenderAttr(Node->NW_Node, bCullEnable);
			if (Node->NE_Node != NULL)
				RecurseRenderAttr(Node->NE_Node, bCullEnable);
			if (Node->SW_Node != NULL)
				RecurseRenderAttr(Node->SW_Node, bCullEnable);
			if (Node->SE_Node != NULL)
				RecurseRenderAttr(Node->SE_Node, bCullEnable);
		}
	}
}

void CMapOutdoor::DrawPatchAttr(long patchnum)
{
	CTerrainPatchProxy* pTerrainPatchProxy = &m_pTerrainPatchProxyList[patchnum];
	if (!pTerrainPatchProxy->isUsed())
		return;

	long sPatchNum = pTerrainPatchProxy->GetPatchNum();
	if (sPatchNum < 0)
		return;

	BYTE ucTerrainNum = pTerrainPatchProxy->GetTerrainNum();
	if (0xFF == ucTerrainNum)
		return;

	// Deal with this material buffer
	CTerrain* pTerrain;
	if (!GetTerrainPointer(ucTerrainNum, &pTerrain))
		return;

	if (!pTerrain->IsMarked())
		return;

	WORD wCoordX, wCoordY;
	pTerrain->GetCoordinate(&wCoordX, &wCoordY);

	m_matWorldForCommonUse._41 = -(float)(wCoordX * CTerrainImpl::XSIZE * CTerrainImpl::CELLSCALE);
	m_matWorldForCommonUse._42 = (float)(wCoordY * CTerrainImpl::YSIZE * CTerrainImpl::CELLSCALE);

	D3DXMATRIX matTexTransform, matTexTransformTemp;
	D3DXMatrixMultiply(&matTexTransform, &m_matViewInverse, &m_matWorldForCommonUse);
	D3DXMatrixMultiply(&matTexTransform, &matTexTransform, &m_matStaticShadow);
	STATEMANAGER.SetTransform(D3DTS_TEXTURE1, &matTexTransform);

	TTerrainSplatPatch& rAttrSplatPatch = pTerrain->GetMarkedSplatPatch();
	STATEMANAGER.SetTexture(1, rAttrSplatPatch.Splats[0].pd3dTexture);

	STATEMANAGER.SetFVF(D3DFVF_XYZ | D3DFVF_NORMAL);
	STATEMANAGER.SetStreamSource(0, pTerrainPatchProxy->HardwareTransformPatch_GetVertexBufferPtr()->GetD3DVertexBuffer(), m_iPatchTerrainVertexSize);

#ifdef WORLD_EDITOR
	STATEMANAGER.DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, 0, m_iPatchTerrainVertexCount, 0, m_wNumIndices - 2);
#else
	STATEMANAGER.DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, 0, m_iPatchTerrainVertexCount, 0, m_wNumIndices[0] - 2);
#endif
}

static bool CompileGodRaysShaderFromFile(LPDIRECT3DDEVICE9EX lpDevice, const char* c_szFile, const char* c_szEntry, const char* c_szProfile, LPDIRECT3DVERTEXSHADER9* ppVS, LPDIRECT3DPIXELSHADER9* ppPS)
{
	LPD3DXBUFFER lpShaderCode = NULL;
	LPD3DXBUFFER lpErrorMsg = NULL;

	HRESULT hr = D3DXCompileShaderFromFileA(
		c_szFile,
		NULL,
		NULL,
		c_szEntry,
		c_szProfile,
		0,
		&lpShaderCode,
		&lpErrorMsg,
		NULL);

	if (FAILED(hr))
	{
		if (lpErrorMsg)
		{
			TraceError("GodRays HLSL compile error (%s:%s): %s", c_szFile, c_szEntry, (const char*)lpErrorMsg->GetBufferPointer());
			lpErrorMsg->Release();
		}
		else
		{
			TraceError("GodRays HLSL compile failed (%s:%s) hr=0x%08X", c_szFile, c_szEntry, hr);
		}
		SAFE_RELEASE(lpShaderCode);
		return false;
	}

	SAFE_RELEASE(lpErrorMsg);

	if (ppVS)
		hr = lpDevice->CreateVertexShader((const DWORD*)lpShaderCode->GetBufferPointer(), ppVS);
	else if (ppPS)
		hr = lpDevice->CreatePixelShader((const DWORD*)lpShaderCode->GetBufferPointer(), ppPS);

	SAFE_RELEASE(lpShaderCode);
	return SUCCEEDED(hr);
}

void CMapOutdoor::ReleaseGodRaysResources()
{
	SAFE_RELEASE(m_lpGodRaysSceneSurf);
	SAFE_RELEASE(m_lpGodRaysSceneTex);
	SAFE_RELEASE(m_lpGodRaysHalfSurf);
	SAFE_RELEASE(m_lpGodRaysHalfTex);
	SAFE_RELEASE(m_lpGodRaysVS);
	SAFE_RELEASE(m_lpGodRaysExtractPS);
	SAFE_RELEASE(m_lpGodRaysBlurPS);
	m_uGodRaysWidth = 0;
	m_uGodRaysHeight = 0;
	m_bGodRaysShaderTried = false;
}

void CMapOutdoor::SetRainMode(bool bEnable)
{
	m_bRainMode = bEnable;
}

void CMapOutdoor::RenderRain()
{
	static DWORD s_dwLastRainTick = ELTimer_GetMSec();
	const DWORD dwNow = ELTimer_GetMSec();
	float fDt = (float)(dwNow - s_dwLastRainTick) * 0.001f;
	s_dwLastRainTick = dwNow;
	if (fDt < 0.0f) fDt = 0.0f;
	if (fDt > 0.2f) fDt = 0.2f;

	if (m_bRainMode)
	{
		m_fWetness += fDt * 0.15f;
		if (m_fWetness > 1.0f)
			m_fWetness = 1.0f;
	}
	else
	{
		m_fWetness -= fDt / 30.0f;
		if (m_fWetness < 0.0f)
			m_fWetness = 0.0f;
	}

	if (!m_bRainMode || !ms_lpd3dDevice)
		return;

	CCamera* pCam = CCameraManager::Instance().GetCurrentCamera();
	if (!pCam)
		return;

	D3DXVECTOR3 vCamDir = pCam->GetTarget() - pCam->GetEye();
	vCamDir.z = 0.0f;
	const float fDirLen = sqrtf(vCamDir.x * vCamDir.x + vCamDir.y * vCamDir.y);
	if (fDirLen > 0.001f)
	{
		vCamDir.x /= fDirLen;
		vCamDir.y /= fDirLen;
	}
	else
	{
		vCamDir = D3DXVECTOR3(0.0f, 1.0f, 0.0f);
	}

	const D3DXVECTOR3 vEye = pCam->GetEye();
	const D3DXVECTOR3 vCenter(vEye.x + vCamDir.x * 800.0f, vEye.y + vCamDir.y * 800.0f, (vEye.z + pCam->GetTarget().z) * 0.5f);
	const float fTime = (float)dwNow * 0.001f;
	const D3DXCOLOR& kAtmosTint = STATEMANAGER.GetAtmosphereLightTint();
	const BYTE rCol = (BYTE)min(255, max(20, (int)(220.0f * kAtmosTint.r)));
	const BYTE gCol = (BYTE)min(255, max(24, (int)(235.0f * kAtmosTint.g)));
	const BYTE bCol = (BYTE)min(255, max(35, (int)(255.0f * kAtmosTint.b)));

	static const int c_iGridRes = 64;
	static const float c_fRadius = 4500.0f;
	static const float c_fBoxSize = c_fRadius * 2.0f;
	static float s_afGridH[c_iGridRes * c_iGridRes];
	static float s_fGridOriginX = 0.0f;
	static float s_fGridOriginY = 0.0f;
	static bool s_bGridInit = false;

	const float fCurOriginX = vCenter.x - c_fRadius;
	const float fCurOriginY = vCenter.y - c_fRadius;
	if (!s_bGridInit || fabsf(fCurOriginX - s_fGridOriginX) > 256.0f || fabsf(fCurOriginY - s_fGridOriginY) > 256.0f)
	{
		s_fGridOriginX = fCurOriginX;
		s_fGridOriginY = fCurOriginY;
		s_bGridInit = true;
		const float fStep = c_fBoxSize / (float)(c_iGridRes - 1);
		for (int gy = 0; gy < c_iGridRes; ++gy)
		{
			const float wy = s_fGridOriginY + (float)gy * fStep;
			for (int gx = 0; gx < c_iGridRes; ++gx)
				s_afGridH[gy * c_iGridRes + gx] = GetHeight(s_fGridOriginX + (float)gx * fStep, wy);
		}
	}

	auto sampleCachedHeight = [&](float wx, float wy) -> float
	{
		const float fx = (wx - s_fGridOriginX) / c_fBoxSize * (float)(c_iGridRes - 1);
		const float fy = (wy - s_fGridOriginY) / c_fBoxSize * (float)(c_iGridRes - 1);
		const int ix = max(0, min(c_iGridRes - 2, (int)fx));
		const int iy = max(0, min(c_iGridRes - 2, (int)fy));
		const float tx = min(1.0f, max(0.0f, fx - (float)ix));
		const float ty = min(1.0f, max(0.0f, fy - (float)iy));
		const float h00 = s_afGridH[iy * c_iGridRes + ix];
		const float h10 = s_afGridH[iy * c_iGridRes + ix + 1];
		const float h01 = s_afGridH[(iy + 1) * c_iGridRes + ix];
		const float h11 = s_afGridH[(iy + 1) * c_iGridRes + ix + 1];
		return (h00 * (1.0f - tx) + h10 * tx) * (1.0f - ty) + (h01 * (1.0f - tx) + h11 * tx) * ty;
	};

	struct SRainVertex
	{
		float x, y, z;
		DWORD color;
	};

	static const int c_iRainDrops = 2400;
	static const int c_iSplashes = 160;
	static SRainVertex s_aRainVerts[c_iRainDrops * 2 + c_iSplashes * 4];

	for (int i = 0; i < c_iRainDrops; ++i)
	{
		const float rx = (float)(((i * 73856093) ^ 19349663) & 0xFFFF) / 65535.0f;
		const float ry = (float)(((i * 83492791) ^ 29712150) & 0xFFFF) / 65535.0f;
		const float rz = (float)(((i * 49979687) ^ 15485863) & 0xFFFF) / 65535.0f;

		const int layer = i % 3;
		const float speed   = (layer == 0) ? 2100.0f : (layer == 1 ? 1600.0f : 1150.0f);
		const float length  = (layer == 0) ? 72.0f   : (layer == 1 ? 52.0f   : 36.0f);
		const float angleVar = (rz - 0.5f) * 16.0f;
		const float gust = sinf(fTime * 1.4f + rx * 6.2831f) * 8.0f;
		const float windX   = ((layer == 0) ? 14.0f : (layer == 1 ? 9.0f : 5.0f)) + angleVar + gust;
		const float windY   = ((layer == 0) ? 8.0f  : (layer == 1 ? 5.0f : 3.0f)) - angleVar * 0.5f;

		const float x = vCenter.x + (rx - 0.5f) * c_fBoxSize;
		const float y = vCenter.y + (ry - 0.5f) * c_fBoxSize;
		const float dx = x - vEye.x;
		const float dy = y - vEye.y;
		const float fDist = sqrtf(dx * dx + dy * dy);
		const float fDistFade = min(1.0f, max(0.0f, 1.0f - max(0.0f, fDist - 1800.0f) / 2700.0f));

		const float fDropGroundZ = sampleCachedHeight(x, y);
		const float fFall = fmodf(rz * 1800.0f + fTime * speed, 1800.0f);
		const float zTop = max(vCenter.z, fDropGroundZ) + 1150.0f - fFall;
		float zBot = zTop - length;

		if (fDistFade <= 0.02f || zTop <= fDropGroundZ + 2.0f)
		{
			s_aRainVerts[i * 2 + 0] = { x, y, fDropGroundZ, 0 };
			s_aRainVerts[i * 2 + 1] = { x, y, fDropGroundZ, 0 };
			continue;
		}
		if (zBot < fDropGroundZ + 2.0f)
			zBot = fDropGroundZ + 2.0f;

		const DWORD alphaTop = (DWORD)(((layer == 0) ? 0x48 : (layer == 1 ? 0x34 : 0x22)) * fDistFade);
		const DWORD alphaBot = (DWORD)(((layer == 0) ? 0xB0 : (layer == 1 ? 0x80 : 0x55)) * fDistFade);
		const DWORD cTop = (alphaTop << 24) | (rCol << 16) | (gCol << 8) | bCol;
		const DWORD cBot = (alphaBot << 24) | (rCol << 16) | (gCol << 8) | bCol;

		s_aRainVerts[i * 2 + 0] = { x, y, zTop, cTop };
		s_aRainVerts[i * 2 + 1] = { x - windX, y - windY, zBot, cBot };
	}

	for (int s = 0; s < c_iSplashes; ++s)
	{
		const float phase = fmodf(fTime * 4.5f + (float)s * 0.137f, 1.0f);
		const int seed = s + (int)(fTime * 4.5f + (float)s * 0.137f) * 197;
		const float sx = (float)(((seed * 73856093) ^ 19349663) & 0xFFFF) / 65535.0f;
		const float sy = (float)(((seed * 83492791) ^ 29712150) & 0xFFFF) / 65535.0f;
		const float x = m_v3Player.x + (sx - 0.5f) * 2600.0f;
		const float y = m_v3Player.y + (sy - 0.5f) * 2600.0f;
		const float fSplashZ = GetHeight(x, y) + 2.0f;
		const float dHx = (GetHeight(x + 40.0f, y) - GetHeight(x - 40.0f, y)) / 80.0f;
		const float dHy = (GetHeight(x, y + 40.0f) - GetHeight(x, y - 40.0f)) / 80.0f;
		const float fNormalZ = 1.0f / sqrtf(1.0f + dHx * dHx + dHy * dHy);
		const float rad = (fNormalZ > 0.80f) ? (4.0f + phase * 12.0f) : 0.0f;
		const DWORD a = (fNormalZ > 0.80f) ? (DWORD)((1.0f - phase) * 125.0f) : 0;
		const DWORD sc = (a << 24) | (rCol << 16) | (gCol << 8) | bCol;
		const int base = c_iRainDrops * 2 + s * 4;
		s_aRainVerts[base + 0] = { x - rad, y, fSplashZ, sc };
		s_aRainVerts[base + 1] = { x + rad, y, fSplashZ, sc };
		s_aRainVerts[base + 2] = { x, y - rad, fSplashZ, sc };
		s_aRainVerts[base + 3] = { x, y + rad, fSplashZ, sc };
	}

	D3DXMATRIX matIdentity;
	D3DXMatrixIdentity(&matIdentity);
	STATEMANAGER.SaveTransform(D3DTS_WORLD, &matIdentity);
	STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);
	STATEMANAGER.SaveFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);
	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.SetTexture(1, NULL);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

	STATEMANAGER.DrawPrimitiveUP(D3DPT_LINELIST, c_iRainDrops + c_iSplashes * 2, s_aRainVerts, sizeof(SRainVertex));

	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.RestoreFVF();
	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_LIGHTING);
	STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);
	STATEMANAGER.RestoreTransform(D3DTS_WORLD);
}

static LPDIRECT3DVERTEXSHADER9 s_lpPostVS = NULL;
static LPDIRECT3DPIXELSHADER9  s_lpBrightPassPS = NULL;
static LPDIRECT3DPIXELSHADER9  s_lpGaussianBlurPS = NULL;
static LPDIRECT3DPIXELSHADER9  s_lpPostCombinePS = NULL;
static LPDIRECT3DTEXTURE9      s_lpBloomTempTex = NULL;
static LPDIRECT3DSURFACE9      s_lpBloomTempSurf = NULL;
static UINT                    s_uBloomTempW = 0;
static UINT                    s_uBloomTempH = 0;
static bool                    s_bPostShadersTried = false;

static const char* s_szPostVS = R"(
struct VS_INPUT { float3 Pos : POSITION0; float2 UV : TEXCOORD0; };
struct VS_OUTPUT { float4 Pos : POSITION0; float2 UV : TEXCOORD0; };
VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT o;
    o.Pos = float4(input.Pos, 1.0f);
    o.UV = input.UV;
    return o;
}
)";

static const char* s_szBrightPassPS = R"(
sampler2D g_SceneSampler : register(s0);
float4 ps_main(float2 uv : TEXCOORD0) : COLOR0
{
    float3 c = tex2D(g_SceneSampler, uv).rgb;
    float luma = dot(c, float3(0.299f, 0.587f, 0.114f));
    float mask = smoothstep(0.82f, 1.08f, luma);
    return float4(c * mask, 1.0f);
}
)";

static const char* s_szGaussianBlurPS = R"(
sampler2D g_TexSampler : register(s0);
float4 g_vTexelDir : register(c0);
float4 ps_main(float2 uv : TEXCOORD0) : COLOR0
{
    float2 step = g_vTexelDir.xy;
    float3 sum = tex2D(g_TexSampler, uv).rgb * 0.227027f;
    sum += tex2D(g_TexSampler, uv + step * 1.384615f).rgb * 0.316216f;
    sum += tex2D(g_TexSampler, uv - step * 1.384615f).rgb * 0.316216f;
    sum += tex2D(g_TexSampler, uv + step * 3.230769f).rgb * 0.070270f;
    sum += tex2D(g_TexSampler, uv - step * 3.230769f).rgb * 0.070270f;
    return float4(sum, 1.0f);
}
)";

static const char* s_szPostCombinePS = R"(
sampler2D g_SceneSampler : register(s0);
sampler2D g_BloomSampler : register(s1);
float4 g_vPostParams : register(c0); // x = invW, y = invH, z = bloomIntensity, w = saturation

float4 ps_main(float2 uv : TEXCOORD0) : COLOR0
{
    float3 scene = tex2D(g_SceneSampler, uv).rgb;
    float3 bloom = tex2D(g_BloomSampler, uv).rgb;

    float2 centerDist = uv - float2(0.5f, 0.54f);
    float centerProtect = smoothstep(0.18f, 0.34f, length(centerDist));
    float horizonBand = smoothstep(0.46f, 0.28f, uv.y) * smoothstep(0.12f, 0.26f, uv.y);
    float dofMask = centerProtect * horizonBand * 0.20f;
    if (dofMask > 0.005f)
    {
        float2 t = g_vPostParams.xy * 1.30f;
        float3 blur4 = (
            tex2D(g_SceneSampler, uv + float2( t.x,  t.y)).rgb +
            tex2D(g_SceneSampler, uv + float2(-t.x,  t.y)).rgb +
            tex2D(g_SceneSampler, uv + float2( t.x, -t.y)).rgb +
            tex2D(g_SceneSampler, uv + float2(-t.x, -t.y)).rgb
        ) * 0.25f;
        scene = lerp(scene, blur4, dofMask);
    }

    float3 hdr = scene + bloom * g_vPostParams.z;
    float3 aces = saturate((hdr * (2.51f * hdr + 0.03f)) / (hdr * (2.43f * hdr + 0.59f) + 0.14f));
    float luma = dot(aces, float3(0.299f, 0.587f, 0.114f));
    float3 finalCol = saturate(lerp(float3(luma, luma, luma), aces, g_vPostParams.w));
    return float4(finalCol, 1.0f);
}
)";

static void EnsurePostProcessShaders(LPDIRECT3DDEVICE9EX lpDevice)
{
    if (s_bPostShadersTried || !lpDevice)
        return;
    s_bPostShadersTried = true;

    auto compile = [&](const char* src, const char* entry, const char* prof, LPDIRECT3DVERTEXSHADER9* pVS, LPDIRECT3DPIXELSHADER9* pPS)
    {
        LPD3DXBUFFER code = NULL, err = NULL;
        if (SUCCEEDED(D3DXCompileShader(src, (UINT)strlen(src), NULL, NULL, entry, prof, 0, &code, &err, NULL)) && code != NULL)
        {
            if (pVS) lpDevice->CreateVertexShader((const DWORD*)code->GetBufferPointer(), pVS);
            if (pPS) lpDevice->CreatePixelShader((const DWORD*)code->GetBufferPointer(), pPS);
            code->Release();
        }
        else if (err)
        {
            TraceError("PostProcess HLSL error (%s): %s", entry, (const char*)err->GetBufferPointer());
            err->Release();
        }
    };

    compile(s_szPostVS, "vs_main", "vs_3_0", &s_lpPostVS, NULL);
    compile(s_szBrightPassPS, "ps_main", "ps_3_0", NULL, &s_lpBrightPassPS);
    compile(s_szGaussianBlurPS, "ps_main", "ps_3_0", NULL, &s_lpGaussianBlurPS);
    compile(s_szPostCombinePS, "ps_main", "ps_3_0", NULL, &s_lpPostCombinePS);
}

void CMapOutdoor::RenderGodRays()
{
	if (!ms_lpd3dDevice)
		return;

	D3DXVECTOR3 v3SunDir;
	D3DXCOLOR kSunCol, kZenithCol, kHorizonCol, kFogCol;
	float fStars = 0.0f;
	GetActiveAtmosphere(v3SunDir, kSunCol, kZenithCol, kHorizonCol, kFogCol, fStars);

	const float fSunLuma = kSunCol.r * 0.299f + kSunCol.g * 0.587f + kSunCol.b * 0.114f;
	bool bDoGodRays = (fSunLuma >= 0.02f);
	float fSunU = 0.5f, fSunV = 0.5f, fIntensity = 0.0f;

	if (bDoGodRays)
	{
		CCamera* pCam = CCameraManager::Instance().GetCurrentCamera();
		if (!pCam)
		{
			bDoGodRays = false;
		}
		else
		{
			D3DXVECTOR3 v3SunWorld = pCam->GetEye() - v3SunDir * 10000.0f;
			D3DXMATRIX matVP;
			D3DXMatrixMultiply(&matVP, &ms_matView, &ms_matProj);
			D3DXVECTOR4 v4Clip;
			D3DXVec3Transform(&v4Clip, &v3SunWorld, &matVP);
			if (v4Clip.w <= 0.001f)
			{
				bDoGodRays = false;
			}
			else
			{
				const float fNdcX = v4Clip.x / v4Clip.w;
				const float fNdcY = v4Clip.y / v4Clip.w;
				const float fMaxNdc = max(fabsf(fNdcX), fabsf(fNdcY));
				if (fMaxNdc > 1.6f)
				{
					bDoGodRays = false;
				}
				else
				{
					fSunU = fNdcX * 0.5f + 0.5f;
					fSunV = -fNdcY * 0.5f + 0.5f;
					const float fEdgeFade = (fMaxNdc > 1.0f) ? max(0.0f, 1.0f - (fMaxNdc - 1.0f) / 0.6f) : 1.0f;
					const float fDayFade = min(1.0f, (fSunLuma - 0.02f) / 0.20f);
					fIntensity = fEdgeFade * fDayFade;
					if (fIntensity <= 0.01f)
						bDoGodRays = false;
				}
			}
		}
	}

	if (!m_bGodRaysShaderTried)
	{
		m_bGodRaysShaderTried = true;
		CompileGodRaysShaderFromFile(ms_lpd3dDevice, "shader/godrays.hlsl", "vs_main", "vs_3_0", &m_lpGodRaysVS, NULL);
		CompileGodRaysShaderFromFile(ms_lpd3dDevice, "shader/godrays.hlsl", "ps_extract_sun", "ps_3_0", NULL, &m_lpGodRaysExtractPS);
		CompileGodRaysShaderFromFile(ms_lpd3dDevice, "shader/godrays.hlsl", "ps_radial_blur", "ps_3_0", NULL, &m_lpGodRaysBlurPS);
		if (!m_lpGodRaysVS || !m_lpGodRaysExtractPS || !m_lpGodRaysBlurPS)
		{
			SAFE_RELEASE(m_lpGodRaysVS);
			SAFE_RELEASE(m_lpGodRaysExtractPS);
			SAFE_RELEASE(m_lpGodRaysBlurPS);
		}
	}

	EnsurePostProcessShaders(ms_lpd3dDevice);

	LPDIRECT3DSURFACE9 lpBackBuffer = NULL;
	if (FAILED(ms_lpd3dDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &lpBackBuffer)) || !lpBackBuffer)
		return;

	D3DSURFACE_DESC bbDesc;
	lpBackBuffer->GetDesc(&bbDesc);

	const UINT uHalfW = max(1u, bbDesc.Width / 2);
	const UINT uHalfH = max(1u, bbDesc.Height / 2);

	if (!m_lpGodRaysSceneTex || !m_lpGodRaysHalfTex || m_uGodRaysWidth != bbDesc.Width || m_uGodRaysHeight != bbDesc.Height)
	{
		SAFE_RELEASE(m_lpGodRaysSceneSurf);
		SAFE_RELEASE(m_lpGodRaysSceneTex);
		SAFE_RELEASE(m_lpGodRaysHalfSurf);
		SAFE_RELEASE(m_lpGodRaysHalfTex);

		m_uGodRaysWidth = bbDesc.Width;
		m_uGodRaysHeight = bbDesc.Height;

		if (FAILED(ms_lpd3dDevice->CreateTexture(m_uGodRaysWidth, m_uGodRaysHeight, 1, D3DUSAGE_RENDERTARGET, bbDesc.Format, D3DPOOL_DEFAULT, &m_lpGodRaysSceneTex, NULL)) ||
			FAILED(m_lpGodRaysSceneTex->GetSurfaceLevel(0, &m_lpGodRaysSceneSurf)) ||
			FAILED(ms_lpd3dDevice->CreateTexture(uHalfW, uHalfH, 1, D3DUSAGE_RENDERTARGET, bbDesc.Format, D3DPOOL_DEFAULT, &m_lpGodRaysHalfTex, NULL)) ||
			FAILED(m_lpGodRaysHalfTex->GetSurfaceLevel(0, &m_lpGodRaysHalfSurf)))
		{
			SAFE_RELEASE(lpBackBuffer);
			SAFE_RELEASE(m_lpGodRaysSceneSurf);
			SAFE_RELEASE(m_lpGodRaysSceneTex);
			SAFE_RELEASE(m_lpGodRaysHalfSurf);
			SAFE_RELEASE(m_lpGodRaysHalfTex);
			return;
		}
	}

	if (!s_lpBloomTempTex || s_uBloomTempW != uHalfW || s_uBloomTempH != uHalfH)
	{
		SAFE_RELEASE(s_lpBloomTempSurf);
		SAFE_RELEASE(s_lpBloomTempTex);
		s_uBloomTempW = uHalfW;
		s_uBloomTempH = uHalfH;
		if (SUCCEEDED(ms_lpd3dDevice->CreateTexture(uHalfW, uHalfH, 1, D3DUSAGE_RENDERTARGET, bbDesc.Format, D3DPOOL_DEFAULT, &s_lpBloomTempTex, NULL)) && s_lpBloomTempTex != NULL)
			s_lpBloomTempTex->GetSurfaceLevel(0, &s_lpBloomTempSurf);
	}

	if (!m_lpGodRaysSceneSurf || FAILED(ms_lpd3dDevice->StretchRect(lpBackBuffer, NULL, m_lpGodRaysSceneSurf, NULL, D3DTEXF_NONE)))
	{
		SAFE_RELEASE(lpBackBuffer);
		return;
	}

	LPDIRECT3DSURFACE9 lpOldRT = NULL;
	LPDIRECT3DSURFACE9 lpOldDS = NULL;
	D3DVIEWPORT9 oldViewport;
	ms_lpd3dDevice->GetRenderTarget(0, &lpOldRT);
	ms_lpd3dDevice->GetDepthStencilSurface(&lpOldDS);
	ms_lpd3dDevice->GetViewport(&oldViewport);

	struct SGodRaysQuadVertex
	{
		float x, y, z;
		float u, v;
	};
	const float fHalfOffX = 1.0f / (float)m_uGodRaysWidth;
	const float fHalfOffY = 1.0f / (float)m_uGodRaysHeight;
	const SGodRaysQuadVertex aQuad[4] = {
		{ -1.0f - fHalfOffX,  1.0f + fHalfOffY, 0.0f, 0.0f, 0.0f },
		{  1.0f - fHalfOffX,  1.0f + fHalfOffY, 0.0f, 1.0f, 0.0f },
		{ -1.0f - fHalfOffX, -1.0f + fHalfOffY, 0.0f, 0.0f, 1.0f },
		{  1.0f - fHalfOffX, -1.0f + fHalfOffY, 0.0f, 1.0f, 1.0f }
	};

	STATEMANAGER.SaveRenderState(D3DRS_ZENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_FOGENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
	STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
	STATEMANAGER.SaveFVF(D3DFVF_XYZ | D3DFVF_TEX1);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	STATEMANAGER.SaveSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

	D3DVIEWPORT9 halfVP = { 0, 0, uHalfW, uHalfH, 0.0f, 1.0f };

	if (bDoGodRays && m_lpGodRaysVS && m_lpGodRaysExtractPS && m_lpGodRaysBlurPS && m_lpGodRaysHalfSurf && lpOldRT)
	{
		ms_lpd3dDevice->SetRenderTarget(0, m_lpGodRaysHalfSurf);
		ms_lpd3dDevice->SetDepthStencilSurface(NULL);
		ms_lpd3dDevice->SetViewport(&halfVP);

		const float fAspect = (float)m_uGodRaysWidth / (float)max(1u, m_uGodRaysHeight);
		const float vfExtract0[4] = { fSunU, fSunV, fAspect, fIntensity };
		const float vfExtract1[4] = { kSunCol.r, kSunCol.g, kSunCol.b, 1.0f };

		STATEMANAGER.SetVertexShader(m_lpGodRaysVS);
		STATEMANAGER.SetPixelShader(m_lpGodRaysExtractPS);
		STATEMANAGER.SetPixelShaderConstant(0, vfExtract0, 1);
		STATEMANAGER.SetPixelShaderConstant(1, vfExtract1, 1);
		STATEMANAGER.SetTexture(0, m_lpGodRaysSceneTex);
		STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, aQuad, sizeof(SGodRaysQuadVertex));

		ms_lpd3dDevice->SetRenderTarget(0, lpOldRT);
		ms_lpd3dDevice->SetDepthStencilSurface(lpOldDS);
		ms_lpd3dDevice->SetViewport(&oldViewport);

		const float fExposure = (m_iAtmospherePreset == 0 || m_iAtmospherePreset == 4) ? 0.22f : 0.48f;
		const float vfBlur0[4] = { fSunU, fSunV, 0.95f, 0.085f };
		const float vfBlur1[4] = { 0.975f, fExposure, fIntensity, 0.0f };

		STATEMANAGER.SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
		STATEMANAGER.SetPixelShader(m_lpGodRaysBlurPS);
		STATEMANAGER.SetPixelShaderConstant(0, vfBlur0, 1);
		STATEMANAGER.SetPixelShaderConstant(1, vfBlur1, 1);
		STATEMANAGER.SetTexture(0, m_lpGodRaysHalfTex);
		STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, aQuad, sizeof(SGodRaysQuadVertex));

		ms_lpd3dDevice->StretchRect(lpBackBuffer, NULL, m_lpGodRaysSceneSurf, NULL, D3DTEXF_NONE);
	}

	if (s_lpPostVS && s_lpBrightPassPS && s_lpGaussianBlurPS && s_lpPostCombinePS &&
		s_lpBloomTempSurf && s_lpBloomTempTex && m_lpGodRaysHalfSurf && m_lpGodRaysHalfTex && m_lpGodRaysSceneTex && lpOldRT)
	{
		STATEMANAGER.SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
		STATEMANAGER.SetVertexShader(s_lpPostVS);

		ms_lpd3dDevice->SetRenderTarget(0, m_lpGodRaysHalfSurf);
		ms_lpd3dDevice->SetDepthStencilSurface(NULL);
		ms_lpd3dDevice->SetViewport(&halfVP);
		STATEMANAGER.SetPixelShader(s_lpBrightPassPS);
		STATEMANAGER.SetTexture(0, m_lpGodRaysSceneTex);
		STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, aQuad, sizeof(SGodRaysQuadVertex));

		ms_lpd3dDevice->SetRenderTarget(0, s_lpBloomTempSurf);
		STATEMANAGER.SetPixelShader(s_lpGaussianBlurPS);
		const float vfBlurH[4] = { 1.0f / (float)uHalfW, 0.0f, 0.0f, 0.0f };
		STATEMANAGER.SetPixelShaderConstant(0, vfBlurH, 1);
		STATEMANAGER.SetTexture(0, m_lpGodRaysHalfTex);
		STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, aQuad, sizeof(SGodRaysQuadVertex));

		ms_lpd3dDevice->SetRenderTarget(0, m_lpGodRaysHalfSurf);
		const float vfBlurV[4] = { 0.0f, 1.0f / (float)uHalfH, 0.0f, 0.0f };
		STATEMANAGER.SetPixelShaderConstant(0, vfBlurV, 1);
		STATEMANAGER.SetTexture(0, s_lpBloomTempTex);
		STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, aQuad, sizeof(SGodRaysQuadVertex));

		ms_lpd3dDevice->SetRenderTarget(0, lpOldRT);
		ms_lpd3dDevice->SetDepthStencilSurface(lpOldDS);
		ms_lpd3dDevice->SetViewport(&oldViewport);
		STATEMANAGER.SetPixelShader(s_lpPostCombinePS);
		const float vfPostParams[4] = { fHalfOffX, fHalfOffY, 0.34f, 1.08f };
		STATEMANAGER.SetPixelShaderConstant(0, vfPostParams, 1);
		STATEMANAGER.SetTexture(0, m_lpGodRaysSceneTex);
		STATEMANAGER.SetTexture(1, m_lpGodRaysHalfTex);
		STATEMANAGER.DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, aQuad, sizeof(SGodRaysQuadVertex));
	}

	STATEMANAGER.SetVertexShader(NULL);
	STATEMANAGER.SetPixelShader(NULL);
	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.SetTexture(1, NULL);

	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_MINFILTER);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_MAGFILTER);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSU);
	STATEMANAGER.RestoreSamplerState(1, D3DSAMP_ADDRESSV);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_MINFILTER);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_MAGFILTER);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSU);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSV);
	STATEMANAGER.RestoreFVF();
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
	STATEMANAGER.RestoreRenderState(D3DRS_ZENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_FOGENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);

	SAFE_RELEASE(lpOldRT);
	SAFE_RELEASE(lpOldDS);
	SAFE_RELEASE(lpBackBuffer);
}
