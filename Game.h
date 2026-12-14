#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <memory>

#include "Mesh.h"
#include "GameEntity.h"
#include "BufferStructs.h"
#include "Camera.h"
#include "Materials.h"

#include <vector>
#include <d3d11shadertracing.h>
#include "Lights.h"
class Game
{
public:
	// Basic OOP setup
	Game();
	~Game();
	Game(const Game&) = delete; // Remove copy constructor
	Game& operator=(const Game&) = delete; // Remove copy-assignment operator

	// Primary functions
	void Update(float deltaTime, float totalTime);
	void Draw(float deltaTime, float totalTime);
	void OnResize();
	void BuildUI();
	void MakeDirectionalLight(DirectX::XMFLOAT3 direction, DirectX::XMFLOAT3 position, float intensity, DirectX::XMFLOAT3 color);

	void FillAndBindNextConstantBuffer(
		void* data,
		unsigned int dataSizeInBytes,
		D3D11_SHADER_TYPE shaderType,
		unsigned int registerSlot);

private:

	//UI manipulatable
	float backgroundColor[4] = { .5,.5,.5,1 };
	bool showDefault = true;
	float positionVector[3] = { 0,0,0 };
	char starting[256] = "Textbox";
	float colorChange[4] = { 0,0,0,0 };
	float offset[3] = { 0,0,0 };

	// Initialization helper methods - feel free to customize, combine, remove, etc.
	void LoadShaders();
	void CreateGeometry();

	// Note the usage of ComPtr below
	//  - This is a smart pointer for objects that abide by the
	//     Component Object Model, which DirectX objects do
	//  - More info here: https://github.com/Microsoft/DirectXTK/wiki/ComPtr


	// Shaders and shader-related constructs
	Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader;
	Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout;

	Microsoft::WRL::ComPtr<ID3D11PixelShader> UVShader;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> normalShader;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> customShader;

	// Mesh's
	std::shared_ptr<Mesh> sphere;
	std::shared_ptr<Mesh> cube;
	std::shared_ptr<Mesh> spiral;

	std::shared_ptr<Mesh> sphereUV;
	std::shared_ptr<Mesh> cubeUV;
	std::shared_ptr<Mesh> spiralUV;

	std::shared_ptr<Mesh> sphereNormal;
	std::shared_ptr<Mesh> cubeNormal;
	std::shared_ptr<Mesh> spiralNormal;

	std::shared_ptr<Mesh> sphereCustom;
	std::shared_ptr<Mesh> cubeCustom;
	std::shared_ptr<Mesh> spiralCustom;

	//GameEntities

	std::vector<GameEntity> entities = {};

	
	// Constant Buffers
	ComPtr<ID3D11Buffer> constBuffer;
	VertexShaderData vsData;
	ComPtr< ID3D11Buffer> pixelConstantBuffer;
	PixelShaderData psData;

	//Camera
	std::vector<std::shared_ptr<Camera>> cameras;
	std::shared_ptr<Camera> currentCamera;

	std::shared_ptr<Materials> firstMaterial;
	std::shared_ptr<Materials> secondMaterial;
	std::shared_ptr<Materials> thirdMaterial;
	std::shared_ptr<Materials> customMaterial;

	std::shared_ptr<Materials> uvMaterial;
	std::shared_ptr<Materials> normalMaterial;

	//Ring Buffer setup
	// 
	// The D3D11.1 version of the Context object
	ComPtr<ID3D11DeviceContext1> Context1;
	// The one and only very large constant buffer (our GPU memory "heap")
	ComPtr<ID3D11Buffer> ConstantBufferHeap;
	// Size of the constant buffer heap (measured in bytes)
	unsigned int cbHeapSizeInBytes;
	// Position of the next unused portion of the heap
	unsigned int cbHeapOffsetInBytes;

	DirectX::XMFLOAT3 ambientColor;

	std::vector<Light> lightsArray;
};

