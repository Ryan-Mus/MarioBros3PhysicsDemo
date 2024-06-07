#include "pch.h"
#include "SoundManager.h"

SoundManager& SoundManager::getInstance()
{
    static SoundManager instance;
    return instance;
}

SoundManager::SoundManager() 
{
    m_Jump = new SoundEffect("Sounds/jump.wav");
    m_Coin = new SoundEffect("Sounds/coin.wav");
    m_Stomp = new SoundEffect("Sounds/stomp.wav");
    m_PowerDown = new SoundEffect("Sounds/power-down.wav");
    m_PowerUp = new SoundEffect("Sounds/power-up.wav");
    m_Victory = new SoundEffect("Sounds/victory.wav");
    m_Lost = new SoundEffect("Sounds/player_down.wav");

    m_Background = new SoundStream("Sounds/background.mp3");
}

SoundManager::~SoundManager() 
{
    delete m_Jump;
    delete m_Coin;
    delete m_Stomp;
    delete m_PowerDown;
    delete m_PowerUp;
    delete m_Victory;
    delete m_Lost;
    delete m_Background;
}

void SoundManager::StopAll()
{
    m_Background->Stop();
    m_Jump->StopAll();
}

void SoundManager::PauzeAll()
{
    m_Jump->PauseAll();
    m_Background->Pause();
}

void SoundManager::ResumeAll() 
{
    m_Jump->ResumeAll();
    m_Background->Resume();
}

void SoundManager::ChangeVolume(int change) 
{
    m_Jump->SetVolume(m_Jump->GetVolume() + change);
    m_Coin->SetVolume(m_Coin->GetVolume() + change);
    m_Stomp->SetVolume(m_Stomp->GetVolume() + change);
    m_PowerDown->SetVolume(m_PowerDown->GetVolume() + change);
    m_PowerUp->SetVolume(m_PowerUp->GetVolume() + change);
    m_Victory->SetVolume(m_Victory->GetVolume() + change);
    m_Lost->SetVolume(m_Lost->GetVolume() + change);
    m_Background->SetVolume(m_Background->GetVolume() + change);
}

void SoundManager::PlayEffect(const SoundEffects& effect) 
{
    switch (effect) {
    case SoundEffects::jump:
        m_Jump->Play(false);
        break;
    case SoundEffects::coin:
        m_Coin->Play(false);
        break;
    case SoundEffects::stomp:
        m_Stomp->Play(false);
        break;
    case SoundEffects::powerDown:
        m_PowerDown->Play(false);
        break;
    case SoundEffects::powerUp:
        m_PowerUp->Play(false);
        break;
    case SoundEffects::victory:
        m_Victory->Play(false);
        break;
    case SoundEffects::lost:
        m_Lost->Play(false);
        break;
    default:
        break;
    }
}

void SoundManager::StopBackground()
{
    m_Background->Stop();
}

void SoundManager::PlayBackground() {
    m_Background->Play(true);
}
