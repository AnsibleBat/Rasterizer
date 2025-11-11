struct PixelShaderInput
{
    float4 worldPos : POSITIONWS;
    float3 normal : NORMAL;
    float4 position : SV_POSITION;

};

TextureCube reflectionTexture : register(t0);

sampler standardSampler : register(s0);

cbuffer CameraInfo : register(b1)
{
    float3 cameraPos;
};

float4 main(PixelShaderInput input) : SV_TARGET
{
    // Normalize the input normal
    float3 normal = normalize(input.normal);

    // Calculate the view vector from the camera to the fragment in world space
    float3 incomingView = normalize(cameraPos - input.worldPos.xyz);

    // Reflect the incoming view vector around the fragment's normal
    float3 reflectedView = reflect(incomingView, normal);
    
    
    // Sample the cube map using the modified reflected vector
    float4 sampledValue = reflectionTexture.Sample(standardSampler, reflectedView);

    return sampledValue;
}
