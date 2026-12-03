#include "StdAfx.h"
#include "../EterLib/StateManager.h"
#include "../EterLib/Camera.h"
#include "../SpeedTreeLib/SpeedTreeForestDirectX8.h"

#include "MapOutdoor.h"
#include "Area.h"

static int recreate = false;
static D3DXMATRIX s_matLightView;
static D3DXMATRIX s_matLightProj;
static D3DXVECTOR3 s_v3LightEye(0.0f, 0.0f, 0.0f);

void CMapOutdoor::SetShadowTextureSize(WORD size)
{
	WORD targetSize = (size >= 8192) ? 8192 : (size >= 4096 ? 4096 : (size >= 2048 ? 2048 : 1024));
	if (m_wShadowMapSize != targetSize)
	{
		recreate = true;
		Tracenf("ShadowTextureSize changed %d -> %d", m_wShadowMapSize, targetSize);
	}

	m_wShadowMapSize = targetSize;
}

void CMapOutdoor::SetShadowDistance(int iLevel)
{
	if (iLevel < 0) iLevel = 0;
	if (iLevel > 2) iLevel = 2;
	m_iShadowDistanceLevel = iLevel;
	switch (iLevel)
	{
	case 0: m_fShadowFadeDistance = 2000.0f; break;
	case 1: m_fShadowFadeDistance = 5000.0f; break;
	case 2:
	default: m_fShadowFadeDistance = 10000.0f; break;
	}
}

void CMapOutdoor::SetShadowDistanceFloat(float fDistance)
{
	if (fDistance < 1000.0f) fDistance = 1000.0f;
	if (fDistance > 10000.0f) fDistance = 10000.0f;
	m_fShadowFadeDistance = fDistance;
	const float fOrthoExtent = 1500.0f + (fDistance - 1000.0f) * (8500.0f / 9000.0f);
	const float fHalfTexel = 0.5f / (float)(m_wShadowMapSize >= 1024 ? m_wShadowMapSize : 4096);
	D3DXMatrixScaling(&m_matDynamicShadowScale, 1.0f / fOrthoExtent, -1.0f / fOrthoExtent, 1.0f);
	m_matDynamicShadowScale._41 = 0.5f + fHalfTexel;
	m_matDynamicShadowScale._42 = 0.5f + fHalfTexel;
}

void CMapOutdoor::CreateCharacterShadowTexture()
{
	extern bool GRAPHICS_CAPS_CAN_NOT_DRAW_SHADOW;

	if (GRAPHICS_CAPS_CAN_NOT_DRAW_SHADOW)
		return;

	ReleaseCharacterShadowTexture();

	if (m_wShadowMapSize < 1024)
		m_wShadowMapSize = 4096;
	if (IsLowTextureMemory() && m_wShadowMapSize > 2048)
		m_wShadowMapSize = 2048;

	auto tryCreateShadowCascade = [&](int idx, WORD wSize) -> bool
	{
		SAFE_RELEASE(m_lpCharacterShadowMapRenderTargetSurface[idx]);
		SAFE_RELEASE(m_lpCharacterShadowMapDepthSurface[idx]);
		SAFE_RELEASE(m_lpCharacterShadowMapTexture[idx]);

		if (FAILED(ms_lpd3dDevice->CreateTexture(wSize, wSize, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &m_lpCharacterShadowMapTexture[idx], NULL)))
		{
			if (FAILED(ms_lpd3dDevice->CreateTexture(wSize, wSize, 1, D3DUSAGE_RENDERTARGET, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &m_lpCharacterShadowMapTexture[idx], NULL)))
				return false;
		}
		if (FAILED(m_lpCharacterShadowMapTexture[idx]->GetSurfaceLevel(0, &m_lpCharacterShadowMapRenderTargetSurface[idx])))
			return false;
		if (FAILED(ms_lpd3dDevice->CreateDepthStencilSurface(wSize, wSize, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, TRUE, &m_lpCharacterShadowMapDepthSurface[idx], NULL)))
		{
			if (FAILED(ms_lpd3dDevice->CreateDepthStencilSurface(wSize, wSize, D3DFMT_D16, D3DMULTISAMPLE_NONE, 0, TRUE, &m_lpCharacterShadowMapDepthSurface[idx], NULL)))
				return false;
		}
		return true;
	};

	const bool bNeedFarCascade = (m_iShadowQualityLevel >= 2);
	if (!tryCreateShadowCascade(0, m_wShadowMapSize) || (bNeedFarCascade && !tryCreateShadowCascade(1, m_wShadowMapSize)))
	{
		if (m_wShadowMapSize > 2048)
		{
			m_wShadowMapSize = 2048;
			if (!tryCreateShadowCascade(0, 2048) || (bNeedFarCascade && !tryCreateShadowCascade(1, 2048)))
			{
				TraceError("CMapOutdoor Unable to create Character Shadow render targets (%dx%d)\n", m_wShadowMapSize, m_wShadowMapSize);
				ReleaseCharacterShadowTexture();
				return;
			}
		}
		else
		{
			TraceError("CMapOutdoor Unable to create Character Shadow render targets (%dx%d)\n", m_wShadowMapSize, m_wShadowMapSize);
			ReleaseCharacterShadowTexture();
			return;
		}
	}

	m_ShadowMapViewport.X = 0;
	m_ShadowMapViewport.Y = 0;
	m_ShadowMapViewport.Width = m_wShadowMapSize;
	m_ShadowMapViewport.Height = m_wShadowMapSize;
	m_ShadowMapViewport.MinZ = 0.0f;
	m_ShadowMapViewport.MaxZ = 1.0f;

	m_lpShadowCasterVS = NULL;
	m_lpShadowCasterPS = NULL;
	m_lpSpeedTreeShadowCasterPS = NULL;
	m_lpTerrainShadowReceiverVS = NULL;
	m_lpTerrainShadowReceiverPS = NULL;
}

