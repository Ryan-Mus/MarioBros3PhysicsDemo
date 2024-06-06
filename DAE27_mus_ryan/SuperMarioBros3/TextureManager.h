#pragma once
#include "Texture.h"

enum class SpriteSheet
{
	mario,
	enemies,
	fireball,
	stagetile,
	blocks,
	items,
	titlescreen,
	UI
};

class TextureManager
{
public:

	explicit TextureManager();
	~TextureManager();
	explicit TextureManager(const TextureManager& other) = delete;
	explicit TextureManager(TextureManager&& other) = delete;
	TextureManager& operator=(const TextureManager& other) = delete;
	TextureManager& operator=(TextureManager&& other) = delete;

	Texture* GetTexture(const SpriteSheet&);
private:
	Texture* m_Mario;
	Texture* m_Enemies;
	Texture* m_Fireball;
	Texture* m_StageTiles;
	Texture* m_Blocks;
	Texture* m_Items;
	Texture* m_TitleScreen;
	Texture* m_UI;
};

