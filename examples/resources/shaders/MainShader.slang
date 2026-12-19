struct VertexInput{
    float2 inPos;
    float3 inColor;
};

struct VertexOutput{
    float4 outPos : SV_Position;
    float3 outColor;
};

[shader("vertex")]
VertexOutput vertMain(VertexInput input){
    VertexOutput vertexOutput;

    vertexOutput.outPos = float4(input.inPos, 0, 1);
    vertexOutput.outColor = input.inColor;

    return vertexOutput;
}

[shader("fragment")]
float4 fragMain(VertexOutput input) : SV_Target{
    float3 color = input.outColor;
    return float4(color, 1);
}