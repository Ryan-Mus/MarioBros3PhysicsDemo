#pragma once
#include "BaseGame.h"
#include "SVGParser.h"
#include "Texture.h"
#include "Camera.h"
#include <iostream>
#include "Mario.h"
#include "Block.h"
#include "Enemy.h"
#include "TextureManager.h"
#include "SoundManager.h"
class Game : public BaseGame
{
public:
	explicit Game( const Window& window );
	Game(const Game& other) = delete;
	Game& operator=(const Game& other) = delete;
	Game( Game&& other) = delete;
	Game& operator=(Game&& other) = delete;
	// http://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rh-override
	~Game();

	void Update( float elapsedSec ) override;
	void Draw( ) const override;

	// Event handling
	void ProcessKeyDownEvent( const SDL_KeyboardEvent& e ) override;
	void ProcessKeyUpEvent( const SDL_KeyboardEvent& e ) override;
	void ProcessMouseMotionEvent( const SDL_MouseMotionEvent& e ) override;
	void ProcessMouseDownEvent( const SDL_MouseButtonEvent& e ) override;
	void ProcessMouseUpEvent( const SDL_MouseButtonEvent& e ) override;

private:
	std::vector<std::vector<Point2f>> m_MapVertices;
	std::vector<Block*>m_pBlocks;
	std::vector<Enemy*>m_pEnemies;
	Texture* m_pMapTexture;
	Camera* m_pCamera;
	Mario* m_pPlayer;
	TextureManager* m_pTextureManager;

	bool m_IsPauzed{ false };
	bool m_IsCompleted{ false };
	float DeathAccSec{};
	// FUNCTIONS
	void Initialize();
	void InitTextures();
	bool GetBlocksFromCSVFile(const std::string& filepath ,std::vector<Block*>& blockVector);
	bool GetEnemiesFromCSVFile(const std::string& filepath, std::vector<Enemy*>& blockVector);
	void Cleanup( );
	void ClearBackground( ) const;
};