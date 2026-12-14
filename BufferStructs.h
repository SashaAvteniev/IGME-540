#pragma once
#include <DirectXMath.h>
#include "Lights.h";
#include <vector>
//C++ vertex shader struct
struct VertexShaderData {
	DirectX::XMFLOAT4X4 world;

	DirectX::XMFLOAT4X4 viewMatrix;
	DirectX::XMFLOAT4X4 projectionMatrix;
	DirectX::XMFLOAT4X4 worldInvTranspose;
};

struct PixelShaderData {


	DirectX::XMFLOAT3 cameraPos;
	DirectX::XMFLOAT3 ambientColor;
	std::vector<Light> lights;

};