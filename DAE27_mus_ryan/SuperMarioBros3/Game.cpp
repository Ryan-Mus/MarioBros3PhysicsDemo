#include "pch.h"
#include "Game.h"
#include "utils.h"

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
	m_pMapTexture = new Texture{ "Stage 1-2.png" };
	m_pCamera = new Camera{GetViewPort().width,GetViewPort().height};
	m_pPlayer = new Mario{ nullptr,Point2f{20.f,500.f} };
	SVGParser::GetVerticesFromSvgFile("Stage 1-2.svg", m_MapVertices);
}

void Game::Cleanup( )
{
	delete m_pMapTexture;
	delete m_pCamera;
	delete m_pPlayer;
}

void Game::Update( float elapsedSec )
{
	const Uint8 *pStates = SDL_GetKeyboardState( nullptr );
	m_pPlayer->Update(elapsedSec, m_MapVertices, pStates);
}

void Game::Draw() const
{
	ClearBackground();
	
	utils::SetColor(Color4f{ 1.f,0.f,0.f,1.f });
	
	
	glPushMatrix();
	{
		//glScalef(2.f, 2.f, 1.f);
		m_pCamera->Aim(m_pMapTexture->GetWidth(), m_pMapTexture->GetHeight(), m_pPlayer->GetPos());
		m_pMapTexture->Draw();
		for (std::vector<Point2f> vertices : m_MapVertices)
		{
			utils::DrawPolygon(vertices);
		}
		m_pPlayer->Draw();
		m_pCamera->Reset();
	}
	glPopMatrix();
	
	
	
	
}
void Game::ProcessKeyDownEvent( const SDL_KeyboardEvent & e )
{
	//std::cout << "KEYDOWN event: " << e.keysym.sym << std::endl;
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
