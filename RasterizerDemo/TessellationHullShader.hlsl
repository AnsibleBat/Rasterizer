cbuffer camera : register(b0)
{
    float4 camPosition;
}

cbuffer centerPos : register(b1)
{
    //not center just translation
    float3 center;
    float padding;
}

cbuffer tessellation : register(b2)
{
    float values;
    float padding1;
    float padding2;
    float padding3;
};

 struct VertexShaderOutput
 {
    float3 normal : NORMAL;
    float4 position : SV_POSITION;
    float2 UV : TEXCOORD1;
    float4 WorldPosition : POSITIONWS;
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

HS_CONSTANT_DATA_OUTPUT CalcHSPatchConstants(InputPatch<VertexShaderOutput, NUM_CONTROL_POINTS> ip)
{
    HS_CONSTANT_DATA_OUTPUT output;
    float close = 32;

    float far = 1;
    float maxDistance = 30.0f;
    float minDistance = 1.0f;
    
    float3 cameraDistanceCalulation1 = camPosition.xyz - center;

    float cameraDistance1 = length(cameraDistanceCalulation1);
    
    float clampedDistance = clamp(cameraDistance1, minDistance, maxDistance);
    float farOrClose1 = (clampedDistance - minDistance) / (maxDistance - minDistance);

    float FindDistance1 = lerp(close, far, farOrClose1);

    output.debugTessFactor0 = cameraDistance1;
    output.debugTessFactor1 = farOrClose1;
    output.debugTessFactor2 = FindDistance1;

    output.EdgeTessFactor[0] = output.EdgeTessFactor[1] = output.EdgeTessFactor[2] = output.InsideTessFactor = FindDistance1;

    return output;
}

struct HullShaderOutput
{
    float3 normal : NORMAL;
    float3 position : position;
    float2 uv : UV;
    float4 worldPos : WORLD_POS;
};

[domain("tri")]
[partitioning("fractional_odd")]
[outputtopology("triangle_cw")] 
[outputcontrolpoints(3)]
[patchconstantfunc("CalcHSPatchConstants")]

HullShaderOutput main(
InputPatch<VertexShaderOutput, NUM_CONTROL_POINTS> ip,
uint i : SV_OutputControlPointID)
{
	HullShaderOutput output;
	output.worldPos = ip[i].WorldPosition;
	output.uv = ip[i].UV;
	output.normal = ip[i].normal;
	output.position = ip[i].position;
	return output;
	
}


