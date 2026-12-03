#include "StdAfx.h"
#include "MapOutdoor.h"

#include "../EterLib/StateManager.h"
#include "../ScriptLib/StdAfx.h"

#include "../UserInterface/PythonSystem.h"
#include "../UserInterface/PythonBackground.h"

static LPDIRECT3DVERTEXSHADER9 s_lpFlatShadowSlopeVS = NULL;
static LPDIRECT3DPIXELSHADER9  s_lpFlatShadowSlopePS = NULL;
static LPDIRECT3DVERTEXSHADER9 s_lpPuddleVS = NULL;
static LPDIRECT3DPIXELSHADER9  s_lpPuddlePS = NULL;
static LPDIRECT3DVERTEXSHADER9 s_lpTerrainReliefVS = NULL;
static LPDIRECT3DPIXELSHADER9  s_lpTerrainReliefPS = NULL;
static bool s_bFlatShadowSlopeTried = false;

static const char* s_szPuddleVS = R"(
float4x4 g_matWorldViewProj : register(c0);
float4x4 g_matWorld         : register(c4);

struct VS_INPUT
{
    float3 Position : POSITION0;
    float3 Normal   : NORMAL0;
};

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float3 WorldPos : TEXCOORD0;
    float  FlatMask : TEXCOORD1;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT o;
    float4 pos = float4(input.Position, 1.0f);
    o.Position = mul(pos, g_matWorldViewProj);
    o.WorldPos = mul(pos, g_matWorld).xyz;
    o.FlatMask = saturate((normalize(input.Normal).z - 0.92f) / 0.05f);
    return o;
}
)";

static const char* s_szPuddlePS = R"(
float4 g_vCamPos     : register(c0);
float4 g_vRainParams : register(c1); // x = wetness, y = isRaining (0..1), z = timeSec
float4 g_vSkyCol     : register(c2); // rgb = horizon reflection color
float4 g_vZenithCol  : register(c3); // rgb = zenith reflection color
float4 g_vSunDir     : register(c4); // xyz = sun dir
float4 g_vSunCol     : register(c5); // rgb = sun/moon specular color

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float3 WorldPos : TEXCOORD0;
    float  FlatMask : TEXCOORD1;
};

float hash21(float2 p)
{
    p = frac(p * float2(123.34f, 456.21f));
    p += dot(p, p + 45.32f);
    return frac(p.x * p.y);
}

float noise2D(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    f = f * f * (3.0f - 2.0f * f);
    float a = hash21(i);
    float b = hash21(i + float2(1.0f, 0.0f));
    float c = hash21(i + float2(0.0f, 1.0f));
    float d = hash21(i + float2(1.0f, 1.0f));
    return lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y);
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    float wetness = g_vRainParams.x;
    float fbm = noise2D(input.WorldPos.xy * 0.0042f) * 0.65f + noise2D(input.WorldPos.xy * 0.011f) * 0.35f;
    float puddle = smoothstep(0.55f, 0.78f, fbm) * input.FlatMask * wetness;
    if (puddle < 0.01f)
        return float4(0.0f, 0.0f, 0.0f, 0.0f);

    float t = g_vRainParams.z;
    float w1 = noise2D(input.WorldPos.xy * 0.035f + float2(t * 0.4f, t * 0.25f)) - 0.5f;
    float w2 = noise2D(input.WorldPos.xy * 0.065f - float2(t * 0.3f, t * 0.5f)) - 0.5f;
    float3 n = float3(w1 * 0.08f, w2 * 0.08f, 1.0f);

    float rippleRim = 0.0f;
    if (g_vRainParams.y > 0.05f && puddle > 0.05f)
    {
        float2 grid1 = input.WorldPos.xy * 0.017f;
        float2 cell1 = floor(grid1);
        float2 c1 = frac(grid1) - 0.5f;
        float ph1 = hash21(cell1) * 6.2831f;
        float d1 = length(c1);
        float r1 = sin(d1 * 38.0f - t * 14.0f + ph1) * smoothstep(0.45f, 0.04f, d1);

        float2 grid2 = input.WorldPos.xy * 0.023f + float2(0.37f, 0.61f);
        float2 cell2 = floor(grid2);
        float2 c2 = frac(grid2) - 0.5f;
        float ph2 = hash21(cell2 + 17.3f) * 6.2831f;
        float d2 = length(c2);
        float r2 = sin(d2 * 42.0f - t * 16.5f + ph2) * smoothstep(0.45f, 0.04f, d2);

        n.xy += c1 * r1 * 0.35f + c2 * r2 * 0.30f;
        rippleRim = saturate(abs(r1) + abs(r2));
    }
    n = normalize(n);

    float3 viewDir = normalize(g_vCamPos.xyz - input.WorldPos);
    float3 reflDir = reflect(-viewDir, n);
    float skyGrad = saturate(reflDir.z * 1.4f);
    float3 wetBase = float3(0.05f, 0.06f, 0.07f);
    float3 atmosRefl = lerp(g_vSkyCol.rgb, g_vZenithCol.rgb, skyGrad);
    float3 reflCol = lerp(wetBase * 1.6f, atmosRefl, 0.22f);

    float3 lightDir = normalize(-g_vSunDir.xyz);
    float fresnel = pow(1.0f - saturate(dot(n, viewDir)), 2.2f);
    float spec = pow(saturate(dot(reflDir, lightDir)), 48.0f) * (0.55f + 0.45f * rippleRim + 0.35f * fresnel);
    float3 specTint = lerp(float3(1.0f, 1.0f, 1.0f), g_vSunCol.rgb, 0.22f);

    float3 hdrCol = lerp(wetBase, reflCol, fresnel) + specTint * spec;
    float alpha = min(saturate(puddle * (0.18f + 0.14f * fresnel)), 0.32f);
    return float4(hdrCol, alpha);
}
)";

static const char* s_szTerrainReliefVS = R"(
float4x4 g_matWorldViewProj : register(c0);
float4x4 g_matWorld         : register(c4);

struct VS_INPUT
{
    float3 Position : POSITION0;
    float3 Normal   : NORMAL0;
};

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float3 WorldPos : TEXCOORD0;
    float  FlatMask : TEXCOORD1;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT o;
    float4 pos = float4(input.Position, 1.0f);
    o.Position = mul(pos, g_matWorldViewProj);
    o.WorldPos = mul(pos, g_matWorld).xyz;
    o.FlatMask = saturate((normalize(input.Normal).z - 0.55f) / 0.30f);
    return o;
}
)";

