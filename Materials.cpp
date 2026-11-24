#include "Materials.h"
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