float4x3 mKeyMatrix[82];
matrix mWorldViewProjMatrix;

struct VS_INPUT
{	
    float4 mPosition    : POSITION;	
    float4 mBlendWeight : BLENDWEIGHT;	
    float4 mBlendIndex  : BLENDINDICES;
};

struct VS_OUTPUT
{	
    float4 mPosition : POSITION;
};

VS_OUTPUT Main( VS_INPUT tInput )
{	
    VS_OUTPUT tOutput = (VS_OUTPUT) 0;	
    int4 tBlendIndexVector = D3DCOLORtoUBYTE4( tInput.mBlendIndex );	
    int tBlendIndexArray[4] = (int[4]) tBlendIndexVector;	
    float3 tPosition = 0.0f;	
    tPosition += mul( tInput.mPosition, mKeyMatrix[tBlendIndexArray[0]] ) * tInput.mBlendWeight.x;	
    tPosition += mul( tInput.mPosition, mKeyMatrix[tBlendIndexArray[1]] ) * tInput.mBlendWeight.y;	
    tPosition += mul( tInput.mPosition, mKeyMatrix[tBlendIndexArray[2]] ) * tInput.mBlendWeight.z;	
    tPosition += mul( tInput.mPosition, mKeyMatrix[tBlendIndexArray[3]] ) * tInput.mBlendWeight.w;	
    tOutput.mPosition = mul( float4( tPosition.xyz, 1.0f ), mWorldViewProjMatrix );	
    return tOutput;
}
