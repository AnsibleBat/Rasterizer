//HLSL, semanticsare case-sensitive. Therefore, make sure that thecase of your
//semantics matches exactly between your input structure and the outputstructure.

cbuffer worldMatrix : register(b0)
{
    //first pass and second
    matrix world_matrix;
};

cbuffer projectionVector : register(b1)
{
    //first pass
    matrix vectorViewProjection;
};

struct VertexShaderInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 UV : TEXCOORD;
};

struct VertexShaderOutput
{
    float4 WorldPosition : POSITIONWS;
    float3 normal : NORMAL;
    float4 position : SV_POSITION;
    float2 UV : TEXCOORD1;
};

VertexShaderOutput main(VertexShaderInput input)
{
    
    VertexShaderOutput output;
    output.WorldPosition = mul(float4(input.position, 1.0f), world_matrix);
    output.normal = mul(float4(input.normal, 0.0f), 1.0f);
    output.position = mul(output.WorldPosition, vectorViewProjection);
    output.UV = input.UV;
    return output;
}




