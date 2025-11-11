cbuffer constant_matrix : register(b0)
{
    matrix world_matrix;
    matrix view_projektion;
};

struct Particle
{
    float3 position;
    float3 velocity;
    float time;

    float padding;
};

StructuredBuffer<Particle> particle : register(t0);

struct VertexShaderOutput
{
    float4 position : POSITION;
};

VertexShaderOutput main(uint vertexID : SV_VertexID)
{
    VertexShaderOutput output;    
    output.position = mul(float4(particle[vertexID].position, 1.0f), view_projektion);

    //output.position = mul(float4(particle[vertexID].position, 1.0f), view_projektion);
    return output;
}