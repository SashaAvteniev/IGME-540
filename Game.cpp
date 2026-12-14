#include <iostream>
#include "Game.h"
#include "Graphics.h"
#include "Vertex.h"
#include "Input.h"
#include "PathHelpers.h"
#include "Window.h"
#include "Mesh.h"
#include "BufferStructs.h"
#include "GameEntity.h"


#include <DirectXMath.h>
#include <d3d11shadertracing.h>
#include <WICTextureLoader.h>
#include<vector>
// Needed for a helper function to load pre-compiled shader files
#pragma comment(lib, "d3dcompiler.lib")
#include <d3dcompiler.h>

// This code assumes files are in "ImGui" subfolder!
// Adjust as necessary for your own folder structure and project setup
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

// For the DirectX Math library
using namespace DirectX;

// --------------------------------------------------------
// The constructor is called after the window and graphics API
// are initialized but before the game loop begins
// --------------------------------------------------------
Game::Game()
{


	// Helper methods for loading shaders, creating some basic
	// geometry to draw and some simple camera matrices.
	//  - You'll be expanding and/or replacing these later
	LoadShaders();

	MakeDirectionalLight({ 1.0f, 0.0f, 0.0f }, { 0,0,0 }, 1, { 1.0f,0,0 });
	MakeDirectionalLight({ 0.0f, 1.0f, 0.0f }, { 0,0,0 }, 1, { 0,1.0f,0 });
	MakeDirectionalLight({ 0.0f, 0.0f, 1.0f }, { 0,0,0 }, 1, { 0,0,1.0f });

	MakeDirectionalLight({ 0,0,0 }, { 0,0,0 }, 0, { 0,0,0 });
	MakeDirectionalLight({ 0,0,0 }, { 0,0,0 }, 0, { 0,0,0 });
	memcpy(&psData.lights, &lightsArray[0], sizeof(Light) * (int)lightsArray.size());

	ComPtr<ID3D11ShaderResourceView> textureView;

	CreateWICTextureFromFile(Graphics::Device.Get(), 
							 Graphics::Context.Get(),
							FixPath(L"../../Assets/Textures/Bark/Bark016_1K-PNG_Color.png").c_str(),
							0,
							textureView.GetAddressOf());

	ComPtr<ID3D11SamplerState> textureSamplerState;

	D3D11_SAMPLER_DESC sampDsc = {};
	sampDsc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	sampDsc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	sampDsc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	sampDsc.Filter = D3D11_FILTER_ANISOTROPIC;
	sampDsc.MaxAnisotropy = 10;
	sampDsc.MaxLOD = D3D11_FLOAT32_MAX;

	Graphics::Device->CreateSamplerState(&sampDsc, textureSamplerState.GetAddressOf());


	XMFLOAT4 firstColorTint = { 1,1,1,1 };
	firstMaterial = std::make_shared<Materials>(firstColorTint, vertexShader, pixelShader);
	firstMaterial->AddTextureSRV(0, textureView);
	firstMaterial->AddSampler(0, textureSamplerState);

	XMFLOAT4 secondColorTint = { 1,1,1,1 };
	secondMaterial = std::make_shared<Materials>(secondColorTint, vertexShader, pixelShader);
	secondMaterial->AddTextureSRV(0, textureView);
	secondMaterial->AddSampler(0, textureSamplerState);

	XMFLOAT4 thirdColorTint = { 1,1,1,1};
	thirdMaterial = std::make_shared<Materials>(thirdColorTint, vertexShader, pixelShader);
	thirdMaterial->AddTextureSRV(0, textureView);
	thirdMaterial->AddSampler(0, textureSamplerState);

	XMFLOAT4 customShaderTint = { .2f,1,1,1 };
	customMaterial = std::make_shared<Materials>(customShaderTint, vertexShader, customShader);

	uvMaterial = std::make_shared<Materials>(thirdColorTint, vertexShader, UVShader);
	normalMaterial = std::make_shared<Materials>(thirdColorTint, vertexShader, normalShader);


	CreateGeometry();

	// Set initial graphics API state
	//  - These settings persist until we change them
	//  - Some of these, like the primitive topology & input layout, probably won't change
	//  - Others, like setting shaders, will need to be moved elsewhere later
	{
		// Tell the input assembler (IA) stage of the pipeline what kind of
		// geometric primitives (points, lines or triangles) we want to draw.  
		// Essentially: "What kind of shape should the GPU draw with our vertices?"
		Graphics::Context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		// Ensure the pipeline knows how to interpret all the numbers stored in
		// the vertex buffer. For this course, all of your vertices will probably
		// have the same layout, so we can just set this once at startup.
		Graphics::Context->IASetInputLayout(inputLayout.Get());

		// Set the active vertex and pixel shaders
		//  - Once you start applying different shaders to different objects,
		//    these calls will need to happen multiple times per frame
		Graphics::Context->VSSetShader(vertexShader.Get(), 0, 0);
		Graphics::Context->PSSetShader(pixelShader.Get(), 0, 0);

		//Inityialize ImGUi and backends
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGui_ImplWin32_Init(Window::Handle());
		ImGui_ImplDX11_Init(Graphics::Device.Get(), Graphics::Context.Get());

		//Style
		ImGui::StyleColorsDark();
	}

	// Grab the Direct3D 11.1 version of the context for later
	Graphics::Context->QueryInterface<ID3D11DeviceContext1>(Context1.GetAddressOf());
	cbHeapOffsetInBytes = 0;

	cbHeapSizeInBytes = 1000 * 256; // More than enough for now
	// Ensure 256-byte alignment in the event the above calculation changes!
	cbHeapSizeInBytes = (cbHeapSizeInBytes + 255) / 256 * 256;

	D3D11_BUFFER_DESC ringDesc = {};
	ringDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	ringDesc.ByteWidth = cbHeapSizeInBytes;
	ringDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	ringDesc.Usage = D3D11_USAGE_DYNAMIC;
	Graphics::Device->CreateBuffer(&ringDesc, 0, ConstantBufferHeap.GetAddressOf());



	//Camera setup
	XMFLOAT3 startingPositionMain = { 0,0,-1.0f };
	XMFLOAT3 startingPositionAlt = { 0,0,-10.0f };
	std::shared_ptr<Camera> mainCamera = std::make_shared<Camera>(Window::AspectRatio(),startingPositionMain, 90, .01f, 1000, 1,.01f,true);
	std::shared_ptr<Camera> altCamera = std::make_shared<Camera>(Window::AspectRatio(), startingPositionAlt, 45, .01f, 150, 1, .01f, true);

	cameras.push_back(mainCamera);
	cameras.push_back(altCamera);

	currentCamera = cameras[1];
}


