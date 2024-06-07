#include "pch.h"
#include "Game.h"
#include "UI.h"
#include "utils.h"
#include "Goomba.h"
#include "Piranha.h"
#include <fstream>
#include "Paragoomba.h"
#include "TextureManager.h"
Game::Game( const Window& window ) 
	:BaseGame{ window }
{
	Initialize();
}

Game::~Game( )
{
	Cleanup( );
}



void Game::Initialize( )
{
	InitTextures();

	SoundManager::getInstance().PlayBackground();
	UI::getInstance().SetTexturse(m_pTextureManager->GetTexture(SpriteSheet::UI));

	m_pCamera = new Camera{GetViewPort().width,GetViewPort().height};
	SVGParser::GetVerticesFromSvgFile("Stage 1-2.svg", m_MapVertices);
	m_pPlayer = new Mario{Point2f{20.f,500.f},m_MapVertices , m_pTextureManager->GetTexture(SpriteSheet::mario)};

	m_pBlocks.reserve(40);
	
	GetBlocksFromCSVFile("blocks.csv", m_pBlocks);
	GetEnemiesFromCSVFile("enemies.csv", m_pEnemies);
}

void Game::InitTextures()
{
	m_pTextureManager = new TextureManager{};
	m_pMapTexture = new Texture{ "Stage 1-2.png" };
	Block block{Block::BlockType::coin,ItemType::empty,Point2f{}};
	block.SetTexture(m_pTextureManager->GetTexture(SpriteSheet::blocks),m_pTextureManager->GetTexture(SpriteSheet::items));
	Goomba enemy{ Point2f{},Vector2f{}};
	enemy.SetTexture(m_pTextureManager->GetTexture(SpriteSheet::enemies));
	Fireball fireball{ Point2f{} };
	fireball.SetTexture(m_pTextureManager->GetTexture(SpriteSheet::fireball));
}

bool Game::GetBlocksFromCSVFile(const std::string& filePath, std::vector<Block*>& blockVector)
{
	std::ifstream cvsStream(filePath.c_str());

	if (!cvsStream)
	{
		std::cerr << "Game::GetBlocksFromCSVFile(..), failed to load blocks from file " << filePath << std::endl;
		return false;
	}
	std::string cvsLine;
	std::string cvsValue;

	getline(cvsStream, cvsLine);

	while (!cvsStream.eof())
	{
		Block::BlockType blockType{};
		ItemType itemType{};
		Point2f pos{};

		getline(cvsStream, cvsLine);
		std::istringstream lineStream{ cvsLine };

		getline(lineStream, cvsValue, ';');

		if (cvsValue == "coin")
		{
			blockType = Block::BlockType::coin;
		}
		else if (cvsValue == "brick")
		{
			blockType = Block::BlockType::brick;
		}
		else if (cvsValue == "note")
		{
			blockType = Block::BlockType::note;
		}
		else if (cvsValue == "lucky")
		{
			blockType = Block::BlockType::lucky;
		}
		else if (cvsValue == "empty")
		{
			blockType = Block::BlockType::empty;
		}
		else
		{
			std::cout << "Failed to load correct type of block\n";
			blockType = Block::BlockType::none;
		}

		getline(lineStream, cvsValue, ';');

		if (cvsValue == "mushroom")
		{
			itemType = ItemType::mushroom;
		}
		else if (cvsValue == "star")
		{
			itemType = ItemType::star;
		}
		else if (cvsValue == "pow")
		{
			itemType = ItemType::pow;
		}
		else if (cvsValue == "leaf")
		{
			itemType = ItemType::leaf;
		}
		else if (cvsValue == "empty")
		{
			itemType = ItemType::empty;
		}

		getline(lineStream, cvsValue, ';');
		pos.x = std::stof(cvsValue);
		getline(lineStream, cvsValue);
		pos.y = m_pMapTexture->GetHeight() - std::stof(cvsValue);

		blockVector.push_back(new Block{ blockType,itemType,pos });
	}
	return true;
}

