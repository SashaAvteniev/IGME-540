#pragma once
#include "Transform.h"
#include "Mesh.h"
#include "Materials.h"
#include <DirectXMath.h>
#include <memory>
class GameEntity {
public:
	Transform objectTransform;
	std::shared_ptr<Mesh> meshPointer;
	std::shared_ptr<Materials> material;

	GameEntity(Mesh givenMesh, Materials givenMat);

	std::shared_ptr<Mesh> GetMesh();
	Transform* GetTransform();

	std::shared_ptr<Materials> GetMaterial();
	void SetMaterial(std::shared_ptr<Materials> givenMaterial);
};