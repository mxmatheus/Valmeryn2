// DirectX 9Ex Terrain Shadow Receiver Shader (SM 3.0)
// Multiplicative shadow pass with 3x3 PCF over 2048x2048 R32F depth map

float4x4 g_matWorldViewProj      : register(c0);
float4x4 g_matWorldViewProjLight : register(c4);
float4x4 g_matStaticShadowTex    : register(c8);

// PS constants
float4 g_vShadowParams : register(c0); // x = 1/W, y = 1/H, z = depthBias, w = shadowDarkness (e.g. 0.55)
float4 g_vShadowFlags  : register(c1); // x = useStaticShadow, y = useDynamicShadow

sampler2D g_StaticShadowSampler  : register(s0);
sampler2D g_DynamicShadowSampler : register(s1);

struct VS_INPUT
{
    float3 Position : POSITION0;
};

struct VS_OUTPUT
{
    float4 Position     : POSITION0;
    float4 LightPos     : TEXCOORD0;
    float2 StaticTexUV  : TEXCOORD1;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT output;
    float4 worldPos = float4(input.Position, 1.0f);

    output.Position = mul(worldPos, g_matWorldViewProj);
    output.LightPos = mul(worldPos, g_matWorldViewProjLight);

    float4 staticUV = mul(worldPos, g_matStaticShadowTex);
    output.StaticTexUV = staticUV.xy;

    return output;
}

float SamplePCF3x3(float2 uv, float currentDepth, float2 texelSize, float bias)
{
    float shadow = 0.0f;
    [unroll]
    for (int y = -1; y <= 1; ++y)
    {
        [unroll]
        for (int x = -1; x <= 1; ++x)
        {
            float2 sampleUV = uv + float2(x, y) * texelSize;
            float mapDepth = tex2D(g_DynamicShadowSampler, sampleUV).r;
            shadow += (currentDepth - bias > mapDepth) ? 0.0f : 1.0f;
        }
    }
    return shadow / 9.0f;
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    float3 finalColor = float3(1.0f, 1.0f, 1.0f);

    if (g_vShadowFlags.x > 0.5f)
    {
        float3 staticCol = tex2D(g_StaticShadowSampler, input.StaticTexUV).rgb;
        finalColor *= staticCol;
    }

    if (g_vShadowFlags.y > 0.5f)
    {
        float2 projUV;
        projUV.x = (input.LightPos.x / input.LightPos.w) * 0.5f + 0.5f;
        projUV.y = (-input.LightPos.y / input.LightPos.w) * 0.5f + 0.5f;
        float currentDepth = input.LightPos.z / input.LightPos.w;

        if (projUV.x >= 0.0f && projUV.x <= 1.0f &&
            projUV.y >= 0.0f && projUV.y <= 1.0f &&
            currentDepth >= 0.0f && currentDepth <= 1.0f)
        {
            float pcf = SamplePCF3x3(projUV, currentDepth, g_vShadowParams.xy, g_vShadowParams.z);

            // Smooth edge fade near shadow frustum boundary
            float2 edgeDist = min(projUV, 1.0f - projUV);
            float edgeFactor = saturate(min(edgeDist.x, edgeDist.y) * 12.0f);

            float shadowFactor = lerp(g_vShadowParams.w, 1.0f, pcf);
            shadowFactor = lerp(1.0f, shadowFactor, edgeFactor);

            finalColor *= shadowFactor;
        }
    }

    return float4(finalColor, 1.0f);
}
