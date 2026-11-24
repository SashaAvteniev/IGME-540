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

	// Mesh's
	std::shared_ptr<Mesh> baseTriangle;
	std::shared_ptr<Mesh> squareTest;
	std::shared_ptr<Mesh> weirdTest;

	//GameEntities

	std::vector<GameEntity> entities = {};

	
	// Constant Buffers
	ID3D11Buffer* constBuffer;
	VertexShaderData vsData;

	//Camera
	std::vector<std::shared_ptr<Camera>> cameras;
	std::shared_ptr<Camera> currentCamera;

	std::shared_ptr<Materials> firstMaterial;
	std::shared_ptr<Materials> secondMaterial;
	std::shared_ptr<Materials> thirdMaterial;
};

