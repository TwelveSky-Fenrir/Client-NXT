sampler2D mTexture0;
float mTexture0PostSize;

struct PS_INPUT
{	
    float2 mTexCoord : TEXCOORD;
};

float4 Main( PS_INPUT tInput ) : COLOR
{	
    float4 tColor = 0.0f;	
    //tColor += ( 0.002216f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, ( -6.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.008764f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, ( -5.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.026995f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, ( -4.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.064759f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, ( -3.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.120985f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, ( -2.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.176033f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, ( -1.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.199471f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, 0.0f ) ) ) );	
    //tColor += ( 0.176033f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, (  1.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.120985f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, (  2.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.064759f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, (  3.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.026995f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, (  4.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.008764f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, (  5.0f / mTexture0PostSize ) ) ) ) );
    //tColor += ( 0.002216f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, (  6.0f / mTexture0PostSize ) ) ) ) );	
    //return tColor;
	
	tColor += ( 0.1f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, -3.0f / mTexture0PostSize ) ) ) ) );
    tColor += ( 0.358f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, -2.0f / mTexture0PostSize ) ) ) ) );
    tColor += ( 0.773f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, -1.0f / mTexture0PostSize ) ) ) ) );
    tColor += ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, 0.0f ) ) ) );
    tColor += ( 0.773f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, 1.0f / mTexture0PostSize ) ) ) ) );
    tColor += ( 0.358f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, 2.0f / mTexture0PostSize ) ) ) ) );
    tColor += ( 0.1f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, 3.0f / mTexture0PostSize ) ) ) ) );
    return ( tColor / 3.0f );
}
