sampler2D mTexture0;
sampler2D mTexture1;
float3 mLightAmbient;
float3 mLightDiffuse;

struct PS_INPUT
{	
    float2 mTexCoord       : TEXCOORD0;	
    float3 mLightDirection : TEXCOORD1;
};

float4 Main( PS_INPUT tInput ) : COLOR
{	
    //float4 tColor = tex2D( mTexture0, tInput.mTexCoord );	
    //float3 tNormal = 2.0f * tex2D( mTexture1, tInput.mTexCoord ).xyz - 1.0f;	
    //float3 tLightDirection = normalize( tInput.mLightDirection );	
    //float3 tDotForDiffuse = saturate( dot( tNormal, tLightDirection ) );
	//return float4( ( tColor.xyz * ( mLightAmbient * 1.3f + mLightDiffuse * tDotForDiffuse * 0.4f ) ), tColor.w );
	
	float4 tColor = tex2D( mTexture0, tInput.mTexCoord );
	float3 tNormal = 2.0f * tex2D( mTexture1, tInput.mTexCoord ).xyz - 1.0f;
	float3 tLightDirection = normalize( tInput.mLightDirection );
	float3 tDotForDiffuse = saturate( dot( tNormal, tLightDirection ) );
	return float4( ( tColor.xyz * ( mLightAmbient + mLightDiffuse * tDotForDiffuse ) ), tColor.w );
}
	