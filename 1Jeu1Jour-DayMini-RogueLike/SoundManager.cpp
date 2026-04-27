#include "SoundManager.h"
#include <iostream>

bool SoundManager::init(int frequency, int channels, int chunkSize)
{
	if (Mix_OpenAudio(frequency, MIX_DEFAULT_FORMAT, channels, chunkSize) != 0) {
		std::cerr << "Mix_OpenAudio error: " << Mix_GetError() << std::endl;
		return false;
	}
	return true;
}

void SoundManager::clean()
{
	for (auto& item : m_sounds) Mix_FreeChunk(item.second);
	for (auto& item : m_music) Mix_FreeMusic(item.second);
	m_sounds.clear();
	m_music.clear();
	Mix_CloseAudio();
}

bool SoundManager::loadSound(const std::string& id, const std::string& path)
{
	Mix_Chunk* chunk = Mix_LoadWAV(path.c_str());
	if (!chunk) {
		std::cerr << "Mix_LoadWAV error (" << path << "): " << Mix_GetError() << std::endl;
		return false;
	}
	m_sounds[id] = chunk;
	return true;
}

void SoundManager::playSound(const std::string& id, int loops)
{
	auto it = m_sounds.find(id);
	if (it != m_sounds.end())
		Mix_PlayChannel(-1, it->second, loops);
}

bool SoundManager::loadMusic(const std::string& id, const std::string& path)
{
	Mix_Music* music = Mix_LoadMUS(path.c_str());
	if (!music) {
		std::cerr << "Mix_LoadMUS error (" << path << "): " << Mix_GetError() << std::endl;
		return false;
	}
	m_music[id] = music;
	return true;
}

void SoundManager::playMusic(const std::string& id, int loops)
{
	auto it = m_music.find(id);
	if (it != m_music.end())
		Mix_PlayMusic(it->second, loops);
}

void SoundManager::stopMusic()
{
	Mix_HaltMusic();
}

void SoundManager::setMusicVolume(int volume)
{
	Mix_VolumeMusic(volume);
}
