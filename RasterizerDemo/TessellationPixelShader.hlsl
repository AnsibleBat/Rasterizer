struct PixelShaderInput
{
    float4 position : SV_POSITION;
};


struct PixelShadeOutput
{
    float4 position : SV_POSITION;
};

PixelShadeOutput main(PixelShaderInput input) : SV_TARGET
{
    PixelShadeOutput output;

    output.position = input.position;
    
    return output;
}
