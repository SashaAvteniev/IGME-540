#include "Materials.h"
#include "Graphics.h"
using Microsoft::WRL::ComPtr;

Materials::Materials(DirectX::XMFLOAT4 colorTintGiven, ComPtr<ID3D11VertexShader> vShaderGiven, ComPtr<ID3D11PixelShader> pShaderGiven) {
	colorTint = colorTintGiven;
	vShader = vShaderGiven;
	pShader = pShaderGiven;
}

DirectX::XMFLOAT4 Materials::GetColorTint() {
	return colorTint;
}

ComPtr<ID3D11VertexShader> Materials::GetVShader() {
	return vShader;
}

ComPtr<ID3D11PixelShader> Materials::GetPShader() {
	return pShader;
}

void Materials::SetColorTint(DirectX::XMFLOAT4 colorTintGiven) {
	colorTint = colorTintGiven;
}

void Materials::SetVShader(ComPtr<ID3D11VertexShader> vShaderGiven) {
	vShader = vShaderGiven;
}

void Materials::SetPShader(ComPtr<ID3D11PixelShader> pShaderGiven) {
	pShader = pShaderGiven;
}

void Materials::AddTextureSRV(unsigned int shaderIndex, ComPtr<ID3D11ShaderResourceView> shaderResourceView)
{
	textureSRVs[shaderIndex] = shaderResourceView;
}

void Materials::AddSampler(unsigned int samplerIndex, ComPtr<ID3D11SamplerState> samplerState)
{
	samplers[samplerIndex] = samplerState;
}

void Materials::BindTexturesAndSamplers()
{
	for (int i = 0; i < sizeof(textureSRVs)/8; i++) {
		Graphics::Context->PSSetShaderResources(i, 1, textureSRVs[i].GetAddressOf());
	}
	for (int i = 0; i < sizeof(samplers)/8; i++) {
		Graphics::Context->PSSetSamplers(i, 1, samplers[i].GetAddressOf());
	}
}