void CMapOutdoor::ReleaseCharacterShadowTexture()
{
	for (int i = 0; i < 2; ++i)
	{
		SAFE_RELEASE(m_lpCharacterShadowMapRenderTargetSurface[i]);
		SAFE_RELEASE(m_lpCharacterShadowMapDepthSurface[i]);
		SAFE_RELEASE(m_lpCharacterShadowMapTexture[i]);
	}

	SAFE_RELEASE(m_lpShadowCasterVS);
	SAFE_RELEASE(m_lpShadowCasterPS);
	SAFE_RELEASE(m_lpSpeedTreeShadowCasterPS);
	SAFE_RELEASE(m_lpTerrainShadowReceiverVS);
	SAFE_RELEASE(m_lpTerrainShadowReceiverPS);
}

void CMapOutdoor::GetShadowLightVectors(D3DXVECTOR3& v3OutEye, D3DXVECTOR3& v3OutTarget, float fOrthoExtent) const
{
	D3DXVECTOR3 v3RawTarget = m_v3Player;
	if (D3DXVec3LengthSq(&v3RawTarget) < 0.001f)
	{
		if (CCamera* pCamera = CCameraManager::Instance().GetCurrentCamera())
			v3RawTarget = pCamera->GetTarget();
	}

	D3DXVECTOR3 v3SunDir;
	D3DXCOLOR kSunCol, kZenithCol, kHorizonCol, kFogCol;
	float fStars = 0.0f;
	GetActiveAtmosphere(v3SunDir, kSunCol, kZenithCol, kHorizonCol, kFogCol, fStars);

	D3DXVECTOR3 v3Up(0.0f, 0.0f, 1.0f);
	if (fabsf(v3SunDir.z) > 0.99f)
		v3Up = D3DXVECTOR3(0.0f, 1.0f, 0.0f);

	const float fShadowSize = (float)(m_wShadowMapSize >= 1024 ? m_wShadowMapSize : 4096);
	const float fTexelWorld = fOrthoExtent / fShadowSize;

	D3DXMATRIX matLightRot, matInvLightRot;
	D3DXVECTOR3 v3Zero(0.0f, 0.0f, 0.0f);
	D3DXMatrixLookAtRH(&matLightRot, &v3Zero, &v3SunDir, &v3Up);
	D3DXMatrixInverse(&matInvLightRot, NULL, &matLightRot);

	D3DXVECTOR3 v3LightSpaceTarget;
	D3DXVec3TransformCoord(&v3LightSpaceTarget, &v3RawTarget, &matLightRot);
	v3LightSpaceTarget.x = floorf(v3LightSpaceTarget.x / fTexelWorld) * fTexelWorld;
	v3LightSpaceTarget.y = floorf(v3LightSpaceTarget.y / fTexelWorld) * fTexelWorld;

	D3DXVec3TransformCoord(&v3OutTarget, &v3LightSpaceTarget, &matInvLightRot);
	v3OutEye = v3OutTarget - v3SunDir * 15000.0f;
}

DWORD dwLightEnable = FALSE;
static DWORD s_dwPrevZEnable = TRUE;
static DWORD s_dwPrevZWrite = TRUE;
static DWORD s_dwPrevAlphaBlend = FALSE;
static DWORD s_dwPrevAlphaTest = FALSE;
static DWORD s_dwPrevCullMode = D3DCULL_CCW;

