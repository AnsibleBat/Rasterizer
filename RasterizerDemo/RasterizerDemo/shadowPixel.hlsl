//Texture2D texture1 : register(t0);
//SamplerState Sampler : register(s0);
//Texture2D amibentTexture : register(t1);
//Texture2D specularTexture : register(t2);
//Texture2D diffuseTexture : register(t3);

//cbuffer Materal : register(b0)
//{
//    float3 amibent;
//    float3 specular;
//    float3 diffuse;  
//    float CangetToColor;
//};

//cbuffer gbufferTest : register(b1)
//{
//    float diffuseTest;
//    float amibentTest;
//    float specularTest;
//    float padding;
//};
//struct PixelShaderInput
//{
//    float3 normal : NORMAL;
//    float4 position : SV_POSITION;
//    float2 UV : TEXCOORD1;
//    float4 WorldPosition : POSITIONWS;
//};

//struct PixelShadeOutput
//{
//    float4 normal : SV_TARGET0;
//    float4 worldPosition : SV_TARGET1;
//    float4 ambient : SV_TARGET2;
//    float4 specular : SV_TARGET3;
//    float4 diffuse : SV_TARGET4;
//};

//PixelShadeOutput main(PixelShaderInput input) : SV_TARGET
//{
//    PixelShadeOutput output;
//    output.normal = float4(input.normal, 1.0f);
//    output.worldPosition = input.WorldPosition;
//        //spcular is one that will change the color of the mesh.
    
//    float boring = CangetToColor;
//    if (CangetToColor == 1)
//    {
//        output.ambient = float4(specular, 1.0f);            
//        output.specular = float4(amibent, 1.0f);
//        output.diffuse = float4(diffuse, 1.0f);      
//    }
//    else
//    {
        
//        if (specularTest == 1)
//        {
//            output.ambient = amibentTexture.Sample(Sampler, input.UV);
//        }
        
//        if (amibentTest == 1)
//        {
//            output.specular = specularTexture.Sample(Sampler, input.UV);
//        }
        
//        if (diffuseTest == 1)
//        {
//            output.diffuse = diffuseTexture.Sample(Sampler, input.UV);
//        }
//    }
    
//    return output;

struct PixelShaderInput
{
    float4 position : SV_POSITION;
};

void main(PixelShaderInput input)
{
}
