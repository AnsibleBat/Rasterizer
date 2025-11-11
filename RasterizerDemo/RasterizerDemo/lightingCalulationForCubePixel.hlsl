cbuffer diffAmbiSpecPos : register(b0)
{
    float4 light_specular; // specular color
    float4 Light_ambient; // Ambient color
    float4 light_diffuse; // Diffuse color
    float3 lighting_pos;
    float k; // konstant 
};

//texture of the cube ambient, diffuese and specualr srv and rtv

cbuffer CameraInfo : register(b1)
{
    float3 cameraPos;
};

Texture2D amibentTexture : register(t1);
Texture2D specularTexture : register(t2);
Texture2D diffuseTexture : register(t3);
sampler standardSampler : register(s0);

struct PixelShaderInput
{
    float4 worldPos : POSITIONWS;
    float3 normal : NORMAL;
    float4 position : SV_POSITION;
    float2 UV : TEXCOORD1;
};

struct PixelShadeOutput
{
    float4 ambient : SV_TARGET2;
    float4 specular : SV_TARGET3;
    float4 diffuse : SV_TARGET4;
    float2 UV : TEXCOORD1;
};

float4 main(PixelShaderInput input) : SV_TARGET
{
    
    PixelShadeOutput output;
    output.ambient = amibentTexture.Sample(standardSampler, input.UV);
    output.specular = specularTexture.Sample(standardSampler, input.UV);
    output.diffuse = diffuseTexture.Sample(standardSampler, input.UV);
    
    output.ambient += Light_ambient * k;
    output.specular = light_diffuse;
    output.diffuse = light_specular;

    float3 lightPosition = lighting_pos;
    float3 lightDir = normalize(lightPosition - input.worldPos.xyz);
    float lambertian = max(dot(lightDir, input.normal), 1.0);

    // Diffuse component
    output.diffuse = output.diffuse * lambertian;

    // Specular component
    float3 viewDir = normalize(cameraPos - input.worldPos.xyz);
    float3 halfDir = normalize(lightDir + viewDir);
    float specAngle = max(dot(halfDir, input.normal), 0.0f);
    float specularCoefficient = pow(specAngle, 1000.0f);
    output.specular = output.specular * specularCoefficient;
    
    float4 result = output.ambient + (output.diffuse + output.specular);

    return result;
}


