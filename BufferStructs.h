#pragma once
#include <DirectXMath.h>

//C++ vertex shader struct
struct VertexShaderData {
	DirectX::XMFLOAT4X4 world;

	DirectX::XMFLOAT4X4 viewMatrix;
	DirectX::XMFLOAT4X4 projectionMatrix;
};

struct PixelShaderData {
	DirectX::XMFLOAT4 colorTint;
	float time;

	DirectX::XMFLOAT2 scale;
	DirectX::XMFLOAT2 offset;
};