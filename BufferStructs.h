#pragma once
#include <DirectXMath.h>
#include "Lights.h";
//C++ vertex shader struct
struct VertexShaderData {
	DirectX::XMFLOAT4X4 world;

	DirectX::XMFLOAT4X4 viewMatrix;
	DirectX::XMFLOAT4X4 projectionMatrix;
	DirectX::XMFLOAT4X4 worldInvTranspose;
};

struct PixelShaderData {
	Light dirLightOne;
	DirectX::XMFLOAT4 colorTint;
	float time;
	DirectX::XMFLOAT3 cameraPos;
	float padding;
	DirectX::XMFLOAT2 scale;
	DirectX::XMFLOAT2 offset;
	DirectX::XMFLOAT3 ambientColor;


};