static const char* s_szTerrainReliefPS = R"(
float4 g_vLightDir : register(c0);
float4 g_vCamPos   : register(c1);

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float3 WorldPos : TEXCOORD0;
    float  FlatMask : TEXCOORD1;
};

float hash21(float2 p)
{
    p = frac(p * float2(127.1f, 311.7f));
    p += dot(p, p + 34.23f);
    return frac(p.x * p.y);
}

float noise2D(float2 p)
{
    float2 i = floor(p);
    float2 f = frac(p);
    f = f * f * (3.0f - 2.0f * f);
    return lerp(lerp(hash21(i), hash21(i + float2(1.0f, 0.0f)), f.x),
                lerp(hash21(i + float2(0.0f, 1.0f)), hash21(i + float2(1.0f, 1.0f)), f.x), f.y);
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    float dist = length(input.WorldPos.xy - g_vCamPos.xy);
    float distMask = saturate(1.0f - dist / 4000.0f) * input.FlatMask;
    float2 uv = input.WorldPos.xy * 0.035f;
    float d = 0.06f;
    float hL = noise2D(uv + float2(-d, 0.0f));
    float hR = noise2D(uv + float2( d, 0.0f));
    float hU = noise2D(uv + float2(0.0f, -d));
    float hD = noise2D(uv + float2(0.0f,  d));
    float3 n = normalize(float3((hL - hR) * 1.2f, (hU - hD) * 1.2f, 1.0f));
    float ndotl = saturate(dot(n, normalize(float3(g_vLightDir.xy, max(abs(g_vLightDir.z), 0.45f)))));
    float val = lerp(0.5f, lerp(0.44f, 0.56f, ndotl), distMask);
    return float4(val, val, val, 1.0f);
}
)";

static const char* s_szFlatShadowSlopeVS = R"(
float4x4 g_matWorldViewProj    : register(c0);
float4x4 g_matWorldShadowUV    : register(c4);
float4   g_vLightDir           : register(c8);
float4x4 g_matWorldFarShadowUV : register(c9);

struct VS_INPUT
{
    float3 Position : POSITION0;
    float3 Normal   : NORMAL0;
};

struct VS_OUTPUT
{
    float4 Position    : POSITION0;
    float2 ShadowUV    : TEXCOORD0;
    float  SlopeMask   : TEXCOORD1;
    float2 FarShadowUV : TEXCOORD2;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT o;
    float4 pos = float4(input.Position, 1.0f);
    o.Position = mul(pos, g_matWorldViewProj);
    o.ShadowUV = mul(pos, g_matWorldShadowUV).xy;
    o.FarShadowUV = mul(pos, g_matWorldFarShadowUV).xy;
    float3 n = normalize(input.Normal);
    float flatMask = saturate((n.z - 0.65f) / 0.20f);
    float ndotlMask = saturate((dot(n, normalize(g_vLightDir.xyz)) - 0.15f) / 0.25f);
    o.SlopeMask = flatMask * ndotlMask;
    return o;
}
)";

static const char* s_szFlatShadowSlopePS = R"(
sampler2D g_ShadowSampler    : register(s0);
sampler2D g_FarShadowSampler : register(s1);
float4    g_vAtmosTint       : register(c0);
float4    g_vCascadeParams   : register(c1); // x = hasFarCascade, y = quality (0,1,2), z = invShadowSize

struct VS_OUTPUT
{
    float4 Position    : POSITION0;
    float2 ShadowUV    : TEXCOORD0;
    float  SlopeMask   : TEXCOORD1;
    float2 FarShadowUV : TEXCOORD2;
};

float3 SampleShadowPCF(sampler2D samp, float2 uv, float texel, float quality)
{
    if (quality < 0.5f)
        return tex2D(samp, uv).rgb;
    if (quality < 1.5f)
    {
        float2 o = float2(texel * 0.75f, texel * 0.75f);
        float3 c = tex2D(samp, uv + float2(-o.x, -o.y)).rgb;
        c += tex2D(samp, uv + float2( o.x, -o.y)).rgb;
        c += tex2D(samp, uv + float2(-o.x,  o.y)).rgb;
        c += tex2D(samp, uv + float2( o.x,  o.y)).rgb;
        return c * 0.25f;
    }
    float3 sum = float3(0.0f, 0.0f, 0.0f);
    for (int y = -1; y <= 1; ++y)
    {
        for (int x = -1; x <= 1; ++x)
        {
            sum += tex2D(samp, uv + float2(x, y) * texel).rgb;
        }
    }
    return sum * (1.0f / 9.0f);
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    float qual = g_vCascadeParams.y;
    float texel = g_vCascadeParams.z;
    float3 nearShadow = SampleShadowPCF(g_ShadowSampler, input.ShadowUV, texel, qual);
    float3 shadowTex = nearShadow;
    if (g_vCascadeParams.x > 0.5f)
    {
        float3 farShadow = SampleShadowPCF(g_FarShadowSampler, input.FarShadowUV, texel, min(qual, 1.0f));
        float nearEdge = min(min(input.ShadowUV.x, 1.0f - input.ShadowUV.x), min(input.ShadowUV.y, 1.0f - input.ShadowUV.y));
        float nearWeight = saturate(nearEdge * 12.0f);
        shadowTex = lerp(farShadow, nearShadow, nearWeight);
    }
    float3 shadowCol = lerp(float3(1.0f, 1.0f, 1.0f), shadowTex, input.SlopeMask);
    return float4(shadowCol * g_vAtmosTint.rgb, 1.0f);
}
)";

