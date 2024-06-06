#include "pch.h"
#include "TextureManager.h"

TextureManager::TextureManager()
{
	m_Mario = new Texture{"Mario&LuigiSpritesheet.png"};
	m_Enemies = new Texture{ "Enemies.png" };
	m_Fireball = new Texture{ "FireBall.png" };
	m_StageTiles = new Texture{ "Stage Tiles.png" };
	m_Blocks = new Texture{ "Stage Tiles.png" };
	m_Items = new Texture{ "Items.png" };
	m_TitleScreen = new Texture{ "Title Screen.png" };
	m_UI = new Texture{ "UI.png" };
}

TextureManager::~TextureManager()
{
	delete m_Mario;
	delete m_Enemies;
	delete m_Fireball;
	delete m_StageTiles;
	delete m_Blocks;
	delete m_Items;
	delete m_TitleScreen;
	delete m_UI;
}

Texture* TextureManager::GetTexture(const SpriteSheet& spritesheet)
{
	switch (spritesheet)
	{
	case SpriteSheet::mario:
		return m_Mario;
		break;
	case SpriteSheet::enemies:
		return m_Enemies;
		break;
	case SpriteSheet::fireball:
		return m_Fireball;
		break;
	case SpriteSheet::stagetile:
		return m_StageTiles;
		break;
	case SpriteSheet::blocks:
		return m_Blocks;
		break;
	case SpriteSheet::items:
		return m_Items;
		break;
	case SpriteSheet::titlescreen:
		return m_TitleScreen;
		break;
	case SpriteSheet::UI:
		return m_UI;
		break;
	}
	return nullptr;
}
