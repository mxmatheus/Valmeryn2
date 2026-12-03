#include "StdAfx.h"
#include "../EterLib/StateManager.h"
#include "../EterLib/ResourceManager.h"
#include "../EterLib/Camera.h"

#include "MapOutdoor.h"
#include "TerrainPatch.h"

static const char* s_szWaterVS = R"(
float4x4 g_matWorldViewProj : register(c0);
float4x4 g_matWorld         : register(c4);
float4   g_vFogParams       : register(c8);
float4x4 g_matReflViewProj  : register(c9);
float4   g_vCamPosVS        : register(c13);

struct VS_INPUT
{
    float3 Position : POSITION0;
    float4 Color    : COLOR0;
};

struct VS_OUTPUT
{
    float4 Position    : POSITION0;
    float3 WorldPos    : TEXCOORD0;
    float2 FogAndAlpha : TEXCOORD1;
    float4 ReflPos     : TEXCOORD2;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT output;
    float4 localPos = float4(input.Position, 1.0f);
    float4 worldPos = mul(localPos, g_matWorld);
    output.Position = mul(localPos, g_matWorldViewProj);
    output.WorldPos = worldPos.xyz;
    output.ReflPos  = mul(localPos, g_matReflViewProj);

    float dist = length(g_vCamPosVS.xyz - worldPos.xyz);
    float fogFactor = saturate((dist - g_vFogParams.y) * g_vFogParams.w);
    output.FogAndAlpha = float2(fogFactor, input.Color.a);
    return output;
}
)";

static const char* s_szWaterPS = R"(
sampler2D g_ReflectionSampler : register(s0);

float4 g_vCameraPos : register(c0); // xyz = camera eye, w = timeSec
float4 g_vSunDir    : register(c1); // xyz = sun light direction
float4 g_vSunColor  : register(c2); // rgb = sun diffuse color
float4 g_vSkyColor  : register(c3); // rgb = sky reflection color
float4 g_vFogColor  : register(c4); // rgb = horizon fog color

struct VS_OUTPUT
{
    float4 Position    : POSITION0;
    float3 WorldPos    : TEXCOORD0;
    float2 FogAndAlpha : TEXCOORD1;
    float4 ReflPos     : TEXCOORD2;
};

