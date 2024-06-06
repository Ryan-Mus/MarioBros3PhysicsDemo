#include "pch.h"
#include "Game.h"
#include "UI.h"
#include "utils.h"
#include "Goomba.h"
#include "Piranha.h"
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

	float mapHeight{ m_pMapTexture->GetHeight() };
	
	m_pBlocks.reserve(40);
	
	m_pBlocks.push_back(new Block{ Block::BlockType::lucky,ItemType::mushroom,Point2f{576.f,mapHeight - 352.f}});
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1056.f,mapHeight - 303.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1072.f,mapHeight - 303.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1088.f,mapHeight - 352.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1104.f,mapHeight - 352.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1120.f,mapHeight - 352.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1120.f,mapHeight - 288.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1136.f,mapHeight - 288.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::coin,ItemType::empty,Point2f{1152.f,mapHeight - 288.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::brick,ItemType::empty,Point2f{1184.f,mapHeight - 384.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::brick,ItemType::pow,Point2f{1200.f,mapHeight - 384.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::note,ItemType::empty,Point2f{1488.f,mapHeight - 288.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::note,ItemType::leaf,Point2f{1536.f,mapHeight - 288.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::note,ItemType::empty,Point2f{1808.f,mapHeight - 336.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::note,ItemType::empty,Point2f{1856.f,mapHeight - 320.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::note,ItemType::empty,Point2f{1904.f,mapHeight - 304.f} });
	m_pBlocks.push_back(new Block{ Block::BlockType::lucky,ItemType::star,Point2f{2128.f,mapHeight - 352.f} });
	
	m_pEnemies.reserve(40);
	m_pEnemies.push_back(new Goomba{ Point2f{600.f,mapHeight-400.f},Vector2f{-35.f,0.f} });
	m_pEnemies.push_back(new Goomba{ Point2f{1320.f,mapHeight - 360.f},Vector2f{-35.f,0.f} });
	m_pEnemies.push_back(new Goomba{ Point2f{1360.f,mapHeight - 290.f},Vector2f{-35.f,0.f} });
	m_pEnemies.push_back(new Goomba{ Point2f{1740.f,mapHeight - 390.f},Vector2f{-35.f,0.f} });
	m_pEnemies.push_back(new Goomba{ Point2f{1700.f,mapHeight - 355.f},Vector2f{-35.f,0.f} });
	m_pEnemies.push_back(new Goomba{ Point2f{2020.f,mapHeight - 400.f},Vector2f{-35.f,0.f} });

	m_pEnemies.push_back(new Paragoomba{ Point2f{940.f,mapHeight - 350.f},Vector2f{-35.f,0.f} });
	m_pEnemies.push_back(new Paragoomba{ Point2f{1570.f,mapHeight - 335.f},Vector2f{-35.f,0.f} });
	m_pEnemies.push_back(new Paragoomba{ Point2f{2600.f,mapHeight - 415.f},Vector2f{-35.f,0.f} });


	m_pEnemies.push_back(new Piranha{ Point2f{1191.f,mapHeight - 304.f} });
	m_pEnemies.push_back(new Piranha{ Point2f{1768.f,mapHeight - 384.f} });
	m_pEnemies.push_back(new Piranha{ Point2f{2072.f,mapHeight - 400.f} });
	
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
