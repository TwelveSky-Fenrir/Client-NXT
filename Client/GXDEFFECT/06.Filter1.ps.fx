sampler2D mTexture0;
float mTexture0PostSize;

struct PS_INPUT
{	
    float2 mTexCoord : TEXCOORD;
};

float4 Main( PS_INPUT tInput ) : COLOR
{	
    float4 tColor = 0.0f;	
    //tColor += ( 0.002216f * tex2D( mTexture0, ( tInput.mTexCoord + float2( ( -6.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.008764f * tex2D( mTexture0, ( tInput.mTexCoord + float2( ( -5.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.026995f * tex2D( mTexture0, ( tInput.mTexCoord + float2( ( -4.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.064759f * tex2D( mTexture0, ( tInput.mTexCoord + float2( ( -3.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.120985f * tex2D( mTexture0, ( tInput.mTexCoord + float2( ( -2.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.176033f * tex2D( mTexture0, ( tInput.mTexCoord + float2( ( -1.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.199471f * tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, 0.0f ) ) ) );	
    //tColor += ( 0.176033f * tex2D( mTexture0, ( tInput.mTexCoord + float2( (  1.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.120985f * tex2D( mTexture0, ( tInput.mTexCoord + float2( (  2.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.064759f * tex2D( mTexture0, ( tInput.mTexCoord + float2( (  3.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.026995f * tex2D( mTexture0, ( tInput.mTexCoord + float2( (  4.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.008764f * tex2D( mTexture0, ( tInput.mTexCoord + float2( (  5.0f / mTexture0PostSize ), 0.0f ) ) ) );
    //tColor += ( 0.002216f * tex2D( mTexture0, ( tInput.mTexCoord + float2( (  6.0f / mTexture0PostSize ), 0.0f ) ) ) );	
    //return tColor;
	
	tColor += ( 0.1f   * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( -3.0f / mTexture0PostSize, 0.0f ) ) ) ) );
    tColor += ( 0.358f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( -2.0f / mTexture0PostSize, 0.0f ) ) ) ) );
    tColor += ( 0.773f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( -1.0f / mTexture0PostSize, 0.0f ) ) ) ) );
    tColor += ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 0.0f, 0.0f ) ) ) );
    tColor += ( 0.773f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 1.0f / mTexture0PostSize, 0.0f ) ) ) ) );
    tColor += ( 0.358f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 2.0f / mTexture0PostSize, 0.0f ) ) ) ) );
    tColor += ( 0.1f * ( tex2D( mTexture0, ( tInput.mTexCoord + float2( 3.0f / mTexture0PostSize, 0.0f ) ) ) ) );
    return ( tColor / 3.0f );
}