static void EnsureFlatShadowSlopeShaders(LPDIRECT3DDEVICE9EX lpDev)
{
    if (s_bFlatShadowSlopeTried || !lpDev)
        return;
    s_bFlatShadowSlopeTried = true;

    LPD3DXBUFFER code = NULL, err = NULL;
    if (SUCCEEDED(D3DXCompileShader(s_szFlatShadowSlopeVS, (UINT)strlen(s_szFlatShadowSlopeVS), NULL, NULL, "vs_main", "vs_3_0", 0, &code, &err, NULL)))
    {
        lpDev->CreateVertexShader((const DWORD*)code->GetBufferPointer(), &s_lpFlatShadowSlopeVS);
        code->Release();
    }
    else if (err)
    {
        err->Release();
    }
    code = NULL; err = NULL;
    if (SUCCEEDED(D3DXCompileShader(s_szFlatShadowSlopePS, (UINT)strlen(s_szFlatShadowSlopePS), NULL, NULL, "ps_main", "ps_3_0", 0, &code, &err, NULL)))
    {
        lpDev->CreatePixelShader((const DWORD*)code->GetBufferPointer(), &s_lpFlatShadowSlopePS);
        code->Release();
    }
    else if (err)
    {
        err->Release();
    }
    code = NULL; err = NULL;
    if (SUCCEEDED(D3DXCompileShader(s_szPuddleVS, (UINT)strlen(s_szPuddleVS), NULL, NULL, "vs_main", "vs_3_0", 0, &code, &err, NULL)) && code != NULL)
    {
        lpDev->CreateVertexShader((const DWORD*)code->GetBufferPointer(), &s_lpPuddleVS);
        code->Release();
    }
    else if (err) { err->Release(); }
    code = NULL; err = NULL;
    if (SUCCEEDED(D3DXCompileShader(s_szPuddlePS, (UINT)strlen(s_szPuddlePS), NULL, NULL, "ps_main", "ps_3_0", 0, &code, &err, NULL)) && code != NULL)
    {
        lpDev->CreatePixelShader((const DWORD*)code->GetBufferPointer(), &s_lpPuddlePS);
        code->Release();
    }
    else if (err) { err->Release(); }
    code = NULL; err = NULL;
    if (SUCCEEDED(D3DXCompileShader(s_szTerrainReliefVS, (UINT)strlen(s_szTerrainReliefVS), NULL, NULL, "vs_main", "vs_3_0", 0, &code, &err, NULL)) && code != NULL)
    {
        lpDev->CreateVertexShader((const DWORD*)code->GetBufferPointer(), &s_lpTerrainReliefVS);
        code->Release();
    }
    else if (err) { err->Release(); }
    code = NULL; err = NULL;
    if (SUCCEEDED(D3DXCompileShader(s_szTerrainReliefPS, (UINT)strlen(s_szTerrainReliefPS), NULL, NULL, "ps_main", "ps_3_0", 0, &code, &err, NULL)) && code != NULL)
    {
        lpDev->CreatePixelShader((const DWORD*)code->GetBufferPointer(), &s_lpTerrainReliefPS);
        code->Release();
    }
    else if (err) { err->Release(); }
}

void CMapOutdoor::__RenderTerrain_RenderHardwareTransformPatch()
{
	STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
	STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

	DWORD dwFogColor;
	float fFogFarDistance;
	float fFogNearDistance;
	if (mc_pEnvironmentData)
	{
		dwFogColor = mc_pEnvironmentData->FogColor;
		fFogNearDistance = mc_pEnvironmentData->GetFogNearDistance();
		fFogFarDistance = mc_pEnvironmentData->GetFogFarDistance();
	}
	else
	{
		dwFogColor = 0xffffffff;
		fFogNearDistance = 5000.0f;
		fFogFarDistance = 10000.0f;
	}

	//////////////////////////////////////////////////////////////////////////
	// Render State & TextureStageState	

	STATEMANAGER.SaveTextureStageState(0, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
	STATEMANAGER.SaveTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
	STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXCOORDINDEX, D3DTSS_TCI_CAMERASPACEPOSITION);
	STATEMANAGER.SaveTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);

	STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHAREF, 0x00000000);
	STATEMANAGER.SaveRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);

	STATEMANAGER.SaveRenderState(D3DRS_TEXTUREFACTOR, dwFogColor);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
	STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

#ifdef WORLD_EDITOR
	if (GetAsyncKeyState(VK_CAPITAL))
	{
		CSpeedTreeWrapper::ms_bSelfShadowOn = false;
		STATEMANAGER.SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_GAUSSIANCUBIC);
		STATEMANAGER.SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_GAUSSIANCUBIC);
		STATEMANAGER.SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_GAUSSIANCUBIC);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_GAUSSIANCUBIC);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_GAUSSIANCUBIC);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_GAUSSIANCUBIC);
	}
	else
	{
		CSpeedTreeWrapper::ms_bSelfShadowOn = true;
		STATEMANAGER.SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
		STATEMANAGER.SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
		STATEMANAGER.SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
	}
#else
	CSpeedTreeWrapper::ms_bSelfShadowOn = true;
	STATEMANAGER.SetBestFiltering(0);
	STATEMANAGER.SetBestFiltering(1);
#endif

	m_matWorldForCommonUse._41 = 0.0f;
	m_matWorldForCommonUse._42 = 0.0f;
	STATEMANAGER.SetTransform(D3DTS_WORLD, &m_matWorldForCommonUse);

	STATEMANAGER.SaveTransform(D3DTS_TEXTURE0, &m_matWorldForCommonUse);
	STATEMANAGER.SaveTransform(D3DTS_TEXTURE1, &m_matWorldForCommonUse);

	// Render State & TextureStageState
	//////////////////////////////////////////////////////////////////////////

	STATEMANAGER.SetFVF(D3DFVF_XYZ | D3DFVF_NORMAL);

	m_iRenderedSplatNumSqSum = 0;
	m_iRenderedPatchNum = 0;
	m_iRenderedSplatNum = 0;
	m_RenderedTextureNumVector.clear();

	std::pair<float, long> fog_far(fFogFarDistance + 1600.0f, 0);
	std::pair<float, long> fog_near(fFogNearDistance - 3200.0f, 0);

	std::vector<std::pair<float, long> >::iterator far_it = std::upper_bound(m_PatchVector.begin(), m_PatchVector.end(), fog_far);
	std::vector<std::pair<float, long> >::iterator near_it = std::upper_bound(m_PatchVector.begin(), m_PatchVector.end(), fog_near);

	// NOTE: Word Editor 툴에서는 fog far보다 멀리있는 물체를 텍스쳐 없이 그리는 작업을 하지 않음
#ifdef WORLD_EDITOR
	near_it = m_PatchVector.begin();
	far_it = m_PatchVector.end();
