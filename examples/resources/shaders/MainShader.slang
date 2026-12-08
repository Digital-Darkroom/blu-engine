static float2 positons[3] = float2[](
    float2(0, -0.5),
    float2(0.5, 0.5),
    float2(-0.5, 0.5)
);

static float3 colors[3] = float3[](
    float3(1, 0, 0),
    float3(0, 1, 0),
    float3(0, 0, 1)
);

struct VertexOutput{
    float4 svPosition : SV_Position;
    float3 color;
};

[shader("vertex")]
VertexOutput vertMain(uint vertexId : SV_VertexID){
    VertexOutput vertexOutput;

    vertexOutput.svPosition = float4(positons[vertexId], 0, 1);
    vertexOutput.color = colors[vertexId];

    return vertexOutput;
}

[shader("fragment")]
float4 fragMain(VertexOutput inputVertex) : SV_Target{
    float3 color = inputVertex.color;
    return float4(color, 1);
}