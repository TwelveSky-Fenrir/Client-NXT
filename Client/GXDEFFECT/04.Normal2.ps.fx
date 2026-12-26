sampler2D mTexture0;
sampler2D mTexture1;
sampler2D mTexture2;
float3 mLightAmbient;
float3 mLightDiffuse;

struct PS_INPUT
{	
    float2 mTexCoord       : TEXCOORD0;	
    float3 mLightDirection : TEXCOORD1;
    float3 mEyeDirection   : TEXCOORD2;
};

float4 Main( PS_INPUT tInput ) : COLOR
{	
    //float4 tColor = tex2D( mTexture0, tInput.mTexCoord );	
    //float3 tNormal = 2.0f * tex2D( mTexture1, tInput.mTexCoord ).xyz - 1.0f;	
    //float3 tSpecular = tex2D( mTexture2, tInput.mTexCoord ).xyz;	
    //float3 tLightDirection = normalize( tInput.mLightDirection );	
    //float3 tDotForDiffuse = saturate( dot( tNormal, tLightDirection ) );
    //float3 tEyeDirection = normalize( tInput.mEyeDirection );	
    //float3 tReflect = reflect( -tLightDirection, tNormal );	
    //float3 tDotForSpecular = saturate( dot( tEyeDirection, tReflect ) );	
	//return float4( ( tColor.xyz * ( mLightAmbient * 1.3f + mLightDiffuse * tDotForDiffuse * 0.4f ) + ( tSpecular * tDotForSpecular * 0.45f ) ) , tColor.w );
	
	float4 tColor = tex2D( mTexture0, tInput.mTexCoord );
	float3 tNormal = 2.0f * tex2D( mTexture1, tInput.mTexCoord ).xyz - 1.0f;
	float3 tSpecular = tex2D( mTexture2, tInput.mTexCoord ).xyz;
	float3 tLightDirection = normalize( tInput.mLightDirection );
	float3 tDotForDiffuse = saturate( dot( tNormal, tLightDirection ) );
	float3 tEyeDirection = normalize( tInput.mEyeDirection );
	float3 tReflect = reflect( -tLightDirection, tNormal );
	float3 tDotForSpecular = saturate( dot( tEyeDirection, tReflect ) );
	return float4( ( tColor.xyz * ( mLightAmbient + mLightDiffuse * tDotForDiffuse ) + ( tSpecular * tDotForSpecular ) ), tColor.w );
}
