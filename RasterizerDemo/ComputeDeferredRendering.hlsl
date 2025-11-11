RWTexture2D<unorm float4> backBufferUAV : register(u0);

Texture2D<float4> normalGBuffer : register(t0);
Texture2D<float4> worldPositionGBuffer : register(t1);
Texture2D<float4> amibientGBuffer : register(t2);
Texture2D<float4> specularGBuffer : register(t3);
Texture2D<float4> diffusesGBuffer : register(t4);
sampler shadowMapSampler : register(s1);

#define SMAP_SIZE 1024
#define SHADOW_EPSILON 0.0005f


struct light
{
    matrix vpMatrix;
    float3 colour;
    float3 direction;
    float angle;
    float3 position;

    float2 padding;
};

StructuredBuffer<light> lightBuffer : register(t5);
Texture2DArray<float> shadowMaps : register(t6);

cbuffer CameraPos : register(b0)
{
    float4 CamPos;
};


[numthreads(8, 8, 1)]

void main(uint3 DTid : SV_DispatchThreadID)
{

    float3 normalGbuffer = normalize(normalGBuffer[DTid.xy].xyz);
    float3 worldPositionGbuffer = worldPositionGBuffer[DTid.xy].xyz;
    float3 amibientGbuffer = amibientGBuffer[DTid.xy].xyz;
    float3 specularGbuffer = specularGBuffer[DTid.xy].xyz;
    float3 diffusesGbuffer = diffusesGBuffer[DTid.xy].xyz;

    float3 ambient = amibientGbuffer;
    float3 diffuse = float3(0, 0, 0);
    float3 specular = float3(0, 0, 0);

    ambient = ambient * 0.1f;
    float3 result = ambient;


    for (int x = 0; x < 4; x++)
    {
        if (x < 3)
        {
            light spotLight = lightBuffer[x];

            float3 lightDir = normalize(spotLight.position - worldPositionGbuffer);
            float rho = dot(lightDir, normalize(spotLight.direction));
            float innerCone = cos(radians(spotLight.angle * 0.9f));
            float outerCone = cos(radians(spotLight.angle));

            float attenuation = saturate((rho - outerCone) / (innerCone - outerCone));
            float lambertian = max(dot(lightDir, normalGbuffer), 0.0f);

            if (lambertian > 0.0f)
            {

                diffuse = diffusesGbuffer * spotLight.colour * lambertian * attenuation;

                float3 viewDir = normalize(CamPos.xyz - worldPositionGbuffer);
                float3 halfDir = normalize(spotLight.direction + viewDir);
                float specAngle = max(dot(halfDir, normalGbuffer), 0.0f);
                float specularCoefficient = pow(specAngle, 100.0f);
                specular = specularGbuffer * specularCoefficient * attenuation;
            }

            float4 lightSpacePos = mul(float4(worldPositionGbuffer, 1.0f), spotLight.vpMatrix);
            float3 ndc = lightSpacePos.xyz / lightSpacePos.w;
            float2 smTex = float2(ndc.x * 0.5f + 0.5f, -ndc.y * 0.5f + 0.5f);
            float depth = ndc.z;

            float shadowCoeff = 1.0f;
            if (smTex.x >= 0.0f && smTex.x <= 1.0f && smTex.y >= 0.0f && smTex.y <= 1.0f && depth >= 0.0f && depth <= 1.0f)
            {
                float3 lightToPixel = normalize(spotLight.position - worldPositionGbuffer);
                float cosTheta = saturate(dot(normalGbuffer, lightToPixel));
                float bias = SHADOW_EPSILON + 0.001f * sqrt(1.0f - cosTheta * cosTheta) / max(cosTheta, 0.1f);
                
                float dx = 1.0f / SMAP_SIZE;

                float s0 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(0.0f, 0.0f), x), 0).r + bias < depth) ? 0.0f : 1.0f;
                float s1 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(dx, 0.0f), x), 0).r + bias < depth) ? 0.0f : 1.0f;
                float s2 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(0.0f, dx), x), 0).r + bias < depth) ? 0.0f : 1.0f;
                float s3 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(dx, dx), x), 0).r + bias < depth) ? 0.0f : 1.0f;

                float2 texelPos = smTex * SMAP_SIZE;
                float2 fractex = frac(texelPos);

                shadowCoeff = lerp(lerp(s0, s1, fractex.x), lerp(s2, s3, fractex.x), fractex.y);
            }
            result += (diffuse + specular) * shadowCoeff;

        }
        else
        {
            float3 lightDir = normalize(-lightBuffer[x].direction);
            float lambertian = max(dot(lightDir, normalGbuffer), 0.0);
            diffuse = diffusesGbuffer * lambertian;


            float4 lightSpacePos = mul(float4(worldPositionGbuffer, 1.0f), lightBuffer[x].vpMatrix);
            float3 ndc = lightSpacePos.xyz / lightSpacePos.w;
            float2 smTex = float2(ndc.x * 0.5f + 0.5f, -ndc.y * 0.5f + 0.5f);
            float depth = ndc.z;

            float shadowCoeff = 1.0f;
            if (smTex.x >= 0.0f && smTex.x <= 1.0f && smTex.y >= 0.0f && smTex.y <= 1.0f && depth >= 0.0f && depth <= 1.0f)
            {
                float cosTheta = saturate(dot(normalGbuffer, -normalize(lightBuffer[x].direction)));
                float bias = SHADOW_EPSILON + 0.001f * sqrt(1.0f - cosTheta * cosTheta) / max(cosTheta, 0.1f);
                
                float dx = 1.0f / SMAP_SIZE;

                float s0 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(0.0f, 0.0f), x), 0).r + bias < depth) ? 0.0f : 1.0f;
                float s1 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(dx, 0.0f), x), 0).r + bias < depth) ? 0.0f : 1.0f;
                float s2 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(0.0f, dx), x), 0).r + bias < depth) ? 0.0f : 1.0f;
                float s3 = (shadowMaps.SampleLevel(shadowMapSampler, float3(smTex + float2(dx, dx), x), 0).r + bias < depth) ? 0.0f : 1.0f;

                float2 texelPos = smTex * SMAP_SIZE;
                float2 fractex = frac(texelPos);

                shadowCoeff = lerp(lerp(s0, s1, fractex.x), lerp(s2, s3, fractex.x), fractex.y);
            }
            result += (diffuse) * shadowCoeff;

        }
    }
    backBufferUAV[DTid.xy] = float4(result, 1.0f);
}
