cbuffer camera : register(b0)
{
    float4 position;
}

//cbuffer constant_matrix : register(b1)
//{
//    matrix world_matrix;
//    matrix view_projektion;
//};

struct GSInput
{
    float4 pos : POSITION;

};

struct GSOutput
{
    float4 pos : SV_POSITION;

};

[maxvertexcount(6)]

void main(point GSInput input[1] : POSITION,
inout TriangleStream<GSOutput> output)
{

    //Calculate front vector using input and camera position
    // Use front vector along with defaulted up vector to calculate right vector
    // Use front vector along with right vector to calculate actual up vector
    // Scale right and up at end based on preference

    const static float size = 0.1f;
    float4 front = normalize(position - input[0].pos);
    float4 upVec = float4(0.0f, 1.0f, 0.0f, 0.0f);
    float4 rightVec = float4(normalize(cross(upVec.xyz, front.xyz)), 0);
    //float4 upVec = float4(cross(front.xyz, rightVec.xyz), 0);

    //testa inkludera viewpoint och ta bort projection matrix i vertshader

    float4 topLeft = input[0].pos - rightVec * size + upVec * size;
    float4 bottomLeft = input[0].pos - rightVec * size - upVec * size;
    float4 topRight = input[0].pos + rightVec * size + upVec * size;
    float4 bottomRight = input[0].pos + rightVec * size - upVec * size;
    
    GSOutput outputVertex; 
    
    //backface culling
    //this is working
    outputVertex.pos = topLeft;
    output.Append(outputVertex);

    outputVertex.pos = bottomLeft;
    output.Append(outputVertex);

    outputVertex.pos = topRight;
    output.Append(outputVertex);
    
    output.RestartStrip();
    //this is working

    outputVertex.pos = bottomRight;
    output.Append(outputVertex);
    
    outputVertex.pos = topRight;
    output.Append(outputVertex);

    outputVertex.pos = bottomLeft;
    output.Append(outputVertex);

}
	