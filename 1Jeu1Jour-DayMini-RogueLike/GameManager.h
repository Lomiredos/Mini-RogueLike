#pragma once
#include <SDL.h>
#include <SDL_ttf.h>
#include <SDL_image.h>
#include <vector>
#include <string>
#include <random>

#include "InputManager.h"
#include "SoundManager.h"
#include "Utils.h"

struct Clock
{
	uint32_t last_tick_time = 0;
	uint32_t delta = 0;

	void tick()
	{
		uint32_t tick_time = SDL_GetTicks();
		delta = tick_time - last_tick_time;
		last_tick_time = tick_time;
	}
};

class Entity;
class Player;

enum class GameState { START, MENU, PLAYING, WIN, PAUSE};
class GameManager
{
	GameState m_state = GameState::START;

	SDL_Window* m_window = nullptr;
	SDL_Renderer* m_renderer = nullptr;
	Clock m_clock;
	static std::mt19937 m_mt;


	InputManager& m_inputManager = InputManager::getInstance();
	SoundManager& m_soundManager = SoundManager::getInstance();

	SDL_Texture* m_texture;

	std::vector<Entity*> m_entities;
	std::vector<std::vector<Cell>> m_mapDown;
	std::vector<std::vector<Cell>> m_mapUp;
	Player* m_player;

	Vector2D m_windowSize;

	Camera m_cam;

	TTF_Font* m_font = nullptr;
	TTF_Font* m_fontSmall = nullptr;

	bool m_running;

public:

	static GameManager& getInstance() {
		static GameManager instance;
		return instance;
	}

	int init(const char* _title, int _width, int _height, Uint32 _flags);
	void run();
	void clean();

	template<typename T, typename... Args>
	T* createEntity(Args&&... args) {

		static_assert(std::is_base_of<Entity, T>::value, "T must be derived from Entity"); //thx Peter

		T* entity = new T(std::forward<Args>(args)...);
		m_entities.push_back(entity);
		return entity;
	}

private:

	void update(float _dt);
	void render();
	void handleInput();

	bool isInBounds(SDL_FRect _screenBounds, SDL_FRect _entityBounds);
	void renderText(const char* text, int x, int y, SDL_Color color, TTF_Font* font, bool centered = false);
	void launchGame();

	void createMaze(int _posX, int _posY);
	void createRoom(SDL_FRect _rect, bool _first);
	void createTunnel(SDL_FRect _rect, float anchorX, float anchorY);
	void createIntersection(SDL_FRect _rect);
	void createRect(SDL_FRect _rect);

	int CountWalkableSize();
	void CountAdj(int _x, int _y, std::vector<std::pair<int, int>>& _visited);

	bool mouseInRect(SDL_FRect _rect);
	SDL_Rect getRectFromId(Tile _tile);
};

