// LoadAllModels.cpp
// MM 2026

#include "../Titan.h"
#include "../Asset Managers/Model/ModelManager.h"

void Titan::LoadAllModels()
{
	ModelManager::loadModel("pModelAxis", "Axis.azul");
	ModelManager::loadModel("pModelSpaceFrigate", "space_frigate.azul");
	ModelManager::loadModel("pModelPlane", 400, 2, 2);
	ModelManager::loadModel("pModelSphere", Model::PreMadeModels::UnitSphere);

	ModelManager::loadModel("pHouseTmp", "Cottage.azul");
	ModelManager::loadModel("pEnemyTmp", "pyramid.azul");

	ModelManager::loadModel("pTankTmp", "meshytank.azul");
	ModelManager::loadModel("pBattleFloorTmp", 200, 2, 2);
	ModelManager::loadModel("pCubeTmp", Model::PreMadeModels::UnitBox_WF);
	ModelManager::loadModel("pUFOTmp", "ufo.azul");
	ModelManager::loadModel("pBulletTmp", Model::PreMadeModels::UnitSphere);
	ModelManager::loadModel("pDiamondTmp", Model::PreMadeModels::UnitEgg);
	ModelManager::loadModel("pSkullTmp", "CraneoFBX.azul");
	ModelManager::loadModel("pDogTmp", "uploads_files_5388322_corgi_HP.azul");

	ModelManager::loadModel("pBSphereTmp", Model::PreMadeModels::UnitSphere);

}