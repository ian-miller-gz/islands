
float4 main(uint Index : SV_VertexID) : SV_Position
{
    return float4((Index & 1) * 4.0f - 1.0f, (Index & 2) * 2.0f - 1.0f, 0.0f, 1.0f);
}
