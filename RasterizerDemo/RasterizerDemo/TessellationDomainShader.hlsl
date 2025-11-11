
cbuffer constant_matrix : register(b1)
{
    matrix world_matrix;
    matrix view_projektion; 
};

struct DomainShaderOutput
{
    float3 normal : NORMAL;
    float4 position : SV_POSITION;
    float2 UV : TEXCOORD1;
    float4 WorldPosition : POSITIONWS;
    float debugHull0 : DEBUG_HULL0;
    float debugHull1 : DEBUG_HULL1;
    float debugHull2 : DEBUG_HULL2;
    
};

struct HullShaderOutput
{
    float3 normal : NORMAL;
    float3 position : position;
    float2 uv : UV;
    float4 worldPos : WORLD_POS;
};

struct HS_CONSTANT_DATA_OUTPUT
{
    float EdgeTessFactor[3] : SV_TessFactor;
    float InsideTessFactor : SV_InsideTessFactor;
    float debugTessFactor0 : DEBUG_TESS_FACTOR0;
    float debugTessFactor1 : DEBUG_TESS_FACTOR1;
    float debugTessFactor2 : DEBUG_TESS_FACTOR2;
};

#define NUM_CONTROL_POINTS 3

// Barycentric interpolation as a function
float3 Barycentric(float3 bary, float3 a, float3 b, float3 c)
{
    return bary.x * a + bary.y * b + bary.z * c;
}

// calculate the phong projection offset
float3 Projected(float3 flatPositionWS, float3 cornerPositionWS, float3 normalWS)
{
    return flatPositionWS - dot(flatPositionWS - cornerPositionWS, normalWS) * normalWS;
}

float3 CalculatePosition(float3 bary, float3 p0PositionWS, float3 p0NormalWS,
    float3 p1PositionWS, float3 p1NormalWS, float3 p2PositionWS, float3 p2NormalWS)
{
    float3 centric = Barycentric(bary, p0PositionWS, p1PositionWS, p2PositionWS);
    float smoothing = 0.75f;
    float3 smoothedPositionWS =
        bary.x * Projected(centric, p0PositionWS, p0NormalWS) +
        bary.y * Projected(centric, p1PositionWS, p1NormalWS) +
        bary.z * Projected(centric, p2PositionWS, p2NormalWS);
    return lerp(centric, smoothedPositionWS, smoothing);
}

[domain("tri")]
DomainShaderOutput main(HS_CONSTANT_DATA_OUTPUT input, float3 barycentric : SV_DomainLocation,
const OutputPatch<HullShaderOutput, NUM_CONTROL_POINTS> patch)
{
    DomainShaderOutput output;

    float3 positionWS = CalculatePosition(barycentric, patch[0].worldPos.xyz, patch[0].normal,
    patch[1].worldPos.xyz, patch[1].normal, patch[2].worldPos.xyz, patch[2].normal);
    
    output.WorldPosition = float4(positionWS, 1.0f);
    
    output.normal = normalize(patch[0].normal * barycentric.x + patch[1].normal * barycentric.y + patch[2].normal * barycentric.z);
    output.UV = patch[0].uv * barycentric.x + patch[1].uv * barycentric.y + patch[2].uv * barycentric.z;

    //that could be a problem. I think is better just to include the position 
    output.position = mul(output.WorldPosition, view_projektion);
    
    output.debugHull0 = input.debugTessFactor0;
    output.debugHull1 = input.debugTessFactor1;
    output.debugHull2 = input.debugTessFactor2;
    
    return output;
}