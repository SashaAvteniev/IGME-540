#include "ShaderHeader.hlsli"
// Struct representing the data we expect to receive from earlier pipeline stages
// - Should match the output of our corresponding vertex shader
// - The name of the struct itself is unimportant
// - The variable names don't have to match other shaders (just the semantics)
// - Each variable must have a semantic, which defines its usage

Texture2D SurfaceTexture : register(t0); // "t" registers for textures
SamplerState BasicSampler : register(s0); // "s" registers for samplers

cbuffer ExternalData : register(b0)
{
    Light dirLightOne;
    float4 colorTint;
    float3 cameraPos;
    float padding;
    float2 scale;
    float2 offset;
    float3 ambientColor;
    float paddingTwo;

}

// --------------------------------------------------------
// The entry point (main method) for our pixel shader
// 
// - Input is the data coming down the pipeline (defined by the struct)
// - Output is a single color (float4)
// - Has a special semantic (SV_TARGET), which means 
//    "put the output of this into the current render target"
// - Named "main" because that's the default the shader compiler looks for
// --------------------------------------------------------
float4 main(VertexToPixel input) : SV_TARGET
{
	// Just return the input color
	// - This color (like most values passing through the rasterizer) is 
	//   interpolated for each pixel between the corresponding vertices 
	//   of the triangle we're rendering
	
    //input.uv = input.uv * scale + offset;
    input.normal = normalize(input.normal);
	// Adjust the variables below as necessary to work with your own code
    float4 surfaceColor = SurfaceTexture.Sample(BasicSampler, input.uv);
	
    float3 totalColor = (0, 0, 0);
    
    //Diffuse
    float3 directionToLight = -dirLightOne.direction;
    
    float3 diffuse = saturate(dot(input.normal, directionToLight)) * dirLightOne.color * 1 * surfaceColor.xyz;
    
    //Ambient 
    float3 ambientTerm = ambientColor * surfaceColor.xyz * colorTint.xyz;
    
    totalColor = diffuse + ambientTerm;
    //totalColor = normalize(dirLightOne.color);
    return float4(totalColor, 1);
}