#endif

	WORD wPrimitiveCount;
	D3DPRIMITIVETYPE ePrimitiveType;

	BYTE byCUrrentLODLevel = 0;

	float fLODLevel1Distance = __GetNoFogDistance();
	float fLODLevel2Distance = __GetFogDistance();

	SelectIndexBuffer(0, &wPrimitiveCount, &ePrimitiveType);

	DWORD dwFogEnable = STATEMANAGER.GetRenderState(D3DRS_FOGENABLE);
	std::vector<std::pair<float, long> >::iterator it = m_PatchVector.begin();

	// NOTE: 맵툴에서는 view ~ fog near 사이의 지형을 fog disabled 상태로 그리는 작업을 하지 않음.
#ifndef WORLD_EDITOR
	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, FALSE);

	for (; it != near_it; ++it)
	{
		if (byCUrrentLODLevel == 0 && fLODLevel1Distance <= it->first)
		{
			byCUrrentLODLevel = 1;
			SelectIndexBuffer(1, &wPrimitiveCount, &ePrimitiveType);
		}
		else if (byCUrrentLODLevel == 1 && fLODLevel2Distance <= it->first)
		{
			byCUrrentLODLevel = 2;
			SelectIndexBuffer(2, &wPrimitiveCount, &ePrimitiveType);
		}

		__HardwareTransformPatch_RenderPatchSplat(it->second, wPrimitiveCount, ePrimitiveType);
		if (m_iRenderedSplatNum >= m_iSplatLimit)
			break;

		if (m_bDrawWireFrame)
			DrawWireFrame(it->second, wPrimitiveCount, ePrimitiveType);
	}
#endif

	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, dwFogEnable);

	if (m_iRenderedSplatNum < m_iSplatLimit)
	{
		for (it = near_it; it != far_it; ++it)
		{
			if (byCUrrentLODLevel == 0 && fLODLevel1Distance <= it->first)
			{
				byCUrrentLODLevel = 1;
				SelectIndexBuffer(1, &wPrimitiveCount, &ePrimitiveType);
			}
			else if (byCUrrentLODLevel == 1 && fLODLevel2Distance <= it->first)
			{
				byCUrrentLODLevel = 2;
				SelectIndexBuffer(2, &wPrimitiveCount, &ePrimitiveType);
			}

			__HardwareTransformPatch_RenderPatchSplat(it->second, wPrimitiveCount, ePrimitiveType);

			if (m_iRenderedSplatNum >= m_iSplatLimit)
				break;

			if (m_bDrawWireFrame)
				DrawWireFrame(it->second, wPrimitiveCount, ePrimitiveType);
		}
	}

	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, FALSE);
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);

	STATEMANAGER.SetTexture(0, NULL);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, FALSE);

	STATEMANAGER.SetTexture(1, NULL);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, FALSE);

	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TFACTOR);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

	if (m_iRenderedSplatNum < m_iSplatLimit)
	{
		for (it = far_it; it != m_PatchVector.end(); ++it)
		{
			if (byCUrrentLODLevel == 0 && fLODLevel1Distance <= it->first)
			{
				byCUrrentLODLevel = 1;
				SelectIndexBuffer(1, &wPrimitiveCount, &ePrimitiveType);
			}
			else if (byCUrrentLODLevel == 1 && fLODLevel2Distance <= it->first)
			{
				byCUrrentLODLevel = 2;
				SelectIndexBuffer(2, &wPrimitiveCount, &ePrimitiveType);
			}

			__HardwareTransformPatch_RenderPatchNone(it->second, wPrimitiveCount, ePrimitiveType);

			if (m_iRenderedSplatNum >= m_iSplatLimit)
				break;

			if (m_bDrawWireFrame)
				DrawWireFrame(it->second, wPrimitiveCount, ePrimitiveType);
		}
	}

	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);

	STATEMANAGER.SetRenderState(D3DRS_FOGENABLE, dwFogEnable);
	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, TRUE);

	std::sort(m_RenderedTextureNumVector.begin(), m_RenderedTextureNumVector.end());

	//////////////////////////////////////////////////////////////////////////
	// Render State & TextureStageState

	STATEMANAGER.RestoreRenderState(D3DRS_TEXTUREFACTOR);

	STATEMANAGER.RestoreTransform(D3DTS_TEXTURE0);
	STATEMANAGER.RestoreTransform(D3DTS_TEXTURE1);

	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_TEXCOORDINDEX);
	STATEMANAGER.RestoreTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS);
	STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXCOORDINDEX);
	STATEMANAGER.RestoreTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS);

	STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHATESTENABLE);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHAREF);
	STATEMANAGER.RestoreRenderState(D3DRS_ALPHAFUNC);

	// Render State & TextureStageState
	//////////////////////////////////////////////////////////////////////////
}

void CMapOutdoor::__HardwareTransformPatch_RenderPatchSplat(long patchnum, WORD wPrimitiveCount, D3DPRIMITIVETYPE ePrimitiveType)
{
	assert(NULL != m_pTerrainPatchProxyList && "__HardwareTransformPatch_RenderPatchSplat");
	CTerrainPatchProxy* pTerrainPatchProxy = &m_pTerrainPatchProxyList[patchnum];

	if (!pTerrainPatchProxy->isUsed())
		return;

	long sPatchNum = pTerrainPatchProxy->GetPatchNum();
	if (sPatchNum < 0)
		return;

	BYTE ucTerrainNum = pTerrainPatchProxy->GetTerrainNum();
	if (0xFF == ucTerrainNum)
		return;

	CTerrain* pTerrain;
	if (!GetTerrainPointer(ucTerrainNum, &pTerrain))
		return;

	DWORD dwFogColor;
	if (mc_pEnvironmentData)
		dwFogColor = mc_pEnvironmentData->FogColor;
	else
		dwFogColor = 0xffffffff;

	WORD wCoordX, wCoordY;
	pTerrain->GetCoordinate(&wCoordX, &wCoordY);

	TTerrainSplatPatch& rTerrainSplatPatch = pTerrain->GetTerrainSplatPatch();

	D3DXMATRIX matTexTransform, matSplatAlphaTexTransform, matSplatColorTexTransform;
	m_matWorldForCommonUse._41 = -(float)(wCoordX * CTerrainImpl::TERRAIN_XSIZE);
	m_matWorldForCommonUse._42 = (float)(wCoordY * CTerrainImpl::TERRAIN_YSIZE);
	D3DXMatrixMultiply(&matTexTransform, &m_matViewInverse, &m_matWorldForCommonUse);
	D3DXMatrixMultiply(&matSplatAlphaTexTransform, &matTexTransform, &m_matSplatAlpha);
	STATEMANAGER.SetTransform(D3DTS_TEXTURE1, &matSplatAlphaTexTransform);

	D3DXMATRIX matTiling;
	D3DXMatrixScaling(&matTiling, 1.0f / 640.0f, -1.0f / 640.0f, 0.0f);
	matTiling._41 = 0.0f;
	matTiling._42 = 0.0f;

	D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &matTiling);
	STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);

	CGraphicVertexBuffer* pkVB = pTerrainPatchProxy->HardwareTransformPatch_GetVertexBufferPtr();
	if (!pkVB)
		return;

	STATEMANAGER.SetStreamSource(0, pkVB->GetD3DVertexBuffer(), m_iPatchTerrainVertexSize);

	STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);

	int iPrevRenderedSplatNum = m_iRenderedSplatNum;

