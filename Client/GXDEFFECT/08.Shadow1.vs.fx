matrix mWorldViewProjMatrix;

struct VS_INPUT
{	
    float4 mPosition : POSITION;
};

struct VS_OUTPUT
{	
    float4 mPosition : POSITION;
};

VS_OUTPUT Main( VS_INPUT tInput )
{	
    VS_OUTPUT tOutput = (VS_OUTPUT) 0;	
    tOutput.mPosition = mul( tInput.mPosition, mWorldViewProjMatrix );	
    return tOutput;
}
