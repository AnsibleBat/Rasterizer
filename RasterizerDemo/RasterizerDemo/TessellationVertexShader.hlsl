//HLSL, semanticsare case-sensitive. Therefore, make sure that thecase of your
//semantics matches exactly between your input structure and the outputstructure.

cbuffer constant_matrix : register(b0)
{
    matrix world_matrix;
    matrix view_projektion; //light in same time -> camera
};


struct VertexShaderInput
{
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 UV : TEXCOORD;
};

struct VertexShaderOutput
{
    float4 worldPos : WORLD_POS;
    float3 normal : NORMAL;
    float2 uv : UV;
    float3 position : position;
};

VertexShaderOutput main(VertexShaderInput input)
{
    VertexShaderOutput output;
    output.worldPos = mul(float4(input.position, 1.0f), world_matrix);
    output.uv = input.UV;
    output.normal = mul(float4(input.normal, 0.0f), 1.0f);
    output.position = mul(output.worldPos, view_projektion);
    
    return output;
}