bool Game::GetEnemiesFromCSVFile(const std::string& filePath, std::vector<Enemy*>& enemyVector)
{
	std::ifstream cvsStream(filePath.c_str());

	if (!cvsStream)
	{
		std::cerr << "Game::GetEnemiesFromCSVFile(..), failed to load enemies from file " << filePath << std::endl;
		return false;
	}
	std::string cvsLine;
	std::string cvsValue;

	getline(cvsStream, cvsLine);

	while (!cvsStream.eof())
	{
		Point2f pos{};
		Vector2f velocity{};

		getline(cvsStream, cvsLine);
		std::istringstream lineStream{ cvsLine };

		getline(lineStream, cvsValue, ';');

		if (cvsValue == "goomba")
		{
			getline(lineStream, cvsValue, ';');
			pos.x = std::stof(cvsValue);
			getline(lineStream, cvsValue, ';');
			pos.y = m_pMapTexture->GetHeight() - std::stof(cvsValue);
			getline(lineStream, cvsValue, ';');
			velocity.x = std::stof(cvsValue);
			getline(lineStream, cvsValue);
			velocity.y = std::stof(cvsValue);

			enemyVector.push_back(new Goomba{ pos,velocity });
		}
		else if (cvsValue == "paragoomba")
		{
			getline(lineStream, cvsValue, ';');
			pos.x = std::stof(cvsValue);
			getline(lineStream, cvsValue, ';');
			pos.y = m_pMapTexture->GetHeight() - std::stof(cvsValue);
			getline(lineStream, cvsValue, ';');
			velocity.x = std::stof(cvsValue);
			getline(lineStream, cvsValue);
			velocity.y = std::stof(cvsValue);

			enemyVector.push_back(new Paragoomba{ pos,velocity });
		}
		else if (cvsValue == "piranha")
		{
			getline(lineStream, cvsValue, ';');
			pos.x = std::stof(cvsValue);
			getline(lineStream, cvsValue, ';');
			pos.y = m_pMapTexture->GetHeight() - std::stof(cvsValue);
			enemyVector.push_back(new Piranha{ pos});
		}
		else
		{
			std::cout << "Failed to load to correct EnemyType\n";
		}
	}
	return true;
}

void Game::Cleanup( )
{
	delete m_pMapTexture;
	delete m_pCamera;
	delete m_pPlayer;
	for (Block* blocks : m_pBlocks)
	{
		delete blocks;
	}
	for (Enemy* enemies : m_pEnemies)
	{
		delete enemies;
	}
	delete m_pTextureManager;
	m_pBlocks.clear();
	m_pEnemies.clear();
}

void Game::Update( float elapsedSec )
{
	if (!m_IsPauzed)
	{
		const Uint8* pStates = SDL_GetKeyboardState(nullptr);
		m_pPlayer->Update(elapsedSec, pStates, m_pBlocks, m_pEnemies);
		for (Block* blocks : m_pBlocks)
		{
			blocks->Update(elapsedSec, m_MapVertices);
		}
		for (Enemy* enemies : m_pEnemies)
		{
			enemies->Update(elapsedSec);
			if (enemies->GetEnemyType() == Enemy::EnemyType::Goomba)
			{
				static_cast<Goomba*>(enemies)->CalcMapCollision(m_MapVertices);
			}
			if (enemies->GetEnemyType() == Enemy::EnemyType::Piranha)
			{
				static_cast<Piranha*>(enemies)->Aim(m_pPlayer->GetPos());
			}
			if (enemies->GetEnemyType() == Enemy::EnemyType::Paragoomba)
			{
				static_cast<Paragoomba*>(enemies)->CalcMapCollision(m_MapVertices);
			}
		}
		UI::getInstance().Update(elapsedSec);
		if (!m_pPlayer->IsAlive() or m_pPlayer->GetPos().y < -10)
		{
			DeathAccSec += elapsedSec;
			if (DeathAccSec > 5.f)
			{
				DeathAccSec = 0.f;
				UI::getInstance().Reset();
				Cleanup();
				Initialize();
			}
		}
		if (utils::IsPointInRect(m_pPlayer->GetPos(), Rectf{2683.f,m_pMapTexture->GetHeight() - 331.f,26,26}))
		{
			m_IsCompleted = true;
			SoundManager::getInstance().StopAll();
			SoundManager::getInstance().PlayEffect(SoundManager::SoundEffects::victory);
		}
	}	
}