float3 ComputeProceduralWaveNormal(float2 xy, float t)
{
    // 4 non-axis-aligned wave directions (23, 67, 115, 162 deg) to eliminate grid artifacts
    float2 d1 = float2(0.9205f, 0.3907f);  // 23 deg
    float2 d2 = float2(0.3907f, 0.9205f);  // 67 deg
    float2 d3 = float2(-0.4226f, 0.9063f); // 115 deg
    float2 d4 = float2(-0.9511f, 0.3090f); // 162 deg

    float p1 = dot(xy, d1) * 0.032f + t * 1.15f;
    float p2 = dot(xy, d2) * 0.051f - t * 1.45f;
    float p3 = dot(xy, d3) * 0.087f + t * 1.95f;
    float p4 = dot(xy, d4) * 0.145f - t * 2.35f;

    float2 grad = d1 * cos(p1 + sin(p2) * 0.5f) * 0.14f
                + d2 * cos(p2 + cos(p3) * 0.4f) * 0.11f
                + d3 * cos(p3) * 0.08f
                + d4 * cos(p4) * 0.05f;

    return normalize(float3(-grad.x, -grad.y, 1.0f));
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    float t = g_vCameraPos.w;
    float3 N = ComputeProceduralWaveNormal(input.WorldPos.xy, t);
    float3 V = normalize(g_vCameraPos.xyz - input.WorldPos);

    float ndotv = saturate(dot(N, V));
    float fresnel = 0.12f + 0.88f * pow(1.0f - ndotv, 2.5f);

    float3 skyCol = g_vSkyColor.rgb;
    float skyLuma = saturate(dot(skyCol, float3(0.299f, 0.587f, 0.114f)) + 0.22f);

    float shoreAlpha = saturate(input.FogAndAlpha.y);
    float depthT = saturate(shoreAlpha * 1.35f);
    float3 shallowCol = float3(0.06f, 0.56f, 0.62f) * skyLuma;
    float3 deepCol    = float3(0.01f, 0.14f, 0.34f) * skyLuma;
    float3 waterBody  = lerp(shallowCol, deepCol, depthT);

    // Caustics shimmer
    float c1 = sin(input.WorldPos.x * 0.09f + t * 1.8f) * cos(input.WorldPos.y * 0.09f - t * 1.4f);
    float c2 = sin((input.WorldPos.x + input.WorldPos.y) * 0.07f - t * 1.5f);
    float caustic = pow(saturate((c1 + c2) * 0.5f + 0.5f), 4.0f) * (1.0f - depthT * 0.6f) * 0.28f;
    waterBody += g_vSunColor.rgb * caustic * skyLuma;

    // Planar Reflection distorted by dual-layer wave normals
    float2 reflUV;
    reflUV.x = (input.ReflPos.x / max(input.ReflPos.w, 0.001f)) * 0.5f + 0.5f;
    reflUV.y = (-input.ReflPos.y / max(input.ReflPos.w, 0.001f)) * 0.5f + 0.5f;
    reflUV += N.xy * 0.045f;
    float3 planarRefl = tex2D(g_ReflectionSampler, saturate(reflUV)).rgb;
    float3 skyReflect = lerp(planarRefl, skyCol, 0.22f);

    float3 color = lerp(waterBody, skyReflect, saturate(fresnel * 0.92f));

    // Specular Sun Glint
    float3 L = normalize(-g_vSunDir.xyz);
    float3 H = normalize(L + V);
    float ndoth = saturate(dot(N, H));
    float specTight = pow(ndoth, 72.0f) * 3.4f;
    float specBroad = pow(ndoth, 14.0f) * 0.45f;
    color += g_vSunColor.rgb * (specTight + specBroad);

    // Animated Shore Foam
    float foamWave = sin(shoreAlpha * 28.0f - t * 2.8f + sin(input.WorldPos.x * 0.045f + input.WorldPos.y * 0.045f) * 2.2f);
    float foamMask = saturate(1.0f - shoreAlpha * 2.6f) * saturate(shoreAlpha * 8.0f);
    float foamFactor = foamMask * pow(saturate(foamWave * 0.5f + 0.5f), 1.4f) * 0.75f;
    float3 foamColor = lerp(float3(0.88f, 0.95f, 1.0f), g_vSunColor.rgb, 0.25f) * skyLuma;
    color = lerp(color, foamColor, foamFactor);

    float outAlpha = saturate(shoreAlpha * (0.65f + 0.35f * fresnel) + foamFactor * 0.35f);
    color = lerp(color, g_vFogColor.rgb, input.FogAndAlpha.x);

    return float4(color, outAlpha);
}
)";

