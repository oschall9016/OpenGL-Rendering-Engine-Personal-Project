#pragma once

#include "Tilemap.h"
#include "Slope.h"

#include "Texture.h"
#include "Shader.h"

#include "Renderer.h"
#include "Camera.h"

#include "Model.h"

#include "component_Transform.h"

#include <vector>
#include <memory>
#include <string>

class GameMap
{
public:
	GameMap(std::string mapName, Tilemap tilemap, std::shared_ptr<Texture> tileSheet);
	GameMap(std::string mapName, Tilemap tilemap, std::shared_ptr<Texture> tileSheet, std::string mapPath);
	~GameMap();

	Tilemap& GetTilemap();
	const std::string& GetMapName() const;  

	void SetTileHeight(int x, int z, float height);
	void SetSlope(int x, int z, bool removeSlope, Rotate_Direction direction = Rotate_Direction::UP);

	void DrawGameMap(Renderer& renderer, Camera& camera) const;

	void AddMapModel(std::shared_ptr<Model> model, component_Transform transform);

private:

	void ReadMapFromFile(std::string mapPath);
	void InitInstancedMapData();

	glm::mat4 createTileModelMat(int x, int z, float height) const;
	glm::mat4 createSlopeModelMat(int x, int z, float height) const;

	void createPosTexBuffer(unsigned int& posVBO, unsigned int& texVBO, std::vector<glm::mat4>& posMats, std::vector<float>& texIDs);

	std::string mapName;

	Tilemap tilemap;
	
	std::shared_ptr<Model> quad;
	std::shared_ptr<Model> slopeQuad;

	std::shared_ptr<Shader> tileShader;
	std::shared_ptr<Shader> modelShader;
	
	std::vector<std::shared_ptr<Model>> mapModels;
	std::vector<component_Transform> mapModelTransforms;

	std::vector<glm::mat4> tileModelMats;
	std::vector<float> tileTextureIds;

	std::vector<glm::mat4> slopeModelMats;
	std::vector<float> slopeTextureIds;

	unsigned int tileModelMatVBO;
	unsigned int textureVBO;

	unsigned int slopeModelMatVBO;
	unsigned int slopeTextureVBO;

};