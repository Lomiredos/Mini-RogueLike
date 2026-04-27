#pragma once
#include <SDL_mixer.h>
#include <string>
#include <unordered_map>

//chopper d'un projet
class SoundManager
{
public:
	static SoundManager& getInstance() { static SoundManager instance; return instance; }

	bool init(int frequency = 44100, int channels = 2, int chunkSize = 2048);
	void clean();


	bool loadSound(const std::string& id, const std::string& path);
	void playSound(const std::string& id, int loops = 0);

	bool loadMusic(const std::string& id, const std::string& path);
	void playMusic(const std::string& id, int loops = -1);
	void stopMusic();
	void setMusicVolume(int volume); // 0-128

private:
	SoundManager() = default;
	std::unordered_map<std::string, Mix_Chunk*> m_sounds;
	std::unordered_map<std::string, Mix_Music*> m_music;
};