void Game::Draw() const
{
	ClearBackground();
	
	m_pCamera->Aim(m_pMapTexture->GetWidth(), m_pMapTexture->GetHeight() / 2, m_pPlayer->GetPos());
		m_pMapTexture->Draw();
		for (Block* blocks : m_pBlocks)
		{
			blocks->Draw();
		}
		for (Enemy* enemies : m_pEnemies)
		{
			enemies->Draw();
		}
		m_pPlayer->Draw();
		if (m_pPlayer->IsDebugging())
		{
			utils::SetColor(Color4f{ 1.f,0.f,0.f,1.f });
			for (std::vector<Point2f> vertices : m_MapVertices)
			{
				utils::DrawPolygon(vertices, false);
			}
			for (Block* blocks : m_pBlocks)
			{
				blocks->DrawCollision();
			}
			for (Enemy* enemies : m_pEnemies)
			{
				enemies->DrawCollision();
			}
		}
		UI::getInstance().DrawPopUp();
	m_pCamera->Reset();
	UI::getInstance().DrawUI();
	if (m_IsPauzed)
	{
		UI::getInstance().DrawPauze();
	}
	if (!m_pPlayer->IsAlive() or m_pPlayer->GetPos().y < -10)
	{
		Texture GameOver{ "Game Over", "font.ttf",50,Color4f{1.f,0.f,0.f,1.f} };
		GameOver.Draw(Rectf{ (GetViewPort().width - GameOver.GetWidth()) / 2,GetViewPort().height / 2,GameOver.GetWidth(),GameOver.GetHeight() });
	}
	if (m_IsCompleted)
	{
		m_pTextureManager->GetTexture(SpriteSheet::titlescreen)->Draw(Rectf{ 0.f,0.f,GetViewPort().width,GetViewPort().height },Rectf{ 258.f,0.f,256.f,224.f });
		Texture Victory{ "Completed", "font.ttf",50,Color4f{0.f,1.f,0.f,1.f} };
		Victory.Draw(Rectf{ (GetViewPort().width - Victory.GetWidth()) / 2,GetViewPort().height / 2,Victory.GetWidth(),Victory.GetHeight() });
	}
}
void Game::ProcessKeyDownEvent( const SDL_KeyboardEvent & e )
{
	if (e.keysym.sym == SDLK_p)
	{
		m_IsPauzed = !m_IsPauzed;
		if (m_IsPauzed)
		{
			SoundManager::getInstance().PauzeAll();
		}
		else
		{
			SoundManager::getInstance().ResumeAll();
		}
	}
	if (e.keysym.sym == SDLK_u)
	{
		SoundManager::getInstance().ChangeVolume(10);
	}
	if (e.keysym.sym == SDLK_j)
	{
		SoundManager::getInstance().ChangeVolume(-10);
	}
}

void Game::ProcessKeyUpEvent( const SDL_KeyboardEvent& e )
{
	//std::cout << "KEYUP event: " << e.keysym.sym << std::endl;
	//switch ( e.keysym.sym )
	//{
	//case SDLK_LEFT:
	//	//std::cout << "Left arrow key released\n";
	//	break;
	//case SDLK_RIGHT:
	//	//std::cout << "`Right arrow key released\n";
	//	break;
	//case SDLK_1:
	//case SDLK_KP_1:
	//	//std::cout << "Key 1 released\n";
	//	break;
	//}
}

void Game::ProcessMouseMotionEvent( const SDL_MouseMotionEvent& e )
{
	//std::cout << "MOUSEMOTION event: " << e.x << ", " << e.y << std::endl;
}

void Game::ProcessMouseDownEvent( const SDL_MouseButtonEvent& e )
{
	//std::cout << "MOUSEBUTTONDOWN event: ";
	//switch ( e.button )
	//{
	//case SDL_BUTTON_LEFT:
	//	std::cout << " left button " << std::endl;
	//	break;
	//case SDL_BUTTON_RIGHT:
	//	std::cout << " right button " << std::endl;
	//	break;
	//case SDL_BUTTON_MIDDLE:
	//	std::cout << " middle button " << std::endl;
	//	break;
	//}
	
}

void Game::ProcessMouseUpEvent( const SDL_MouseButtonEvent& e )
{
	//std::cout << "MOUSEBUTTONUP event: ";
	//switch ( e.button )
	//{
	//case SDL_BUTTON_LEFT:
	//	std::cout << " left button " << std::endl;
	//	break;
	//case SDL_BUTTON_RIGHT:
	//	std::cout << " right button " << std::endl;
	//	break;
	//case SDL_BUTTON_MIDDLE:
	//	std::cout << " middle button " << std::endl;
	//	break;
	//}
}

void Game::ClearBackground( ) const
{
	glClearColor( 0.0f, 0.0f, 0.0f, 1.0f );
	glClear( GL_COLOR_BUFFER_BIT );
}
