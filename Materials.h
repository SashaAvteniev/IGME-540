#pragma once
#include <wrl/client.h>
#include <d3d11.h>
#include <DirectXMath.h>

using Microsoft::WRL::ComPtr;

class Materials {
private:
	DirectX::XMFLOAT4 colorTint;
	ComPtr<ID3D11VertexShader> vShader;
	ComPtr<ID3D11PixelShader> pShader;

public:
	Materials(DirectX::XMFLOAT4 colorTintGiven, ComPtr<ID3D11VertexShader> vShaderGiven, ComPtr<ID3D11PixelShader> pShaderGiven);

	DirectX::XMFLOAT4 GetColorTint();

	ComPtr<ID3D11VertexShader> GetVShader();

	ComPtr<ID3D11PixelShader> GetPShader();

	void SetColorTint(DirectX::XMFLOAT4 colorTintGiven);

	void SetVShader(ComPtr<ID3D11VertexShader> vShaderGiven);

	void SetPShader(ComPtr<ID3D11PixelShader> pShaderGiven);

	void AddTextureSRV(unsigned int shaderIndex, ComPtr<ID3D11ShaderResourceView> shaderResourceView);

	void AddSampler(unsigned int samplerIndex, ComPtr<ID3D11SamplerState> samplerState);

	void BindTexturesAndSamplers();

	// Example of arrays holding SRVs and Sampler States for a single material
	// - The array sizes below correspond to the maximum number of SRVs and samplers that can
	// be used simultaneously (during a single draw). This is NOT the maximum number in memory.
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> textureSRVs[128];
	Microsoft::WRL::ComPtr<ID3D11SamplerState> samplers[16];

};
