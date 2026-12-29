// LoadAllShaders.cpp
// MM 2026

#include "../Titan.h"
#include "../Asset Managers/Shaders/ShaderManager.h"

void Titan::LoadAllShaders()
{
	ShaderManager::loadShaders("pShaderObject_texture", "textureFlatRender");
	ShaderManager::loadShaders("pShaderObject_textureLight", "textureLightRender");
	ShaderManager::loadShaders("pShaderObject_constantColor", "colorConstantRender");
	ShaderManager::loadShaders("pShaderObject_colorNoTexture", "colorNoTextureRender");
}