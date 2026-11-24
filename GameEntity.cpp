#include "GameEntity.h"

GameEntity::GameEntity(Mesh givenMesh, Materials givenMat) {
	meshPointer = std::make_shared<Mesh>(givenMesh);
	material = std::make_shared<Materials>(givenMat);
}

std::shared_ptr<Mesh> GameEntity::GetMesh() {
	return meshPointer;
}

Transform* GameEntity::GetTransform() {
	return &objectTransform;
}

std::shared_ptr<Materials> GameEntity::GetMaterial()
{
	return material;
}

void GameEntity::SetMaterial(std::shared_ptr<Materials> givenMaterial)
{
	material = givenMaterial;
}

