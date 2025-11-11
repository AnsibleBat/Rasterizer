//HLSL, semanticsare case-sensitive. Therefore, make sure that thecase of your
//semantics matches exactly between your input structure and the outputstructure.
Texture2D<float> shadowMaps : register(t5);
sampler shadowMapSampler : register(s1);

//StructuredBuffer<matrix> worldMatrix : register(t0);

cbuffer constant_matrix : register(b0)
{
    matrix world_matrix;
    matrix view_projektion; //light in same time -> camera
};

cbuffer constant_matrix : register(b1)
{
    matrix world_matrix1;
    matrix view_projektion1; //light in same time -> camera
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

    //vertex normal
    output.normal = mul(float4(input.normal, 0.0f), 1.0f);
    //final position
    output.position = mul(output.WorldPosition, view_projektion);
        
    output.UV = input.UV;

    return output;
}



