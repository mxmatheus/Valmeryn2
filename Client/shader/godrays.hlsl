// DirectX 9Ex Screen-Space God Rays (48-tap Radial Blur + Interleaved Gradient Noise) - SM 3.0

sampler2D g_SceneSampler : register(s0);

// Pass 1 (Extract): c0 = (sunU, sunV, aspect, intensity), c1 = (sunR, sunG, sunB, 1)
// Pass 2 (Radial):  c0 = (sunU, sunV, density, weight),   c1 = (decay, exposure, intensity, 0)
float4 g_vParams0 : register(c0);
float4 g_vParams1 : register(c1);

struct VS_INPUT
{
    float3 Position : POSITION0;
    float2 TexCoord : TEXCOORD0;
};

struct VS_OUTPUT
{
    float4 Position : POSITION0;
    float2 TexCoord : TEXCOORD0;
};

VS_OUTPUT vs_main(VS_INPUT input)
{
    VS_OUTPUT output;
    output.Position = float4(input.Position, 1.0f);
    output.TexCoord = input.TexCoord;
    return output;
}

float4 ps_extract_sun(VS_OUTPUT input) : COLOR0
{
    float3 sceneCol = tex2D(g_SceneSampler, input.TexCoord).rgb;
    float luma = dot(sceneCol, float3(0.299f, 0.587f, 0.114f));

    // Extract bright sky & sun/moon disc; trees & buildings remain dark occluders
    float skyMask = smoothstep(0.32f, 0.80f, luma);

    float2 toSun = (input.TexCoord - g_vParams0.xy) * float2(g_vParams0.z, 1.0f);
    float dist = length(toSun);
    float sunGlow = saturate(1.0f - dist * 1.15f);
    sunGlow = pow(sunGlow, 1.6f);

    float3 outCol = sceneCol * skyMask * sunGlow * g_vParams1.rgb * g_vParams0.w;
    return float4(outCol, 1.0f);
}

float4 ps_radial_blur(VS_OUTPUT input, float2 vpos : VPOS) : COLOR0
{
    const int NUM_SAMPLES = 48;
    float2 sunPos    = g_vParams0.xy;
    float  density   = g_vParams0.z;
    float  weight    = g_vParams0.w;
    float  decay     = g_vParams1.x;
    float  exposure  = g_vParams1.y;
    float  intensity = g_vParams1.z;

    float2 texCoord = input.TexCoord;
    float2 deltaTexCoord = (texCoord - sunPos) * (1.0f / (float)NUM_SAMPLES) * density;

    // 2x Interleaved Gradient Noise (IGN) jitter to completely melt radial banding rings
    float ign = frac(52.9829189f * frac(dot(vpos, float2(0.06711056f, 0.00583715f))));
    texCoord -= deltaTexCoord * (ign * 2.0f);

    float3 accum = float3(0.0f, 0.0f, 0.0f);
    float illuminationDecay = 1.0f;

    [unroll]
    for (int i = 0; i < NUM_SAMPLES; ++i)
    {
        texCoord -= deltaTexCoord;
        float3 sampleCol = tex2D(g_SceneSampler, saturate(texCoord)).rgb;
        sampleCol *= illuminationDecay * weight;
        accum += sampleCol;
        illuminationDecay *= decay;
    }

    return float4(accum * exposure * intensity, 1.0f);
}
