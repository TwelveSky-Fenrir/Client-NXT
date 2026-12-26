matrix mWorldViewProjMatrix;
float3 mLightAmbient;

struct VS_INPUT
{
    float4 mPosition : POSITION;
    float2 mTexCoord : TEXCOORD;
};

struct VS_OUTPUT
{
    float4 mPosition : POSITION;
    float3 mColor : COLOR;
    float2 mTexCoord : TEXCOORD;
};

VS_OUTPUT Main(VS_INPUT tInput)
{
    VS_OUTPUT tOutput = (VS_OUTPUT)0;
    tOutput.mPosition = mul(tInput.mPosition, mWorldViewProjMatrix);
    tOutput.mColor = mLightAmbient;
    tOutput.mTexCoord = tInput.mTexCoord;
    return tOutput;
}
