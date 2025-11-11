
cbuffer constant_matrix : register(b0)
{
    matrix world_matrix;
    matrix view_projektion;
};

cbuffer WorldMatrix : register(b1)
{
    matrix worldMatrix;
};

struct VertexShaderInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 UV : TEXCOORD;
};

struct VertexShaderOutput
{
    float3 normal : NORMAL;
    float4 position : SV_POSITION;
    float2 UV : TEXCOORD1;
    float4 WorldPosition : POSITIONWS;

};

VertexShaderOutput main(VertexShaderInput input, uint instanceID : InstanceID)
{
    VertexShaderOutput output;
    
    //vertex pos
    output.WorldPosition = mul(float4(input.position, 1.0f), world_matrix);
    output.position = mul(output.WorldPosition, view_projektion);
    output.normal = float3(0, 0, 0);
    output.UV = float2(0, 0);
    
    return output;
}
