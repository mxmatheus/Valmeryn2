// DirectX 9Ex Modern Water Shader (SM 3.0)
// Rich deep blue-turquoise water, vivid caustics/ripples, strong Fresnel & sun glint, shore foam

float4x4 g_matWorldViewProj : register(c0);
float4x4 g_matWorld         : register(c4);
float4   g_vFogParams       : register(c8); // x = timeSec, y = fogNear, z = fogFar, w = 1/(fogFar-fogNear)

// PS constants
float4 g_vCameraPos : register(c0); // xyz = camera eye, w = timeSec
float4 g_vSunDir    : register(c1); // xyz = sun light direction
float4 g_vSunColor  : register(c2); // rgb = sun diffuse color
float4 g_vSkyColor  : register(c3); // rgb = sky reflection color
float4 g_vFogColor  : register(c4); // rgb = horizon fog color

struct VS_INPUT
{
    float3 Position : POSITION0;
    float4 Color    : COLOR0;
};

struct VS_OUTPUT
{
    float4 Position     : POSITION0;
    float3 WorldPos     : TEXCOORD0;
    float2 FogAndAlpha  : TEXCOORD1; // x = fogFactor, y = vertex alpha (shore depth)
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT output;

    float4 worldPos = mul(float4(input.Position, 1.0f), g_matWorld);
    output.Position = mul(float4(input.Position, 1.0f), g_matWorldViewProj);
    output.WorldPos = worldPos.xyz;

    float dist = length(g_vCameraPos.xyz - worldPos.xyz);
    float fogFactor = saturate((dist - g_vFogParams.y) * g_vFogParams.w);

    output.FogAndAlpha = float2(fogFactor, input.Color.a);
    return output;
}

float3 ComputeProceduralWaveNormal(float2 xy, float t)
{
    // Layer 1: Primary swell waves
    float2 p1 = xy * 0.024f + float2(t * 0.65f, t * 0.45f);
    float w1x = cos(p1.x * 1.8f + sin(p1.y * 1.4f)) * 0.28f;
    float w1y = sin(p1.y * 1.6f + cos(p1.x * 1.2f)) * 0.28f;

    // Layer 2: Secondary cross ripples
    float2 p2 = xy * 0.062f + float2(-t * 0.92f, t * 0.74f);
    float w2x = cos(p2.x * 2.4f - p2.y * 1.7f) * 0.22f;
    float w2y = sin(p2.y * 2.2f + p2.x * 1.9f) * 0.22f;

    // Layer 3: High-frequency caustic shimmer
    float2 p3 = xy * 0.15f + float2(t * 1.55f, -t * 1.25f);
    float w3x = sin(p3.x + p3.y) * 0.12f;
    float w3y = cos(p3.x - p3.y) * 0.12f;

    // Metin2 world space uses Z-up
    return normalize(float3(-(w1x + w2x + w3x), -(w1y + w2y + w3y), 1.0f));
}

float4 ps_main(VS_OUTPUT input) : COLOR0
{
    float t = g_vCameraPos.w;
    float3 N = ComputeProceduralWaveNormal(input.WorldPos.xy, t);
    float3 V = normalize(g_vCameraPos.xyz - input.WorldPos);

    // Stronger Schlick Fresnel for vivid sky reflection
    float ndotv = saturate(dot(N, V));
    float fresnel = 0.12f + 0.88f * pow(1.0f - ndotv, 2.6f);

    // Environment-aware ambient luminance
    float3 skyCol = g_vSkyColor.rgb;
    float skyLuma = saturate(dot(skyCol, float3(0.299f, 0.587f, 0.114f)) + 0.22f);

    // Rich deep blue-turquoise absorption contrast
    float shoreAlpha = saturate(input.FogAndAlpha.y);
    float depthT = saturate(shoreAlpha * 1.35f);
    float3 shallowCol = float3(0.06f, 0.58f, 0.64f) * skyLuma;
    float3 deepCol    = float3(0.01f, 0.14f, 0.34f) * skyLuma;
    float3 waterBody  = lerp(shallowCol, deepCol, depthT);

    // Subtle procedural caustic light pattern in shallow/mid water
    float c1 = sin(input.WorldPos.x * 0.09f + t * 1.8f) * cos(input.WorldPos.y * 0.09f - t * 1.4f);
    float c2 = sin((input.WorldPos.x + input.WorldPos.y) * 0.07f - t * 1.5f);
    float caustic = pow(saturate((c1 + c2) * 0.5f + 0.5f), 4.0f) * (1.0f - depthT * 0.6f) * 0.28f;
    waterBody += g_vSunColor.rgb * caustic * skyLuma;

    // Bright sky reflection
    float3 skyReflect = lerp(skyCol * 1.35f, g_vFogColor.rgb * 1.1f, 0.25f);
    float3 color = lerp(waterBody, skyReflect, saturate(fresnel * 0.95f));

    // Vivid Specular Sun Glint
    float3 L = normalize(-g_vSunDir.xyz);
    float3 H = normalize(L + V);
    float ndoth = saturate(dot(N, H));
    float specTight = pow(ndoth, 72.0f) * 3.4f;
    float specBroad = pow(ndoth, 14.0f) * 0.50f;
    color += g_vSunColor.rgb * (specTight + specBroad);

    // Animated Shore Foam
    float foamWave = sin(shoreAlpha * 28.0f - t * 2.8f + sin(input.WorldPos.x * 0.045f + input.WorldPos.y * 0.045f) * 2.2f);
    float foamMask = saturate(1.0f - shoreAlpha * 2.6f) * saturate(shoreAlpha * 8.0f);
    float foamFactor = foamMask * pow(saturate(foamWave * 0.5f + 0.5f), 1.4f) * 0.75f;
    float3 foamColor = lerp(float3(0.88f, 0.95f, 1.0f), g_vSunColor.rgb, 0.25f) * skyLuma;
    color = lerp(color, foamColor, foamFactor);

    // Soft shoreline alpha transition
    float outAlpha = saturate(shoreAlpha * (0.65f + 0.35f * fresnel) + foamFactor * 0.35f);

    // Horizon fog blend
    color = lerp(color, g_vFogColor.rgb, input.FogAndAlpha.x);

    return float4(color, outAlpha);
}