// --------------------------------------------------------
// Clean up memory or objects created by this class
// 
// Note: Using smart pointers means there probably won't
//       be much to manually clean up here!
// --------------------------------------------------------
Game::~Game()
{
	// Cleaning up ImGui
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}


// --------------------------------------------------------
// Loads shaders from compiled shader object (.cso) files
// and also created the Input Layout that describes our 
// vertex data to the rendering pipeline. 
// - Input Layout creation is done here because it must 
//    be verified against vertex shader byte code
// - We'll have that byte code already loaded below
// --------------------------------------------------------
void Game::LoadShaders()
{
	// BLOBs (or Binary Large OBjects) for reading raw data from external files
	// - This is a simplified way of handling big chunks of external data
	// - Literally just a big array of bytes read from a file
	ID3DBlob* pixelShaderBlob;
	ID3DBlob* vertexShaderBlob;

	ID3DBlob* uvShaderBlob;
	ID3DBlob* normalShaderBlob;
	ID3DBlob* customShaderBlob;
	// Loading shaders
	//  - Visual Studio will compile our shaders at build time
	//  - They are saved as .cso (Compiled Shader Object) files
	//  - We need to load them when the application starts
	{
		// Read our compiled shader code files into blobs
		// - Essentially just "open the file and plop its contents here"
		// - Uses the custom FixPath() helper from Helpers.h to ensure relative paths
		// - Note the "L" before the string - this tells the compiler the string uses wide characters
		D3DReadFileToBlob(FixPath(L"PixelShader.cso").c_str(), &pixelShaderBlob);
		D3DReadFileToBlob(FixPath(L"VertexShader.cso").c_str(), &vertexShaderBlob);
		D3DReadFileToBlob(FixPath(L"DebugUVsPS.cso").c_str(), &uvShaderBlob);
		D3DReadFileToBlob(FixPath(L"DebugNormalsPS.cso").c_str(), &normalShaderBlob);
		D3DReadFileToBlob(FixPath(L"CustomPS.cso").c_str(), &customShaderBlob);

		// Create the actual Direct3D shaders on the GPU
		Graphics::Device->CreatePixelShader(
			pixelShaderBlob->GetBufferPointer(),	
			pixelShaderBlob->GetBufferSize(),		
			0,										
			pixelShader.GetAddressOf());			

		Graphics::Device->CreateVertexShader(
			vertexShaderBlob->GetBufferPointer(),	// Get a pointer to the blob's contents
			vertexShaderBlob->GetBufferSize(),		// How big is that data?
			0,										// No classes in this shader
			vertexShader.GetAddressOf());			// The address of the ID3D11VertexShader pointer

		Graphics::Device->CreatePixelShader(
			uvShaderBlob->GetBufferPointer(),
			uvShaderBlob->GetBufferSize(),
			0,
			UVShader.GetAddressOf());

		Graphics::Device->CreatePixelShader(
			normalShaderBlob->GetBufferPointer(),
			normalShaderBlob->GetBufferSize(),
			0,
			normalShader.GetAddressOf());

		Graphics::Device->CreatePixelShader(
			customShaderBlob->GetBufferPointer(),
			customShaderBlob->GetBufferSize(),
			0,
			customShader.GetAddressOf());
	}

	// Create an input layout 
	//  - This describes the layout of data sent to a vertex shader
	//  - In other words, it describes how to interpret data (numbers) in a vertex buffer
	//  - Doing this NOW because it requires a vertex shader's byte code to verify against!
	//  - Luckily, we already have that loaded (the vertex shader blob above)
	{
		D3D11_INPUT_ELEMENT_DESC inputElements[3] = {};

		// Set up the first element - a position, which is 3 float values
		inputElements[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;				// Most formats are described as color channels; really it just means "Three 32-bit floats"
		inputElements[0].SemanticName = "POSITION";							// This is "POSITION" - needs to match the semantics in our vertex shader input!
		inputElements[0].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;	// How far into the vertex is this?  Assume it's after the previous element

		// Set up the second element - a color, which is 4 more float values
		inputElements[1].Format = DXGI_FORMAT_R32G32_FLOAT;			// 4x 32-bit floats
		inputElements[1].SemanticName = "TEXCOORD";							// Match our vertex shader input!
		inputElements[1].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;	// After the previous element

		inputElements[2].Format = DXGI_FORMAT_R32G32B32_FLOAT;
		inputElements[2].SemanticName = "NORMAL";
		inputElements[2].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;

		// Create the input layout, verifying our description against actual shader code
		Graphics::Device->CreateInputLayout(
			inputElements,							// An array of descriptions
			3,										// How many elements in that array?
			vertexShaderBlob->GetBufferPointer(),	// Pointer to the code of a shader that uses this layout
			vertexShaderBlob->GetBufferSize(),		// Size of the shader code that uses this layout
			inputLayout.GetAddressOf());			// Address of the resulting ID3D11InputLayout pointer
	}
}


// --------------------------------------------------------
// Creates the geometry we're going to draw
// --------------------------------------------------------
void Game::CreateGeometry()
{
	sphere = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/sphere.obj").c_str());
	GameEntity sphereEntity = GameEntity(*sphere, *firstMaterial);
	entities.push_back(sphereEntity);

	cube = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/cylinder.obj").c_str());
	GameEntity cubeEntity = GameEntity(*cube, *firstMaterial);
	entities.push_back(cubeEntity);

	spiral = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/helix.obj").c_str());
	GameEntity spiralEntity = GameEntity(*spiral, *firstMaterial);
	entities.push_back(spiralEntity);

	//UVShader
	spiralUV = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/helix.obj").c_str());
	GameEntity spiralEntityTwo = GameEntity(*spiralUV, *uvMaterial);
	entities.push_back(spiralEntityTwo);

	sphereUV = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/sphere.obj").c_str());
	GameEntity sphereEntityTwo = GameEntity(*sphereUV, *uvMaterial);
	entities.push_back(sphereEntityTwo);

	cubeUV = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/cube.obj").c_str());
	GameEntity cubeEntityTwo = GameEntity(*cubeUV, *uvMaterial);
	entities.push_back(cubeEntityTwo);

	//NormalShader
	spiralNormal = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/helix.obj").c_str());
	GameEntity spiralEntityThree = GameEntity(*spiralNormal, *normalMaterial);
	entities.push_back(spiralEntityThree);

	sphereNormal = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/sphere.obj").c_str());
	GameEntity sphereEntityThree = GameEntity(*sphereNormal, *normalMaterial);
	entities.push_back(sphereEntityThree);

	cubeNormal = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/cube.obj").c_str());
	GameEntity cubeEntityThree = GameEntity(*cubeNormal, *normalMaterial);
	entities.push_back(cubeEntityThree);

	//CustomShader
	spiralCustom = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/helix.obj").c_str());
	GameEntity spiralEntityFour = GameEntity(*spiralCustom, *customMaterial);
	entities.push_back(spiralEntityFour);

	sphereCustom = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/sphere.obj").c_str());
	GameEntity sphereEntityFour = GameEntity(*sphereCustom, *customMaterial);
	entities.push_back(sphereEntityFour);

	cubeCustom = std::make_shared<Mesh>(FixPath("../../Assets/Meshes/cube.obj").c_str());
	GameEntity cubeEntityFour = GameEntity(*cubeCustom, *customMaterial);
	entities.push_back(cubeEntityFour);
}


// --------------------------------------------------------
// Handle resizing to match the new window size
//  - Eventually, we'll want to update our 3D camera
// --------------------------------------------------------
void Game::OnResize()
{
	for (unsigned int i = 0; i < cameras.size(); i++) {
		cameras[i]->UpdateProjectionMatrix(Window::AspectRatio());
	}
}

void ImGUIUpdate(float deltaTime)
{

	// Feed fresh data to ImGui
	ImGuiIO& io = ImGui::GetIO();
	io.DeltaTime = deltaTime;
	io.DisplaySize.x = (float)Window::Width();
	io.DisplaySize.y = (float)Window::Height();
	// Reset the frame
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
	// Determine new input capture
	Input::SetKeyboardCapture(io.WantCaptureKeyboard);
	Input::SetMouseCapture(io.WantCaptureMouse);
	// Show the demo window
	//ImGui::ShowDemoWindow();
}

void Game::BuildUI() {
	ImGui::Begin("Starter Window");

	ImGui::Text("App Details");
	float framerate = ImGui::GetIO().Framerate;
	ImGui::Text("Frame rate: %f fps", framerate);
	ImGui::Text("Window Client Size: %dx%d", Window::Width(), Window::Height());
	ImGui::ColorEdit4("Background Color", &backgroundColor[0]);

	if (ImGui::Button("Show Demo Window")) {
		showDefault = !showDefault;
	}
	if (showDefault) {
		ImGui::ShowDemoWindow();
	}
	if(ImGui::CollapsingHeader("Rest of work")) {
		ImGui::InputText("Input", starting, IM_ARRAYSIZE(starting));
		ImGui::SliderFloat3("Position", positionVector, -10.0f, 10.0f);
	}
	if (ImGui::CollapsingHeader("ConstBuffer")) {
		ImGui::ColorEdit4("Color Shift", &colorChange[0]);
	}
	if (ImGui::CollapsingHeader("Entities")) {
		if (ImGui::CollapsingHeader("Entity 0")) {
			
			ImGui::DragFloat3("Position##0", &entities[0].GetTransform()->position.x);
			ImGui::DragFloat3("Rotation:Radians##0", &entities[0].GetTransform()->rotation.x);
			ImGui::DragFloat3("Scale##0", &entities[0].GetTransform()->scale.x);
		}
		if (ImGui::CollapsingHeader("Entity 1")) {

			ImGui::DragFloat3("Position##1", &entities[1].GetTransform()->position.x);
			ImGui::DragFloat3("Rotation:Radians##1", &entities[1].GetTransform()->rotation.x);
			ImGui::DragFloat3("Scale##1", &entities[1].GetTransform()->scale.x);
		}
		if (ImGui::CollapsingHeader("Entity 2")) {

			ImGui::DragFloat3("Position##2", &entities[2].GetTransform()->position.x);
			ImGui::DragFloat3("Rotation:Radians##2", &entities[2].GetTransform()->rotation.x);
			ImGui::DragFloat3("Scale##2", &entities[2].GetTransform()->scale.x);
		}
		if (ImGui::CollapsingHeader("Entity 3")) {

			ImGui::DragFloat3("Position##3", &entities[3].GetTransform()->position.x);
			ImGui::DragFloat3("Rotation:Radians##3", &entities[3].GetTransform()->rotation.x);
			ImGui::DragFloat3("Scale##3", &entities[3].GetTransform()->scale.x);
		}
		if (ImGui::CollapsingHeader("Entity 4")) {

			ImGui::DragFloat3("Position##4", &entities[4].GetTransform()->position.x);
			ImGui::DragFloat3("Rotation:Radians##4", &entities[4].GetTransform()->rotation.x);
			ImGui::DragFloat3("Scale##4", &entities[4].GetTransform()->scale.x);
		}
	}
	if (ImGui::CollapsingHeader("Meshes")) {
		if (ImGui::CollapsingHeader("Mesh: Triangle")) {
			ImGui::Text("Triangles: %d", sphere->GetIndexCount()/3);
			ImGui::Text("Vertices:  %d", sphere->GetVertexCount());
			ImGui::Text("Indices:   %d", sphere->GetIndexCount());
		}
		if (ImGui::CollapsingHeader("Mesh: Rectangle")) {
			ImGui::Text("Triangles: %d",  cube->GetIndexCount() / 3);
			ImGui::Text("Vertices:  %d", cube->GetVertexCount());
			ImGui::Text("Indices:   %d", cube->GetIndexCount());
		}
		if (ImGui::CollapsingHeader("Mesh: Weird Shape")) {
			ImGui::Text("Triangles: %d", spiral->GetIndexCount() / 3);
			ImGui::Text("Vertices:  %d", spiral->GetVertexCount());
			ImGui::Text("Indices:   %d", spiral->GetIndexCount());
		}
	}

	if (ImGui::CollapsingHeader("Cameras")) {
		if (ImGui::Button("Camera One")) {
			currentCamera = cameras[0];
		}
		if (ImGui::Button("Camera Two")) {
			currentCamera = cameras[1];
		}
	}
	ImGui:: End();
	

}
void Game::MakeDirectionalLight(DirectX::XMFLOAT3 direction, DirectX::XMFLOAT3 position, float intensity, DirectX::XMFLOAT3 color)
{
	Light newDirectional = {};
	newDirectional.type = 0;
	newDirectional.direction = direction;
	newDirectional.position = position;
	newDirectional.intensity = intensity;
	newDirectional.color = color;

	lightsArray.push_back(newDirectional);
}
void Game::FillAndBindNextConstantBuffer(void* data, unsigned int dataSizeInBytes, D3D11_SHADER_TYPE shaderType, unsigned int registerSlot)
{
	// How much space will we actually need? Each chunk must be
	// a multiple of 256 bytes.
	unsigned int reservationSize = (dataSizeInBytes + 255) / 256 * 256;

	// Does this fit in the remaining space? If not, loop back to
	// the beginning of the ring buffer
	if (cbHeapOffsetInBytes + reservationSize >= cbHeapSizeInBytes)
		cbHeapOffsetInBytes = 0;

	D3D11_MAPPED_SUBRESOURCE map{};
	Graphics::Context->Map(
		ConstantBufferHeap.Get(),
		0,
		D3D11_MAP_WRITE_NO_OVERWRITE,
		0,
		&map);

	// Write into the proper portion of the buffer
	void* uploadAddress = reinterpret_cast<void*>((UINT64)map.pData + cbHeapOffsetInBytes);
	memcpy(uploadAddress, data, dataSizeInBytes);
	Graphics::Context->Unmap(ConstantBufferHeap.Get(), 0);

	// Calculate the binding offset and size as measured in 16-byte constants
	unsigned int firstConstant = cbHeapOffsetInBytes / 16;
	unsigned int numConstants = reservationSize / 16;

	// Bind the buffer to the proper pipeline stage
	switch (shaderType)
	{
	case D3D11_VERTEX_SHADER:
		Context1->VSSetConstantBuffers1(
			registerSlot,
			1,
			ConstantBufferHeap.GetAddressOf(),
			&firstConstant,
			&numConstants);
		break;
	case D3D11_PIXEL_SHADER:
		Context1->PSSetConstantBuffers1(
			registerSlot,
			1,
			ConstantBufferHeap.GetAddressOf(),
			&firstConstant,
			&numConstants);
		break;
	}

	// Offset for the next call
	cbHeapOffsetInBytes += reservationSize;


}
// --------------------------------------------------------
// Update your game here - user input, move objects, AI, etc.
// --------------------------------------------------------
void Game::Update(float deltaTime, float totalTime)
{
	ImGUIUpdate(deltaTime);
	BuildUI();
	// Example input checking: Quit if the escape key is pressed
	if (Input::KeyDown(VK_ESCAPE))
		Window::Quit();

	//Moving objects
	entities[0].GetTransform()->SetPosition(4, 0, 0);
	entities[2].GetTransform()->SetPosition(-4, 0, 0);
	
	entities[3].GetTransform()->SetPosition(4, -3, 0);
	entities[4].GetTransform()->SetPosition(0, -3, 0);
	entities[5].GetTransform()->SetPosition(-4, -3, 0);

	entities[6].GetTransform()->SetPosition(4, -6, 0);
	entities[7].GetTransform()->SetPosition(0, -6, 0);
	entities[8].GetTransform()->SetPosition(-4, -6, 0);

	entities[9].GetTransform()->SetPosition(8, -3, 0);
	entities[10].GetTransform()->SetPosition(12, -3, 0);
	entities[11].GetTransform()->SetPosition(16, -3, 0);

	currentCamera->Update(deltaTime);
}


// --------------------------------------------------------
// Clear the screen, redraw everything, present to the user
// --------------------------------------------------------
void Game::Draw(float deltaTime, float totalTime)
{
	// Frame START
	// - These things should happen ONCE PER FRAME
	// - At the beginning of Game::Draw() before drawing *anything*
	{
		// Clear the back buffer (erase what's on screen) and depth buffer
		const float color[4] = { backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3] };
		Graphics::Context->ClearRenderTargetView(Graphics::BackBufferRTV.Get(),	color);
		Graphics::Context->ClearDepthStencilView(Graphics::DepthBufferDSV.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);
	}

	//Replace with Mesh Draw Calls
	///
	///
	/// 
	/// 
	/// 
	/// 
	/// 
	
	for (int i = 0; i < entities.size(); i++) {
		psData.ambientColor = XMFLOAT3{ 0.1,0.1,0.25 };
		psData.cameraPos = currentCamera->cameraTransform.position;
		FillAndBindNextConstantBuffer(
			&psData,
			sizeof(PixelShaderData),
			D3D11_PIXEL_SHADER,
			0);

		vsData.world = entities[i].objectTransform.world;
		vsData.viewMatrix = currentCamera->GetViewMatrix();
		vsData.projectionMatrix = currentCamera->GetProjectionMatrix();
		vsData.worldInvTranspose = entities[i].objectTransform.GetWorldInverseTransposeMatrix();

		FillAndBindNextConstantBuffer(
			&vsData,
			sizeof(VertexShaderData),
			D3D11_VERTEX_SHADER,
			0);

		Graphics::Context->VSSetShader(entities[i].GetMaterial()->GetVShader().Get(), 0, 0);
		Graphics::Context->PSSetShader(entities[i].GetMaterial()->GetPShader().Get(), 0, 0);
		entities[i].GetMaterial()->BindTexturesAndSamplers();
		entities[i].GetMesh()->Draw();
	}


	//Old



	// Frame END
	// - These should happen exactly ONCE PER FRAME
	// - At the very end of the frame (after drawing *everything*)
	{
		// Present at the end of the frame
		bool vsync = Graphics::VsyncState();
		ImGui::Render(); // Turns this frame’s UI into renderable triangles
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData()); // Draws it to the screen
		Graphics::SwapChain->Present(
			vsync ? 1 : 0,
			vsync ? 0 : DXGI_PRESENT_ALLOW_TEARING);

		// Re-bind back buffer and depth buffer after presenting
		Graphics::Context->OMSetRenderTargets(
			1,
			Graphics::BackBufferRTV.GetAddressOf(),
			Graphics::DepthBufferDSV.Get());
	}


}






