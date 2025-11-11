
//how the particle is moving 
struct partcle
{
    float3 position;
    float3 velocity;
    float time;
    
    float padding;
};

RWStructuredBuffer<partcle> Partcle : register(u0);

[numthreads(32, 1, 1)]
void main(uint3 DTid : SV_DispatchThreadID)
{
    partcle par = Partcle[DTid.x];

    par.velocity.y += 0.001f;
    par.position.y = (par.velocity.y * 0.0001f);

    par.position.y += par.velocity.y * 10.0f;

    if (par.position.y >= 15.0)
    {
        par.position.y = 10;
        par.velocity.y = 0;
    }

    Partcle[DTid.x] = par;
}