#ifdef WORLD_EDITOR
	int nRenderTextureCount = 0;

	//if (!m_bShowEntirePatchTextureCount && !(GetAsyncKeyState(VK_LCONTROL) & 0x8000) )
	if (1)
	{
		for (DWORD j = 1; j < pTerrain->GetNumTextures(); ++j)
		{
			TTerainSplat& rSplat = rTerrainSplatPatch.Splats[j];

			if (!rSplat.Active)
				continue;

			if (rTerrainSplatPatch.PatchTileCount[sPatchNum][j] == 0)
				continue;

			++nRenderTextureCount;
		}

		DWORD dwTextureFactor = STATEMANAGER.GetRenderState(D3DRS_TEXTUREFACTOR);

		int TextureCountThreshold = 8;
		DWORD dwTFactor = 0xFFFFFFFF;

		if (GetAsyncKeyState(VK_LSHIFT) & 0x8000)
		{
			if (GetAsyncKeyState(VK_1) & 0x8000)
			{
				TextureCountThreshold = 2;
				dwTFactor = 0xFF0000FF;
			}
			else if (GetAsyncKeyState(VK_2) & 0x8000)
			{
				TextureCountThreshold = 3;
				dwTFactor = 0xFF00FF00;
			}
			else if (GetAsyncKeyState(VK_3) & 0x8000)
			{
				TextureCountThreshold = 4;
				dwTFactor = 0xFF00FFFF;
			}
			else if (GetAsyncKeyState(VK_4) & 0x8000)
			{
				TextureCountThreshold = 5;
				dwTFactor = 0xFFFF0000;
			}
			else if (GetAsyncKeyState(VK_5) & 0x8000)
			{
				TextureCountThreshold = 6;
				dwTFactor = 0xFFFFFF00;
			}
			else if (GetAsyncKeyState(VK_6) & 0x8000)
			{
				TextureCountThreshold = 7;
				dwTFactor = 0xFFFF00ff;
			}
		}

		if (nRenderTextureCount >= TextureCountThreshold)
		{
			STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, dwTFactor);
			STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TFACTOR);
			STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
			STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
			STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, dwTextureFactor);
			STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
			STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
		}
		else
		{
			// 0
			if (0 < rTerrainSplatPatch.PatchTileCount[sPatchNum][0])
			{
				DWORD dwTextureFactorFor0Texture = STATEMANAGER.GetRenderState(D3DRS_TEXTUREFACTOR);
				STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, 0xFF88FF88);
				STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TFACTOR);
				STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
				STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, dwTextureFactorFor0Texture);
				STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
				STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
			}

			for (DWORD j = 1; j < pTerrain->GetNumTextures(); ++j)
			{
				TTerainSplat& rSplat = rTerrainSplatPatch.Splats[j];

				if (!rSplat.Active)
					continue;

				DWORD dwTextureCount = rTerrainSplatPatch.PatchTileCount[sPatchNum][j];
				if (dwTextureCount == 0)
					continue;

				DWORD dwTextureFactorForTextureBalance = 0xFFFFFFFF;

				if (!(GetAsyncKeyState(VK_LSHIFT) & 0x8000))
				{
					const TTerrainTexture& rTexture = m_TextureSet.GetTexture(j);

					D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &rTexture.m_matTransform);
					STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);

					STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
					STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
					STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
				}
				else
				{
					if (dwTextureCount < 71)
					{
						dwTextureFactorForTextureBalance = STATEMANAGER.GetRenderState(D3DRS_TEXTUREFACTOR);
						if (dwTextureCount < 51)
							STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, 0xFFFF0000);
						else
							STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, 0xFF0000FF);
						STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TFACTOR);
						STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
						STATEMANAGER.SetTexture(0, NULL);
					}
					else
					{
						const TTerrainTexture& rTexture = m_TextureSet.GetTexture(j);

						D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &rTexture.m_matTransform);
						STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);
						STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
					}

					STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
					STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
					if (dwTextureCount < 71)
					{
						STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, dwTextureFactorForTextureBalance);
						STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
						STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
					}
				}

				std::vector<int>::iterator aIterator = std::find(m_RenderedTextureNumVector.begin(), m_RenderedTextureNumVector.end(), (int)j);
				if (aIterator == m_RenderedTextureNumVector.end())
					m_RenderedTextureNumVector.push_back(j);
				++m_iRenderedSplatNum;
				if (m_iRenderedSplatNum >= m_iSplatLimit)
					break;
			}
		}
	}
	else
	{
		int TextureCountThreshold = 6;
		DWORD dwTFactor = 0xFFFF00FF;

		if (GetAsyncKeyState(VK_LSHIFT) & 0x8000)
		{
			if (GetAsyncKeyState(VK_1) & 0x8000)
			{
				TextureCountThreshold = 1;
				dwTFactor = 0xFF0000FF;
			}
			else if (GetAsyncKeyState(VK_2) & 0x8000)
			{
				TextureCountThreshold = 2;
				dwTFactor = 0xFF00FF00;
			}
			else if (GetAsyncKeyState(VK_3) & 0x8000)
			{
				TextureCountThreshold = 3;
				dwTFactor = 0xFF00FFFF;
			}
			else if (GetAsyncKeyState(VK_4) & 0x8000)
			{
				TextureCountThreshold = 4;
				dwTFactor = 0xFFFF0000;
			}
			else if (GetAsyncKeyState(VK_5) & 0x8000)
			{
				TextureCountThreshold = 5;
				dwTFactor = 0xFFFFFF00;
			}
		}

		for (DWORD j = 1; j < pTerrain->GetNumTextures(); ++j)
		{
			TTerainSplat& rSplat = rTerrainSplatPatch.Splats[j];

			if (!rSplat.Active)
				continue;

			if (rTerrainSplatPatch.PatchTileCount[sPatchNum][j] == 0)
				continue;

			DWORD dwTextureFactor;

			if (nRenderTextureCount >= TextureCountThreshold)
			{
				dwTextureFactor = STATEMANAGER.GetRenderState(D3DRS_TEXTUREFACTOR);
				STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, dwTFactor);
				STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TFACTOR);
				STATEMANAGER.SaveTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
				STATEMANAGER.SetTexture(0, NULL);
			}
			else
			{
				const TTerrainTexture& rTexture = m_TextureSet.GetTexture(j);

				D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &rTexture.m_matTransform);
				STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);
				STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
			}

			STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
			STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);

			if (nRenderTextureCount >= TextureCountThreshold)
			{
				STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, dwTextureFactor);
				STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLORARG1);
				STATEMANAGER.RestoreTextureStageState(0, D3DTSS_COLOROP);
			}

			++nRenderTextureCount;

			std::vector<int>::iterator aIterator = std::find(m_RenderedTextureNumVector.begin(), m_RenderedTextureNumVector.end(), (int)j);
			if (aIterator == m_RenderedTextureNumVector.end())
				m_RenderedTextureNumVector.push_back(j);
			++m_iRenderedSplatNum;
			if (m_iRenderedSplatNum >= m_iSplatLimit)
				break;
		}
	}
