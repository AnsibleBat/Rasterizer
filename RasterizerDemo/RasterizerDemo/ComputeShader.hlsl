//read only
Texture2D<unorm float4> input; //input
// read/Write only
RWTexture2D<unorm float4> output; //output

[numthreads(32, 18, 1)]

void main( uint3 DTid : SV_DispatchThreadID )
{
    //output[DTid.xy] = float4(1.0f, 1.0f, 1.0f, 1.0f) - input[DTid.xy];

    float4 color = float4(0.0f, 0.0f, 0.0f, 0.0f);
    
    for (int x = -2; x < 5; ++x)
    {
        for (int q = -2; q < 5; ++q)
        {
            color += output[DTid.xy + float2(x, q)];
        }
    }
    output[DTid.xy] = color / (7 * 7);
}