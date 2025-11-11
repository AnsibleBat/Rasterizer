//how the particle is moving 
struct PixelShaderInput
{
    float4 position : SV_POSITION;
};

struct PixelShadeOutput
{
    float4 color : SV_TARGET;
    //float4 worldPosition : SV_TARGET1;

};

PixelShadeOutput main(PixelShaderInput input) : SV_TARGET
{
    PixelShadeOutput output;
    output.color = float4(1,0,0,1);
    //output.worldPosition = input.WorldPosition;

    return output;
}