#else
#if defined(ENABLE_ENVIRONMENT_EFFECT_OPTION)
	if (CPythonSystem::instance().GetSnowTextureModeOption() && CPythonBackground::instance().IsXMasShowEvent() != 0 && CPythonBackground::instance().IsBoomMap())
	{
		bool isFirst = true;
		for (DWORD j = 1; j < pTerrain->GetNumSnowTextures(); ++j)
		{
			TTerainSplat& rSplat = rTerrainSplatPatch.Splats[j];

			if (!rSplat.Active)
				continue;

			if (rTerrainSplatPatch.PatchTileCount[sPatchNum][j] == 0)
				continue;

			const TTerrainTexture& rTexture = m_SnowTextureSet.GetTexture(j);

			D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &rTexture.m_matTransform);
			STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			if (isFirst)
			{
				STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
				STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
				STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
				STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
				isFirst = false;
			}
			else
			{
				STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
				STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
			}

			std::vector<int>::iterator aIterator = std::find(m_RenderedTextureNumVector.begin(), m_RenderedTextureNumVector.end(), (int)j);
			if (aIterator == m_RenderedTextureNumVector.end())
				m_RenderedTextureNumVector.push_back(j);
			++m_iRenderedSplatNum;
			if (m_iRenderedSplatNum >= m_iSplatLimit)
				break;
		}
	}
	else
	{
		bool isFirst = true;
		for (DWORD j = 1; j < pTerrain->GetNumTextures(); ++j)
		{
			TTerainSplat& rSplat = rTerrainSplatPatch.Splats[j];

			if (!rSplat.Active)
				continue;

			if (rTerrainSplatPatch.PatchTileCount[sPatchNum][j] == 0)
				continue;

			const TTerrainTexture& rTexture = m_TextureSet.GetTexture(j);

			D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &rTexture.m_matTransform);
			STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			if (isFirst)
			{
				STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
				STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
				STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
				STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
				isFirst = false;
			}
			else
			{
				STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
				STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
			}

			std::vector<int>::iterator aIterator = std::find(m_RenderedTextureNumVector.begin(), m_RenderedTextureNumVector.end(), (int)j);
			if (aIterator == m_RenderedTextureNumVector.end())
				m_RenderedTextureNumVector.push_back(j);
			++m_iRenderedSplatNum;
			if (m_iRenderedSplatNum >= m_iSplatLimit)
				break;
		}
	}
#else
	bool isFirst = true;
	for (DWORD j = 1; j < pTerrain->GetNumTextures(); ++j)
	{
		TTerainSplat& rSplat = rTerrainSplatPatch.Splats[j];

		if (!rSplat.Active)
			continue;

		if (rTerrainSplatPatch.PatchTileCount[sPatchNum][j] == 0)
			continue;

		const TTerrainTexture& rTexture = m_TextureSet.GetTexture(j);

		D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &rTexture.m_matTransform);
		STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
		STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
		STATEMANAGER.SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
		if (isFirst)
		{
			STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
			STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
			STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
			STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
			isFirst = false;
		}
		else
		{
			STATEMANAGER.SetTexture(0, rTexture.pd3dTexture);
			STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
			STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
		}

		std::vector<int>::iterator aIterator = std::find(m_RenderedTextureNumVector.begin(), m_RenderedTextureNumVector.end(), (int)j);
		if (aIterator == m_RenderedTextureNumVector.end())
			m_RenderedTextureNumVector.push_back(j);
		++m_iRenderedSplatNum;
		if (m_iRenderedSplatNum >= m_iSplatLimit)
			break;
	}
#endif

	/*
		if (GetAsyncKeyState(VK_CAPITAL) & 0x8000)
		{
			TTerainSplat & rSplat = rTerrainSplatPatch.Splats[200];

			if (rSplat.Active)
			{
				const TTerrainTexture & rTexture = m_TextureSet.GetTexture(1);

				D3DXMatrixMultiply(&matSplatColorTexTransform, &m_matViewInverse, &rTexture.m_matTransform);
				STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matSplatColorTexTransform);

				STATEMANAGER.SetTexture(0, NULL);
				STATEMANAGER.SetTexture(1, rSplat.pd3dTexture);
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
			}
		}
	*/