bool CMapOutdoor::BeginRenderCharacterShadowToTexture(int iCascade)
{
	CCamera* pCurrentCamera = CCameraManager::Instance().GetCurrentCamera();

	if (!pCurrentCamera)
		return false;

	if (recreate)
	{
		CreateCharacterShadowTexture();
		recreate = false;
	}

	const int idx = (iCascade == 1) ? 1 : 0;
	if (!m_lpCharacterShadowMapRenderTargetSurface[idx] || !m_lpCharacterShadowMapDepthSurface[idx])
		return false;

	const float fFarExtent = max(3200.0f, 3200.0f + (m_fShadowFadeDistance - 1000.0f) * (11800.0f / 9000.0f));
	const float fOrthoExtent = (idx == 0) ? 3200.0f : fFarExtent;

	D3DXVECTOR3 v3Target;
	GetShadowLightVectors(s_v3LightEye, v3Target, fOrthoExtent);

	D3DXVECTOR3 v3SunDir = v3Target - s_v3LightEye;
	D3DXVec3Normalize(&v3SunDir, &v3SunDir);
	D3DXVECTOR3 v3Up(0.0f, 0.0f, 1.0f);
	if (fabsf(v3SunDir.z) > 0.99f)
		v3Up = D3DXVECTOR3(0.0f, 1.0f, 0.0f);

	D3DXMatrixLookAtRH(&s_matLightView, &s_v3LightEye, &v3Target, &v3Up);
	D3DXMatrixOrthoRH(&s_matLightProj, fOrthoExtent, fOrthoExtent, 11500.0f, 18500.0f);
	const float fHalfTexel = 0.5f / (float)(m_wShadowMapSize >= 1024 ? m_wShadowMapSize : 4096);
	if (idx == 0)
	{
		m_matLightView = s_matLightView;
		D3DXMatrixScaling(&m_matDynamicShadowScale, 1.0f / fOrthoExtent, -1.0f / fOrthoExtent, 1.0f);
		m_matDynamicShadowScale._41 = 0.5f + fHalfTexel;
		m_matDynamicShadowScale._42 = 0.5f + fHalfTexel;
		D3DXMatrixMultiply(&m_matLightViewProj, &s_matLightView, &s_matLightProj);
	}
	else
	{
		m_matLightViewFar = s_matLightView;
		D3DXMatrixScaling(&m_matDynamicShadowScaleFar, 1.0f / fOrthoExtent, -1.0f / fOrthoExtent, 1.0f);
		m_matDynamicShadowScaleFar._41 = 0.5f + fHalfTexel;
		m_matDynamicShadowScaleFar._42 = 0.5f + fHalfTexel;
	}

	STATEMANAGER.SaveTransform(D3DTS_VIEW, &s_matLightView);
	STATEMANAGER.SaveTransform(D3DTS_PROJECTION, &s_matLightProj);

	dwLightEnable = STATEMANAGER.GetRenderState(D3DRS_LIGHTING);
	s_dwPrevZEnable = STATEMANAGER.GetRenderState(D3DRS_ZENABLE);
	s_dwPrevZWrite = STATEMANAGER.GetRenderState(D3DRS_ZWRITEENABLE);
	s_dwPrevAlphaBlend = STATEMANAGER.GetRenderState(D3DRS_ALPHABLENDENABLE);
	s_dwPrevAlphaTest = STATEMANAGER.GetRenderState(D3DRS_ALPHATESTENABLE);
	s_dwPrevCullMode = STATEMANAGER.GetRenderState(D3DRS_CULLMODE);

	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
	STATEMANAGER.SetRenderState(D3DRS_ZENABLE, TRUE);
	STATEMANAGER.SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	STATEMANAGER.SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	STATEMANAGER.SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	const float fClipZ = (D3DXVec3LengthSq(&m_v3Player) > 0.001f) ? (m_v3Player.z - 120.0f) : -150.0f;
	D3DXPLANE kGroundClipPlane(0.0f, 0.0f, 1.0f, -fClipZ);
	ms_lpd3dDevice->SetClipPlane(0, (const float*)&kGroundClipPlane);
	STATEMANAGER.SaveRenderState(D3DRS_CLIPPLANEENABLE, D3DCLIPPLANE0);

	bool bSuccess = true;

	if (FAILED(ms_lpd3dDevice->GetRenderTarget(0, &m_lpBackupRenderTargetSurface)))
	{
		TraceError("CMapOutdoor::BeginRenderCharacterShadowToTexture : Unable to Save Window Render Target\n");
		bSuccess = false;
	}

	if (FAILED(ms_lpd3dDevice->GetDepthStencilSurface(&m_lpBackupDepthSurface)))
	{
		TraceError("CMapOutdoor::BeginRenderCharacterShadowToTexture : Unable to Save Window Depth Surface\n");
		bSuccess = false;
	}

	if (FAILED(ms_lpd3dDevice->SetRenderTarget(0, m_lpCharacterShadowMapRenderTargetSurface[idx])) || FAILED(ms_lpd3dDevice->SetDepthStencilSurface(m_lpCharacterShadowMapDepthSurface[idx])))
	{
		TraceError("CMapOutdoor::BeginRenderCharacterShadowToTexture : Unable to Set Shadow Map Render Target\n");
		bSuccess = false;
	}

	if (FAILED(ms_lpd3dDevice->Clear(0L, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, D3DCOLOR_XRGB(0xFF, 0xFF, 0xFF), 1.0f, 0)))
	{
		TraceError("CMapOutdoor::BeginRenderCharacterShadowToTexture : Unable to Clear Render Target");
		bSuccess = false;
	}

	if (FAILED(ms_lpd3dDevice->GetViewport(&m_BackupViewport)))
	{
		TraceError("CMapOutdoor::BeginRenderCharacterShadowToTexture : Unable to Save Window Viewport\n");
		bSuccess = false;
	}

	if (FAILED(ms_lpd3dDevice->SetViewport(&m_ShadowMapViewport)))
	{
		TraceError("CMapOutdoor::BeginRenderCharacterShadowToTexture : Unable to Set Shadow Map viewport\n");
		bSuccess = false;
	}

	STATEMANAGER.SetShadowCasterMode(true);
	STATEMANAGER.SetVertexShader(NULL);
	STATEMANAGER.SetPixelShader(NULL);
	STATEMANAGER.SaveRenderState(D3DRS_TEXTUREFACTOR, 0xFF808080);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TFACTOR);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	STATEMANAGER.SaveTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SaveTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	return bSuccess;
}

