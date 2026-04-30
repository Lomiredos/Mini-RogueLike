#pragma once
#include <SDL.h>
#include <SDL_ttf.h>
#include <vector>
#include <array>
#include <string>
#include <random>

#include "InputManager.h"
#include "SoundManager.h"
#include "AssetsManager.h"
#include "Utils.h"
#include "DungeonGenerator.h"
#include "MapRenderer.h"
#include "Grid.h"
#include "PersoType.h"
#include "Animator.h"

#include "Tree.h"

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
class BaseEnemy;
class Player;
class Item;

enum class GameState { START, MENU, PLAYING, PAUSE, SHOP, CHARACTER_SELECT, SAVE_SELECT, CLEAN };

struct SaveData {
	bool      valid      = false;
	int       persoIndex = 0;
	int       maxHp      = 5;
	int       maxMana    = 10;
	float     speed      = 300.f;
	int       coins      = 0;
	std::array<std::string, 9> inventory = {};
	bool skillUnlocked[SKILL_COUNT] = {};
};

class GameManager
{
	GameState m_state = GameState::START;

	SDL_Window*   m_window   = nullptr;
	SDL_Renderer* m_renderer = nullptr;
	Clock         m_clock;
	static std::mt19937 m_mt;


	InputManager& m_inputManager = InputManager::getInstance();
	SoundManager& m_soundManager = SoundManager::getInstance();
	AssetsManager& m_assetsManager = AssetsManager::getInstance();

	//Gene & path
	DungeonGenerator m_dungeonGenerator;
	MapRenderer      m_mapRenderer;
	Grid*            m_pathGrid = nullptr;


	//entity
	Player* m_player = nullptr;
	std::vector<Entity*>           m_entities;
	std::vector<Entity*>           m_entitiesToAdd;
	std::vector<std::vector<Cell>> m_mapDown;
	std::vector<std::vector<Cell>> m_mapUp;
	std::array<Item*, 9>           m_inventory = {};


	//data player
	int       m_playerMaxHealth = 5;
	int       m_playerMaxMana   = 10;
	int       m_playerCoins     = 0;
	float     m_playerSpeed     = 300.f;
	PersoType m_playerPerso        = PersoType::WIZARD_M;
	Animator  m_menuAnimator;
	int       m_selectedPersoIndex = 8; // le sorcier par ce que il est styler
	int       m_inventorySize = 3;
	float m_moneyMult = 1.f;

	bool m_skillUnlocked[SKILL_COUNT] = {};
	int m_inventoryIndex = 0;

	//save
	int                    m_currentSaveSlot = -1;
	bool                   m_pendingLoad     = false;
	std::array<SaveData, 3>m_saves          = {};


	Vector2D m_windowSize;
	Camera   m_cam;


	TTF_Font* m_font      = nullptr;
	TTF_Font* m_fontSmall = nullptr;


	bool m_running    = false;
	bool m_drawDebug  = false;
	int  m_dragIndex  = -1;

	Vector2D m_shopOffset = { 0, 0 };
	Vector2D m_prevMousePos = { 0, 0 };
	float m_shopZoom = 1.0f;





public:

	static GameManager& getInstance() {

		static GameManager instance;
		return instance;
	}

	int  init(const char* title, int width, int height, Uint32 flags);
	void run();
	void clean();

	Camera getCamera() const { return m_cam; }

	template<typename T, typename... Args>
	T* createEntity(Args&&... args) {
		static_assert(std::is_base_of<Entity, T>::value, "T must be derived from Entity");
		T* entity = new T(std::forward<Args>(args)...);
		m_entitiesToAdd.push_back(entity);
		return entity;
	}

	Player* getPlayer() const { return m_player; }
	SDL_Renderer* getRenderer() const { return m_renderer; }
	const Grid* getPathGrid() const { return m_pathGrid; }
	const std::vector<Entity*>& getEntities() const;

	void GotSucces(int id) { m_skillUnlocked[id] = true; }

	void addCoin(int _amout) { m_playerCoins += _amout; }
	
	int getRandomNumber(int _min, int _max) {
		std::uniform_int_distribution<int> dist(_min, _max);
		return dist(m_mt);
	}
	float getRandomNumber(float _min, float _max) {
		std::uniform_real_distribution<float> dist(_min, _max);
		return dist(m_mt);
	}

	float getMoneyMult()const { return m_moneyMult; }

	void upgradeInventory() { m_inventorySize++; }
	void upgradeMana() { m_playerMaxMana++; }
	void upgradeHeal() { m_playerMaxHealth++; }
	void upgradeSpeed() { m_playerSpeed+= 20; }
	void upgradeMoneyMult() { m_moneyMult += m_moneyMult / 10.f; }

private:

	void update(float dt);
	void render();
	void handleInput();

	void LoadPlayerSound();

	void renderText(const char* text, int x, int y, SDL_Color color, TTF_Font* font, bool centered = false);
	void launchGame(bool _addDefaultItems = true);
	bool mouseInRect(SDL_FRect rect);
	void CollisionLogic();
	void DrawUi();
	SDL_Rect getRectFromType(PersoType type);
	void loadMenuAnimator(PersoType type);

	void saveGame(int slot);
	void loadSave(int slot);
	void deleteSave(int slot);
	void loadAllSaves();
	bool hasAnySave() const;
	static std::string saveFilePath(int slot);
	Item* createItemFromName(const std::string& name);

	bool addItemToInventory(Item* item);

	int getSlotAt(Vector2D mousePos);

	void ApplySkillsEffect();
};
