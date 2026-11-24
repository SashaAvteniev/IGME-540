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

};
