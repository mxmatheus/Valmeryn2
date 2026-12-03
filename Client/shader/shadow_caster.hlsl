// DirectX 9Ex Shadow Caster Shader (SM 3.0)
// Renders depth (z / w) into 2048x2048 R32F shadow map

float4x4 g_matWorldViewProjLight : register(c0);
float4   g_vAlphaTestParams      : register(c0); // PS: x = enable (>0.5), y = alphaRef, z = 0, w = 0

sampler2D g_DiffuseSampler : register(s0);

struct VS_INPUT
{
    float3 Position : POSITION0;
    float2 TexCoord : TEXCOORD0;
};

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float2 DepthZW  : TEXCOORD0;
    float2 TexCoord : TEXCOORD1;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT output;
    float4 pos = mul(float4(input.Position, 1.0f), g_matWorldViewProjLight);
    output.Position = pos;
    output.DepthZW  = float2(pos.z, pos.w);
    output.TexCoord = input.TexCoord;
    return output;
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    if (g_vAlphaTestParams.x > 0.5f)
    {
        float alpha = tex2D(g_DiffuseSampler, input.TexCoord).a;
        clip(alpha - g_vAlphaTestParams.y);
    }

    float depth = input.DepthZW.x / max(input.DepthZW.y, 0.0001f);
    return float4(depth, depth, depth, 1.0f);
}

struct PS_SPEEDTREE_INPUT
{
    float2 TexCoord : TEXCOORD0;
    float2 ShadowUV : TEXCOORD1;
    float4 ClipPos  : TEXCOORD2;
};

float4 ps_speedtree(PS_SPEEDTREE_INPUT input) : COLOR0
{
    if (g_vAlphaTestParams.x > 0.5f)
    {
        float alpha = tex2D(g_DiffuseSampler, input.TexCoord).a;
        clip(alpha - g_vAlphaTestParams.y);
    }

    float depth = input.ClipPos.z / max(input.ClipPos.w, 0.0001f);
    return float4(depth, depth, depth, 1.0f);
}
