#pragma once
#include "soundstream.h"
#include "SoundEffect.h"

class SoundManager
{
public:
    enum class SoundEffects
    {
        jump,
        coin,
        stomp,
        powerDown,
        powerUp,
        victory,
        lost
    };

    static SoundManager& getInstance();

    void StopAll();
    void PauzeAll();
    void ResumeAll();
    void ChangeVolume(int change);
    void PlayEffect(const SoundEffects& effect);
    void StopBackground();
    void PlayBackground();

private:
    explicit SoundManager();
    ~SoundManager();

    SoundManager(const SoundManager& other) = delete;
    SoundManager(SoundManager&& other) = delete;
    SoundManager& operator=(const SoundManager& other) = delete;
    SoundManager& operator=(SoundManager&& other) = delete;

    SoundEffect* m_Jump;
    SoundEffect* m_Coin;
    SoundEffect* m_Stomp;
    SoundEffect* m_PowerDown;
    SoundEffect* m_PowerUp;
    SoundEffect* m_Victory;
    SoundEffect* m_Lost;

    SoundStream* m_Background;
};