void CMapOutdoor::RenderDirectionalShadowCasters()
{
	// 1. Buildings / Area static objects
	if (IsVisiblePart(PART_OBJECT))
	{
		for (int i = 0; i < AROUND_AREA_NUM; ++i)
		{
			CArea* pArea;
			if (GetAreaPointer(i, &pArea))
				pArea->Render();
		}
	}

	// 2. SpeedTree branches, fronds, and alpha-tested leaves (fixed-function shadow pass)
	if (IsVisiblePart(PART_TREE))
	{
		STATEMANAGER.SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
		STATEMANAGER.SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
		STATEMANAGER.SetRenderState(D3DRS_ALPHAREF, 128);

		CSpeedTreeForestDirectX8& rkForest = CSpeedTreeForestDirectX8::Instance();
		rkForest.UpdateShadowCompoundMatrix(s_matLightView, s_matLightProj);
		rkForest.Render(Forest_RenderAll | Forest_RenderToShadow);

		STATEMANAGER.SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
		STATEMANAGER.SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
		STATEMANAGER.SetRenderState(D3DRS_ALPHAREF, 0);
	}
}

void CMapOutdoor::EndRenderCharacterShadowToTexture()
{
	STATEMANAGER.SetShadowCasterMode(false);
	STATEMANAGER.RestoreTextureStageState(1, D3DTSS_ALPHAOP);
	STATEMANAGER.RestoreTextureStageState(1, D3DTSS_COLOROP);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_ALPHAOP);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_ALPHAARG1);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
	STATEMANAGER.RestoreRenderState(D3DRS_TEXTUREFACTOR);

	ms_lpd3dDevice->SetViewport(&m_BackupViewport);

	ms_lpd3dDevice->SetRenderTarget(0, m_lpBackupRenderTargetSurface);
	ms_lpd3dDevice->SetDepthStencilSurface(m_lpBackupDepthSurface);

	SAFE_RELEASE(m_lpBackupRenderTargetSurface);
	SAFE_RELEASE(m_lpBackupDepthSurface);

	STATEMANAGER.RestoreTransform(D3DTS_VIEW);
	STATEMANAGER.RestoreTransform(D3DTS_PROJECTION);

	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, dwLightEnable);
	STATEMANAGER.SetRenderState(D3DRS_ZENABLE, s_dwPrevZEnable);
	STATEMANAGER.SetRenderState(D3DRS_ZWRITEENABLE, s_dwPrevZWrite);
	STATEMANAGER.SetRenderState(D3DRS_ALPHABLENDENABLE, s_dwPrevAlphaBlend);
	STATEMANAGER.SetRenderState(D3DRS_ALPHATESTENABLE, s_dwPrevAlphaTest);
	STATEMANAGER.SetRenderState(D3DRS_CULLMODE, s_dwPrevCullMode);
	STATEMANAGER.RestoreRenderState(D3DRS_CLIPPLANEENABLE);
}