#endif // END_IFDEF_WORLD_EDITOR

	if (m_bDrawShadow)
	{
		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, TRUE);

		STATEMANAGER.SetRenderState(D3DRS_FOGCOLOR, 0xFFFFFFFF);
		STATEMANAGER.SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
		STATEMANAGER.SetRenderState(D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);

		if (m_bDrawChrShadow)
		{
			EnsureFlatShadowSlopeShaders(ms_lpd3dDevice);
			STATEMANAGER.SetTexture(0, m_lpCharacterShadowMapTexture[0]);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_BORDER);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_BORDER);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_BORDERCOLOR, 0xFFFFFFFF);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
			if (m_lpCharacterShadowMapTexture[1])
			{
				STATEMANAGER.SetTexture(1, m_lpCharacterShadowMapTexture[1]);
				STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_BORDER);
				STATEMANAGER.SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_BORDER);
				STATEMANAGER.SetSamplerState(1, D3DSAMP_BORDERCOLOR, 0xFFFFFFFF);
				STATEMANAGER.SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
				STATEMANAGER.SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
				STATEMANAGER.SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
			}
			else
			{
				STATEMANAGER.SetTexture(1, NULL);
			}

			const D3DXCOLOR& kAtmosTint = STATEMANAGER.GetAtmosphereLightTint();
			const float fWetDark = 1.0f - 0.22f * m_fWetness;
			if (s_lpFlatShadowSlopeVS && s_lpFlatShadowSlopePS)
			{
				D3DXMATRIX matWorld, matWVP, matWorldShadowUV, matWorldFarShadowUV;
				STATEMANAGER.GetTransform(D3DTS_WORLD, &matWorld);
				D3DXMatrixMultiply(&matWVP, &matWorld, &ms_matView);
				D3DXMatrixMultiply(&matWVP, &matWVP, &ms_matProj);
				D3DXMatrixTranspose(&matWVP, &matWVP);

				D3DXMatrixMultiply(&matWorldShadowUV, &matWorld, &m_matLightView);
				D3DXMatrixMultiply(&matWorldShadowUV, &matWorldShadowUV, &m_matDynamicShadowScale);
				D3DXMatrixTranspose(&matWorldShadowUV, &matWorldShadowUV);

				if (m_lpCharacterShadowMapTexture[1])
				{
					D3DXMatrixMultiply(&matWorldFarShadowUV, &matWorld, &m_matLightViewFar);
					D3DXMatrixMultiply(&matWorldFarShadowUV, &matWorldFarShadowUV, &m_matDynamicShadowScaleFar);
					D3DXMatrixTranspose(&matWorldFarShadowUV, &matWorldFarShadowUV);
				}
				else
				{
					matWorldFarShadowUV = matWorldShadowUV;
				}

				const D3DXVECTOR3& vSun = STATEMANAGER.GetSunDirection();
				const float vfLightDir[4] = { -vSun.x, -vSun.y, -vSun.z, 0.0f };
				const float vfTint[4] = { kAtmosTint.r * fWetDark, kAtmosTint.g * fWetDark, kAtmosTint.b * fWetDark, 1.0f };
				const float fInvSize = 1.0f / (float)(m_wShadowMapSize >= 1024 ? m_wShadowMapSize : 4096);
				const float vfCascade[4] = { m_lpCharacterShadowMapTexture[1] ? 1.0f : 0.0f, (float)m_iShadowQualityLevel, fInvSize, 0.0f };

				STATEMANAGER.SetVertexShader(s_lpFlatShadowSlopeVS);
				STATEMANAGER.SetPixelShader(s_lpFlatShadowSlopePS);
				STATEMANAGER.SetVertexShaderConstant(0, (const float*)&matWVP, 4);
				STATEMANAGER.SetVertexShaderConstant(4, (const float*)&matWorldShadowUV, 4);
				STATEMANAGER.SetVertexShaderConstant(8, vfLightDir, 1);
				STATEMANAGER.SetVertexShaderConstant(9, (const float*)&matWorldFarShadowUV, 4);
				STATEMANAGER.SetPixelShaderConstant(0, vfTint, 1);
				STATEMANAGER.SetPixelShaderConstant(1, vfCascade, 1);

				ms_faceCount += wPrimitiveCount;
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
				++m_iRenderedSplatNum;

				STATEMANAGER.SetVertexShader(NULL);
				STATEMANAGER.SetPixelShader(NULL);
			}
			else
			{
				STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &m_matDynamicShadow);
				STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
				STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
				STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
				D3DXCOLOR kWetTint(kAtmosTint.r * fWetDark, kAtmosTint.g * fWetDark, kAtmosTint.b * fWetDark, 1.0f);
				const bool bApplyAtmosTint = (kWetTint.r < 0.99f || kWetTint.g < 0.99f || kWetTint.b < 0.99f);
				if (bApplyAtmosTint)
				{
					STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, (DWORD)kWetTint);
					STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
					STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
				}
				STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
				ms_faceCount += wPrimitiveCount;
				STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
				++m_iRenderedSplatNum;
				if (bApplyAtmosTint)
					STATEMANAGER.SetRenderState(D3DRS_TEXTUREFACTOR, dwFogColor);
			}
		}
		else
		{
			D3DXMATRIX matShadowTexTransform;
			D3DXMatrixMultiply(&matShadowTexTransform, &matTexTransform, &m_matStaticShadow);

			STATEMANAGER.SetTransform(D3DTS_TEXTURE0, &matShadowTexTransform);
			STATEMANAGER.SetTexture(0, pTerrain->GetShadowTexture());

			STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
			STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
			STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
			STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
			STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
			STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
			STATEMANAGER.SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);

			STATEMANAGER.SetTexture(1, NULL);

			ms_faceCount += wPrimitiveCount;
			STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
			++m_iRenderedSplatNum;
		}

		if (m_bDrawChrShadow)
		{
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_CURRENT);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
			STATEMANAGER.SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		}

		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_CURRENT);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
		STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
		STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
		STATEMANAGER.SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);

		STATEMANAGER.SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
		STATEMANAGER.SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
		STATEMANAGER.SetRenderState(D3DRS_FOGCOLOR, dwFogColor);

		STATEMANAGER.SetRenderState(D3DRS_LIGHTING, FALSE);
	}

	{
		EnsureFlatShadowSlopeShaders(ms_lpd3dDevice);
		if (s_lpTerrainReliefVS && s_lpTerrainReliefPS)
		{
			D3DXMATRIX matWorld, matWVP;
			STATEMANAGER.GetTransform(D3DTS_WORLD, &matWorld);
			D3DXMatrixMultiply(&matWVP, &matWorld, &ms_matView);
			D3DXMatrixMultiply(&matWVP, &matWVP, &ms_matProj);
			D3DXMatrixTranspose(&matWVP, &matWVP);
			D3DXMatrixTranspose(&matWorld, &matWorld);

			const D3DXVECTOR3& vSun = STATEMANAGER.GetSunDirection();
			const float vfLight[4] = { -vSun.x, -vSun.y, -vSun.z, 0.0f };
			const float vfCam[4] = { m_matViewInverse._41, m_matViewInverse._42, m_matViewInverse._43, 1.0f };

			STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
			STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
			STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_SRCCOLOR);
			STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);

			STATEMANAGER.SetVertexShader(s_lpTerrainReliefVS);
			STATEMANAGER.SetPixelShader(s_lpTerrainReliefPS);
			STATEMANAGER.SetVertexShaderConstant(0, (const float*)&matWVP, 4);
			STATEMANAGER.SetVertexShaderConstant(4, (const float*)&matWorld, 4);
			STATEMANAGER.SetPixelShaderConstant(0, vfLight, 1);
			STATEMANAGER.SetPixelShaderConstant(1, vfCam, 1);

			ms_faceCount += wPrimitiveCount;
			STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);

			STATEMANAGER.SetVertexShader(NULL);
			STATEMANAGER.SetPixelShader(NULL);
			STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
			STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
			STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
			STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
		}
	}

	if (m_fWetness > 0.01f)
	{
		EnsureFlatShadowSlopeShaders(ms_lpd3dDevice);
		if (s_lpPuddleVS && s_lpPuddlePS)
		{
			D3DXMATRIX matWorld, matWVP;
			STATEMANAGER.GetTransform(D3DTS_WORLD, &matWorld);
			D3DXMatrixMultiply(&matWVP, &matWorld, &ms_matView);
			D3DXMatrixMultiply(&matWVP, &matWVP, &ms_matProj);
			D3DXMatrixTranspose(&matWVP, &matWVP);
			D3DXMatrixTranspose(&matWorld, &matWorld);

			D3DXVECTOR3 v3SunDir;
			D3DXCOLOR kSunCol, kZenithCol, kHorizonCol, kFogCol;
			float fStars = 0.0f;
			GetActiveAtmosphere(v3SunDir, kSunCol, kZenithCol, kHorizonCol, kFogCol, fStars);

			STATEMANAGER.SaveRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
			STATEMANAGER.SaveRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			STATEMANAGER.SaveRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
			STATEMANAGER.SaveRenderState(D3DRS_ZWRITEENABLE, FALSE);

			STATEMANAGER.SetVertexShader(s_lpPuddleVS);
			STATEMANAGER.SetPixelShader(s_lpPuddlePS);
			STATEMANAGER.SetVertexShaderConstant(0, (const float*)&matWVP, 4);
			STATEMANAGER.SetVertexShaderConstant(4, (const float*)&matWorld, 4);

			const float vfCam[4] = { m_matViewInverse._41, m_matViewInverse._42, m_matViewInverse._43, 1.0f };
			const float vfRain[4] = { m_fWetness, m_bRainMode ? 1.0f : 0.0f, (float)ELTimer_GetMSec() * 0.001f, 0.0f };
			const float vfSky[4] = { kHorizonCol.r, kHorizonCol.g, kHorizonCol.b, 1.0f };
			const float vfZen[4] = { kZenithCol.r, kZenithCol.g, kZenithCol.b, 1.0f };
			const float vfSunD[4] = { v3SunDir.x, v3SunDir.y, v3SunDir.z, 0.0f };
			const float vfSunC[4] = { kSunCol.r, kSunCol.g, kSunCol.b, 1.0f };
			STATEMANAGER.SetPixelShaderConstant(0, vfCam, 1);
			STATEMANAGER.SetPixelShaderConstant(1, vfRain, 1);
			STATEMANAGER.SetPixelShaderConstant(2, vfSky, 1);
			STATEMANAGER.SetPixelShaderConstant(3, vfZen, 1);
			STATEMANAGER.SetPixelShaderConstant(4, vfSunD, 1);
			STATEMANAGER.SetPixelShaderConstant(5, vfSunC, 1);

			ms_faceCount += wPrimitiveCount;
			STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);

			STATEMANAGER.SetVertexShader(NULL);
			STATEMANAGER.SetPixelShader(NULL);
			STATEMANAGER.RestoreRenderState(D3DRS_ZWRITEENABLE);
			STATEMANAGER.RestoreRenderState(D3DRS_DESTBLEND);
			STATEMANAGER.RestoreRenderState(D3DRS_SRCBLEND);
			STATEMANAGER.RestoreRenderState(D3DRS_ALPHABLENDENABLE);
		}
	}
	++m_iRenderedPatchNum;

	int iCurRenderedSplatNum = m_iRenderedSplatNum - iPrevRenderedSplatNum;

	m_iRenderedSplatNumSqSum += iCurRenderedSplatNum * iCurRenderedSplatNum;
}

void CMapOutdoor::__HardwareTransformPatch_RenderPatchNone(long patchnum, WORD wPrimitiveCount, D3DPRIMITIVETYPE ePrimitiveType)
{
	assert(NULL != m_pTerrainPatchProxyList && "__HardwareTransformPatch_RenderPatchNone");
	CTerrainPatchProxy* pTerrainPatchProxy = &m_pTerrainPatchProxyList[patchnum];

	if (!pTerrainPatchProxy->isUsed())
		return;

	CGraphicVertexBuffer* pkVB = pTerrainPatchProxy->HardwareTransformPatch_GetVertexBufferPtr();
	if (!pkVB)
		return;

	STATEMANAGER.SetStreamSource(0, pkVB->GetD3DVertexBuffer(), m_iPatchTerrainVertexSize);
	STATEMANAGER.DrawIndexedPrimitive(ePrimitiveType, 0, m_iPatchTerrainVertexCount, 0, wPrimitiveCount);
}