static bool CompileEmbeddedWaterShader(LPDIRECT3DDEVICE9EX lpDevice, const char* c_szEntry, const char* c_szProfile, LPDIRECT3DVERTEXSHADER9* ppVS, LPDIRECT3DPIXELSHADER9* ppPS)
{
	LPD3DXBUFFER lpShaderCode = NULL;
	LPD3DXBUFFER lpErrorMsg = NULL;

	const char* szSrc = ppVS ? s_szWaterVS : s_szWaterPS;
	HRESULT hr = D3DXCompileShader(
		szSrc,
		(UINT)strlen(szSrc),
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
			TraceError("Embedded Water HLSL compile error (%s): %s", c_szEntry, (const char*)lpErrorMsg->GetBufferPointer());
			lpErrorMsg->Release();
		}
		else
		{
			TraceError("Embedded Water HLSL compile failed (%s) hr=0x%08X", c_szEntry, hr);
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

void CMapOutdoor::ReleaseWaterReflectionResources()
{
	SAFE_RELEASE(m_lpWaterReflectionSurf);
	SAFE_RELEASE(m_lpWaterReflectionTex);
	SAFE_RELEASE(m_lpWaterReflectionDepth);
}

void CMapOutdoor::RenderWaterReflection(float fWaterZ, D3DXMATRIX& matOutReflVP)
{
	D3DXMatrixMultiply(&matOutReflVP, &ms_matView, &ms_matProj);

	if (!ms_lpd3dDevice || m_bRenderingReflection)
		return;

	if (!m_lpWaterReflectionTex || !m_lpWaterReflectionSurf || !m_lpWaterReflectionDepth)
	{
		ReleaseWaterReflectionResources();
		if (FAILED(ms_lpd3dDevice->CreateTexture(m_uWaterReflSize, m_uWaterReflSize, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &m_lpWaterReflectionTex, NULL)) ||
			FAILED(m_lpWaterReflectionTex->GetSurfaceLevel(0, &m_lpWaterReflectionSurf)))
		{
			ReleaseWaterReflectionResources();
			return;
		}
		if (FAILED(ms_lpd3dDevice->CreateDepthStencilSurface(m_uWaterReflSize, m_uWaterReflSize, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, TRUE, &m_lpWaterReflectionDepth, NULL)))
		{
			if (FAILED(ms_lpd3dDevice->CreateDepthStencilSurface(m_uWaterReflSize, m_uWaterReflSize, D3DFMT_D16, D3DMULTISAMPLE_NONE, 0, TRUE, &m_lpWaterReflectionDepth, NULL)))
			{
				ReleaseWaterReflectionResources();
				return;
			}
		}
	}

	LPDIRECT3DSURFACE9 lpOldRT = NULL;
	LPDIRECT3DSURFACE9 lpOldDS = NULL;
	D3DVIEWPORT9 oldVP;
	ms_lpd3dDevice->GetRenderTarget(0, &lpOldRT);
	ms_lpd3dDevice->GetDepthStencilSurface(&lpOldDS);
	ms_lpd3dDevice->GetViewport(&oldVP);

	D3DXPLANE waterPlane;
	D3DXVECTOR3 v3Pt(0.0f, 0.0f, fWaterZ);
	D3DXVECTOR3 v3Norm(0.0f, 0.0f, 1.0f);
	D3DXPlaneFromPointNormal(&waterPlane, &v3Pt, &v3Norm);

	D3DXMATRIX matReflect, matReflView;
	D3DXMatrixReflect(&matReflect, &waterPlane);
	D3DXMatrixMultiply(&matReflView, &matReflect, &ms_matView);
	D3DXMatrixMultiply(&matOutReflVP, &matReflView, &ms_matProj);

	D3DXMATRIX matSavedView = ms_matView;
	D3DXMATRIX matSavedWorld = m_matWorldForCommonUse;
	std::vector<std::pair<float, long> > savedPatchVector = m_PatchVector;

	ms_lpd3dDevice->SetRenderTarget(0, m_lpWaterReflectionSurf);
	ms_lpd3dDevice->SetDepthStencilSurface(m_lpWaterReflectionDepth);
	D3DVIEWPORT9 reflVP = { 0, 0, m_uWaterReflSize, m_uWaterReflSize, 0.0f, 1.0f };
	ms_lpd3dDevice->SetViewport(&reflVP);

	D3DXVECTOR3 v3SunDir;
	D3DXCOLOR kSunCol, kZenithCol, kHorizonCol, kFogCol;
	float fStars = 0.0f;
	GetActiveAtmosphere(v3SunDir, kSunCol, kZenithCol, kHorizonCol, kFogCol, fStars);
	ms_lpd3dDevice->Clear(0L, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, (DWORD)kHorizonCol, 1.0f, 0);

	m_bRenderingReflection = true;
	STATEMANAGER.SaveTransform(D3DTS_VIEW, &matReflView);
	ms_matView = matReflView;
	D3DXMatrixInverse(&m_matViewInverse, NULL, &ms_matView);
	STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	RenderSky();
	if (!m_bEnableTerrainOnlyForHeight)
		RenderTerrain();
	RenderArea(false);

	STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);
	ms_matView = matSavedView;
	D3DXMatrixInverse(&m_matViewInverse, NULL, &ms_matView);
	STATEMANAGER.RestoreTransform(D3DTS_VIEW);
	m_matWorldForCommonUse = matSavedWorld;
	m_PatchVector = savedPatchVector;
	m_bRenderingReflection = false;

	ms_lpd3dDevice->SetViewport(&oldVP);
	ms_lpd3dDevice->SetRenderTarget(0, lpOldRT);
	ms_lpd3dDevice->SetDepthStencilSurface(lpOldDS);
	SAFE_RELEASE(lpOldRT);
	SAFE_RELEASE(lpOldDS);
}

void CMapOutdoor::LoadWaterTexture()
{
	UnloadWaterTexture();
	char buf[256];
	for (int i = 0; i < 30; ++i)
	{
		sprintf(buf, "d:/ymir Work/special/water/%02d.dds", i + 1);
		m_WaterInstances[i].SetImagePointer((CGraphicImage*)CResourceManager::Instance().GetResourcePointer(buf));
	}

	if (ms_lpd3dDevice)
	{
		m_bWaterShaderTried = true;
		CompileEmbeddedWaterShader(ms_lpd3dDevice, "vs_main", "vs_3_0", &m_lpWaterVS, NULL);
		CompileEmbeddedWaterShader(ms_lpd3dDevice, "ps_main", "ps_3_0", NULL, &m_lpWaterPS);
		if (!m_lpWaterVS || !m_lpWaterPS)
		{
			SAFE_RELEASE(m_lpWaterVS);
			SAFE_RELEASE(m_lpWaterPS);
		}
	}
}

void CMapOutdoor::UnloadWaterTexture()
{
	for (int i = 0; i < 30; ++i)
		m_WaterInstances[i].Destroy();

	SAFE_RELEASE(m_lpWaterVS);
	SAFE_RELEASE(m_lpWaterPS);
	ReleaseWaterReflectionResources();
	m_bWaterShaderTried = false;
}

void CMapOutdoor::RenderWater()
{
	if (m_bRenderingReflection || m_PatchVector.empty())
		return;

	if (!IsVisiblePart(PART_WATER))
		return;

	if (!m_bWaterShaderTried && ms_lpd3dDevice)
	{
		m_bWaterShaderTried = true;
		CompileEmbeddedWaterShader(ms_lpd3dDevice, "vs_main", "vs_3_0", &m_lpWaterVS, NULL);
		CompileEmbeddedWaterShader(ms_lpd3dDevice, "ps_main", "ps_3_0", NULL, &m_lpWaterPS);
		if (!m_lpWaterVS || !m_lpWaterPS)
		{
			SAFE_RELEASE(m_lpWaterVS);
			SAFE_RELEASE(m_lpWaterPS);
		}
	}

	//////////////////////////////////////////////////////////////////////////
	// Water height oscillation
	static float s_fWaterHeightCurrent = 0;
	static float s_fWaterHeightBegin = 0;
	static float s_fWaterHeightEnd = 0;
	static DWORD s_dwLastHeightChangeTime = CTimer::Instance().GetCurrentMillisecond();
	static DWORD s_dwBlendtime = 300;

	if ((CTimer::Instance().GetCurrentMillisecond() - s_dwLastHeightChangeTime) > s_dwBlendtime)
	{
		s_dwBlendtime = random_range(1000, 3000);

		if (s_fWaterHeightEnd == 0)
			s_fWaterHeightEnd = -random_range(0, 15);
		else
			s_fWaterHeightEnd = 0;

		s_fWaterHeightBegin = s_fWaterHeightCurrent;
		s_dwLastHeightChangeTime = CTimer::Instance().GetCurrentMillisecond();
	}

	s_fWaterHeightCurrent = s_fWaterHeightBegin + (s_fWaterHeightEnd - s_fWaterHeightBegin) * (float)((CTimer::Instance().GetCurrentMillisecond() - s_dwLastHeightChangeTime) / (float)s_dwBlendtime);

	//////////////////////////////////////////////////////////////////////////
	// Modern SM 3.0 HLSL Water + Planar Reflection Path
	if (m_lpWaterVS && m_lpWaterPS)
	{
		D3DXMATRIX matReflVP;
		RenderWaterReflection(s_fWaterHeightCurrent, matReflVP);

		D3DXMatrixIdentity(&m_matWorldForCommonUse);
		m_matWorldForCommonUse._43 = s_fWaterHeightCurrent;
		STATEMANAGER.SetTransform(D3DTS_WORLD, &m_matWorldForCommonUse);

		STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);
		STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
		STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		STATEMANAGER.SetVertexDeclaration(NULL);
		STATEMANAGER.SaveFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);
		ms_lpd3dDevice->SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);
		STATEMANAGER.SaveSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
		STATEMANAGER.SaveSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
		STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

		D3DXMATRIX matWVP, matWorldT, matReflWVP;
		D3DXMatrixMultiply(&matWVP, &m_matWorldForCommonUse, &ms_matView);
		D3DXMatrixMultiply(&matWVP, &matWVP, &ms_matProj);
		D3DXMatrixTranspose(&matWVP, &matWVP);
		D3DXMatrixTranspose(&matWorldT, &m_matWorldForCommonUse);
		D3DXMatrixMultiply(&matReflWVP, &m_matWorldForCommonUse, &matReflVP);
		D3DXMatrixTranspose(&matReflWVP, &matReflWVP);

		const float fTimeSec = ELTimer_GetMSec() * 0.001f;
		float fFogNear = __GetNoFogDistance();
		float fFogFar = __GetFogDistance();
		if (mc_pEnvironmentData)
		{
			fFogNear = mc_pEnvironmentData->GetFogNearDistance();
			fFogFar = mc_pEnvironmentData->GetFogFarDistance();
		}

		D3DXVECTOR3 v3SunDir;
		D3DXCOLOR kSunColor, kZenithCol, kSkyColor, kFogColor;
		float fStars = 0.0f;
		GetActiveAtmosphere(v3SunDir, kSunColor, kZenithCol, kSkyColor, kFogColor, fStars);

		const float fFogRange = (fFogFar - fFogNear) > 1.0f ? (fFogFar - fFogNear) : 1.0f;
		const float vfFogParams[4] = { fTimeSec, fFogNear, fFogFar, 1.0f / fFogRange };

		D3DXVECTOR3 v3Eye(0.0f, 0.0f, 0.0f);
		if (CCamera* pCam = CCameraManager::Instance().GetCurrentCamera())
			v3Eye = pCam->GetEye();

		const float vfCamPos[4] = { v3Eye.x, v3Eye.y, v3Eye.z, fTimeSec };
		const float vfSunDir[4] = { v3SunDir.x, v3SunDir.y, v3SunDir.z, 0.0f };
		const float vfSunCol[4] = { kSunColor.r, kSunColor.g, kSunColor.b, 1.0f };
		const float vfSkyCol[4] = { kSkyColor.r, kSkyColor.g, kSkyColor.b, 1.0f };
		const float vfFogCol[4] = { kFogColor.r, kFogColor.g, kFogColor.b, 1.0f };

		STATEMANAGER.SetTexture(0, m_lpWaterReflectionTex);
		STATEMANAGER.SetVertexShader(m_lpWaterVS);
		STATEMANAGER.SetPixelShader(m_lpWaterPS);

		STATEMANAGER.SetVertexShaderConstant(0, (const float*)&matWVP, 4);
		STATEMANAGER.SetVertexShaderConstant(4, (const float*)&matWorldT, 4);
		STATEMANAGER.SetVertexShaderConstant(8, vfFogParams, 1);
		STATEMANAGER.SetVertexShaderConstant(9, (const float*)&matReflWVP, 4);
		STATEMANAGER.SetVertexShaderConstant(13, vfCamPos, 1);

		STATEMANAGER.SetPixelShaderConstant(0, vfCamPos, 1);
		STATEMANAGER.SetPixelShaderConstant(1, vfSunDir, 1);
		STATEMANAGER.SetPixelShaderConstant(2, vfSunCol, 1);
		STATEMANAGER.SetPixelShaderConstant(3, vfSkyCol, 1);
		STATEMANAGER.SetPixelShaderConstant(4, vfFogCol, 1);

		STATEMANAGER.SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		for (auto i = m_PatchVector.begin(); i != m_PatchVector.end(); ++i)
			DrawWater(i->second);

		STATEMANAGER.SetVertexShader(NULL);
		STATEMANAGER.SetPixelShader(NULL);
		STATEMANAGER.SetTexture(0, NULL);

		m_matWorldForCommonUse._43 = 0.0f;

		STATEMANAGER.RestoreSamplerState(0, D3DSAMP_MINFILTER);
		STATEMANAGER.RestoreSamplerState(0, D3DSAMP_MAGFILTER);
		STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSU);
		STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSV);
		STATEMANAGER.RestoreFVF();
		STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
		STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
		STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
		STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
		STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);
		return;
	}

	//////////////////////////////////////////////////////////////////////////
	// Fixed-Function Fallback Path
	m_matWorldForCommonUse._43 = s_fWaterHeightCurrent;
	m_matWorldForCommonUse._41 = 0.0f;
	m_matWorldForCommonUse._42 = 0.0f;
	STATEMANAGER.SetTransform(D3DTS_WORLD, &m_matWorldForCommonUse);

	D3DXMATRIX matTexTransformWater;

	STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	STATEMANAGER.SaveRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1);
	STATEMANAGER.SaveRenderState(D3DRS_COLORVERTEX, TRUE);

	STATEMANAGER.SetTexture(0, m_WaterInstances[((ELTimer_GetMSec() / 70) % 30)].GetTexturePointer()->GetD3DTexture());

	D3DXMatrixScaling(&matTexTransformWater, m_fWaterTexCoordBase, -m_fWaterTexCoordBase, 0.0f);
	D3DXMatrixMultiply(&matTexTransformWater, &m_matViewInverse, &matTexTransformWater);

	STATEMANAGER.SaveTransform(D3DTS_TEXTURE0, &matTexTransformWater);
	STATEMANAGER.SaveFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE);

	STATEMANAGER.SaveTextureStageState(0, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
	STATEMANAGER.SaveSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

	STATEMANAGER.SetTexture(1, NULL);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	float fFogDistance = __GetFogDistance();

	std::vector<std::pair<float, long> >::iterator i;

	for (i = m_PatchVector.begin(); i != m_PatchVector.end(); ++i)
	{
		if (i->first < fFogDistance)
			DrawWater(i->second);
	}

	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

	for (i = m_PatchVector.begin(); i != m_PatchVector.end(); ++i)
	{
		if (i->first >= fFogDistance)
			DrawWater(i->second);
	}

	m_matWorldForCommonUse._43 = 0.0f;

	STATEMANAGER.RestoreFVF();
	STATEMANAGER.RestoreTransform(D3DTS_TEXTURE0);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_MINFILTER);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_MAGFILTER);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_MIPFILTER);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSU);
	STATEMANAGER.RestoreSamplerState(0, D3DSAMP_ADDRESSV);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_TEXCOORDINDEX);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS);

	STATEMANAGER.RestoreRenderState(D3DRS_DIFFUSEMATERIALSOURCE);
	STATEMANAGER.RestoreRenderState(D3DRS_COLORVERTEX);
	STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_CULLMODE);
}

void CMapOutdoor::DrawWater(long patchnum)
{
	assert(NULL != m_pTerrainPatchProxyList);
	if (!m_pTerrainPatchProxyList)
		return;

	CTerrainPatchProxy& rkTerrainPatchProxy = m_pTerrainPatchProxyList[patchnum];

	if (!rkTerrainPatchProxy.isUsed())
		return;

	if (!rkTerrainPatchProxy.isWaterExists())
		return;

	CGraphicVertexBuffer* pkVB = rkTerrainPatchProxy.GetWaterVertexBufferPointer();
	if (!pkVB)
		return;

	if (!pkVB->GetD3DVertexBuffer())
		return;

	UINT uPriCount = rkTerrainPatchProxy.GetWaterFaceCount();
	if (!uPriCount)
		return;

	STATEMANAGER.SetStreamSource(0, pkVB->GetD3DVertexBuffer(), sizeof(SWaterVertex));
	STATEMANAGER.DrawPrimitive(D3DPT_TRIANGLELIST, 0, uPriCount);

	ms_faceCount += uPriCount;
}
