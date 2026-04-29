#include "GameManager.h"
#include "Entity.h"
#include "Player.h"
#include "BaseEnemy.h"
#include <SDL_image.h>
#include <algorithm>
#include <random>
#include <cmath>
#include "Weapon.h"
#include "InputManager.h"
#include "Item.h"
#include "Edible.h"
#include "Projectile.h"

std::mt19937 GameManager::m_mt;

bool GameManager::addItemToInventory(Item* item)
{
	for (Item*& slot : m_inventory) {
		if (!slot) { item->isEquipped = true; slot = item; return true; }
	}
	return false;
}

int GameManager::getSlotAt(Vector2D mousePos)
{
	const int slotSize = 64, slotInter = 16, startY = 772, screenW = 880;
	const int startX = (screenW - (9 * slotSize + 8 * slotInter)) / 2;
	for (int i = 0; i < 9; i++) {
		SDL_FRect slot = { (float)(startX + i * (slotSize + slotInter)), (float)startY, (float)slotSize, (float)slotSize };
		if (mousePos.x >= slot.x && mousePos.x < slot.x + slot.w &&
			mousePos.y >= slot.y && mousePos.y < slot.y + slot.h)
			return i;
	}
	return -1;
}


int GameManager::init(const char* title, int width, int height, Uint32 flags)
{
	if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;

	//Fenetre
	m_window = SDL_CreateWindow(title,
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		width, height, flags);
	if (!m_window) return 1;

	m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED);
	if (!m_renderer) return 1;

	//image
	if (IMG_Init(IMG_INIT_PNG) == 0) return 1;

	//font
	if (TTF_Init() != 0) return 1;
	m_font = TTF_OpenFont("KiwiSoda.ttf", 72);
	if (!m_font) return 1;
	m_fontSmall = TTF_OpenFont("KiwiSoda.ttf", 32);
	if (!m_fontSmall) return 1;

	//maze
	if (!m_mapRenderer.init(m_renderer)) return 1;

	//random
	m_mt = std::mt19937(std::random_device{}());

	//visu
	m_cam = { 435, 435};
	m_running = true;
	m_windowSize = { (float)width, (float)height };

	//sound
	m_soundManager.init();
	m_soundManager.loadMusic("music", "assets/sounds/music.mp3");
	m_soundManager.playMusic("music");

	//load fu tileSet
	m_assetsManager.getTexture(m_renderer, "TileSet", "assets/TileSet.png");
	
	return 0;
}

void GameManager::run()
{
	m_clock.tick();

	const float desiredDelta = 1000.f / 60;

	while (m_running) {
		handleInput();
		update(m_clock.delta / 1000.f);
		render();

		m_clock.tick();
		if (m_clock.delta < desiredDelta)
			SDL_Delay((uint32_t)(desiredDelta - m_clock.delta));
	}
}

void GameManager::clean()
{
	for (Entity* e : m_entities) delete e;
	m_entities.clear();

	if (m_fontSmall) TTF_CloseFont(m_fontSmall);
	if (m_font)      TTF_CloseFont(m_font);
	TTF_Quit();

	delete m_pathGrid;
	m_pathGrid = nullptr;

	m_mapRenderer.clean();
	if (m_renderer) SDL_DestroyRenderer(m_renderer);
	if (m_window)   SDL_DestroyWindow(m_window);
	SDL_Quit();
}

void GameManager::update(float dt)
{
	m_entities.erase(std::remove_if(m_entities.begin(), m_entities.end(), [](Entity* e) {
		if (e->marqForDelete) { delete e; return true; }
		return false;
	}), m_entities.end());

	if (m_state == GameState::PLAYING) {
		m_cam.x = m_player->getPosition().x - m_windowSize.x / 2;
		m_cam.y = m_player->getPosition().y - m_windowSize.y / 2;
	}

	for (Entity* e : m_entities) {
		Vector2D NextPos = e->getPosition() + e->getVelocity() * e->getSpeed() * dt;
		int tx = (int)((NextPos.x + e->getRect().w / 2 * (e->getVelocityX() < 0 ? -1 : 1)) / 32); //on calcule X et Y differament car on veux que les entit�
		int ty = (int)(NextPos.y / 32);															//puisse passer devant/deriere les mur en Y mais pas en X

		if (tx < 0 || ty < 0 || tx >= (int)m_mapDown.size() || ty >= (int)m_mapDown[tx].size()) continue;

		if (isWalkable(m_mapDown[tx][ty].type))
			e->update(dt);
		else if (e->isPerforant() == false && e->isProjectile()) e->marqForDelete = true;
	}

	if (m_inventory[m_inventoryIndex])
		m_inventory[m_inventoryIndex]->update(dt);

	// nettoyage des edibles consommés
	if (m_inventory[m_inventoryIndex] && m_inventory[m_inventoryIndex]->marqForDelete) {
		delete m_inventory[m_inventoryIndex];
		m_inventory[m_inventoryIndex] = nullptr;
	}

	CollisionLogic();
}

void GameManager::render()
{
	SDL_SetRenderDrawColor(m_renderer, 30, 30, 40, 255);
	SDL_RenderClear(m_renderer);

	SDL_Color white = { 255, 255, 255, 255 };

	if (m_state == GameState::START) {
		renderText("Mini-RogueLike", (int)(m_windowSize.x / 2.f), 80, white, m_font, true);

		SDL_FRect play = { m_windowSize.x / 2 - 150, m_windowSize.y / 3,     300, 120 };
		SDL_FRect quit = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };

		SDL_SetRenderDrawColor(m_renderer, 0, 255, 0, 255);
		SDL_RenderFillRectF(m_renderer, &play);
		SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 255);
		SDL_RenderFillRectF(m_renderer, &quit);

		renderText("Play", m_windowSize.x / 2, m_windowSize.y / 3 + 60, white, m_fontSmall, true);
		renderText("Quit", m_windowSize.x / 2, m_windowSize.y / 3 * 2 + 60, white, m_fontSmall, true);

		SDL_RenderPresent(m_renderer);
		return;
	}

	m_mapRenderer.drawFloor(m_mapDown, m_cam, m_renderer);





	for (Entity* e : m_entities)
		e->render(m_renderer, m_cam);

	if (m_inventory[m_inventoryIndex] && m_inventory[m_inventoryIndex]->isWeapon())
		m_inventory[m_inventoryIndex]->render(m_renderer, m_cam);

	if (m_drawDebug)
	{
		// hitbox de toutes les entités
		SDL_SetRenderDrawColor(m_renderer, 0, 255, 0, 255);
		for (Entity* e : m_entities) {
			SDL_FRect r = e->getRect();
			r.x -= m_cam.x; r.y -= m_cam.y;
			SDL_RenderDrawRectF(m_renderer, &r);
		}

		// range + arc de l'arme de mêlée
		if (m_inventory[m_inventoryIndex] && m_inventory[m_inventoryIndex]->isWeapon())
		{
			Vector2D playerPos = m_player->getPosition();
			Vector2D playerScr = { playerPos.x - m_cam.x, playerPos.y - m_cam.y };
			Vector2D mousePos  = InputManager::getInstance().getMousePos();
			Vector2D dir       = { playerScr.x - mousePos.x, playerScr.y - mousePos.y };
			float weaponAngle  = atan2f(dir.y, dir.x) * (180.f / 3.14159f) - 180;
			float range        = static_cast<Weapon*>(m_inventory[m_inventoryIndex])->getRange();

			SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 255);
			drawCircle(m_renderer, (int)playerScr.x, (int)playerScr.y, (int)range);

			float a1 = (weaponAngle + 36.f) * 3.14159f / 180.f;
			float a2 = (weaponAngle - 36.f) * 3.14159f / 180.f;
			SDL_RenderDrawLine(m_renderer,
				(int)playerScr.x, (int)playerScr.y,
				(int)(playerScr.x + cosf(a1) * range), (int)(playerScr.y + sinf(a1) * range));
			SDL_RenderDrawLine(m_renderer,
				(int)playerScr.x, (int)playerScr.y,
				(int)(playerScr.x + cosf(a2) * range), (int)(playerScr.y + sinf(a2) * range));
		}
	}

	m_mapRenderer.drawWalls(m_mapUp, m_cam, m_renderer);


	DrawUi();

	SDL_RenderPresent(m_renderer);
}

void GameManager::handleInput()
{
	if (!m_inputManager.update()) {
		m_running = false;
		return;
	}

	if (m_state == GameState::PLAYING) {
		int velx = 0, vely = 0;
		if (m_inputManager.IsKeyHeld(SDLK_q) || m_inputManager.IsKeyHeld(SDLK_LEFT))  velx -= 1;
		if (m_inputManager.IsKeyHeld(SDLK_d) || m_inputManager.IsKeyHeld(SDLK_RIGHT)) velx += 1;
		if (m_inputManager.IsKeyHeld(SDLK_z) || m_inputManager.IsKeyHeld(SDLK_UP))    vely -= 1;
		if (m_inputManager.IsKeyHeld(SDLK_s) || m_inputManager.IsKeyHeld(SDLK_DOWN))  vely += 1;
		if (m_inputManager.IsKeyDown(SDLK_g)) launchGame();
		if (m_inputManager.IsKeyDown(SDLK_F1)) m_drawDebug = !m_drawDebug;

		m_player->setVelocity(Vector2D((float)velx, (float)vely).Normalized());
	}

	if (m_inputManager.getMouseDelta() != 0) {
		m_inventoryIndex -= m_inputManager.getMouseDelta();
		m_inputManager.setMouseDelta(0);
		m_inventoryIndex %= 9; // bornage
		if (m_inventoryIndex < 0) m_inventoryIndex = 8; //same
	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::PLAYING) {
		Vector2D mp = m_inputManager.getMousePos();
		int slot = getSlotAt(mp);
		if (slot != -1 && m_inventory[slot]) {
			m_dragIndex = slot;
		} else {
			// pick up item au sol
			for (auto it = m_entities.begin(); it != m_entities.end(); ++it) {
				Entity* e = *it;
				if (!e->isItem()) continue;
				SDL_FRect screenRect = e->getRect();
				screenRect.x -= m_cam.x; screenRect.y -= m_cam.y;
				if (mp.x >= screenRect.x && mp.x < screenRect.x + screenRect.w &&
					mp.y >= screenRect.y && mp.y < screenRect.y + screenRect.h) {
					Vector2D toItem = e->getPosition() - m_player->getPosition();
					if (toItem.Length() <= 50.f) {
						Item* picked = static_cast<Item*>(e);
						if (addItemToInventory(picked)) {
							m_entities.erase(it);
						}
					}
					break;
				}
			}
		}
	}

	if (m_inputManager.IsMouseReleased(1) && m_dragIndex != -1) {
		Vector2D mp = m_inputManager.getMousePos();
		int target = getSlotAt(mp);
		if (target != -1) {
			std::swap(m_inventory[m_dragIndex], m_inventory[target]);
		} else {
			// drop au pied du player
			Item* dropped = m_inventory[m_dragIndex];
			dropped->isEquipped = false;
			dropped->setPosition(m_player->getPosition());
			m_entities.push_back(dropped);
			m_inventory[m_dragIndex] = nullptr;
		}
		m_dragIndex = -1;
	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::START) {
		SDL_FRect play = { m_windowSize.x / 2 - 150, m_windowSize.y / 3,     300, 120 };
		SDL_FRect quit = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };
		if (mouseInRect(play)) launchGame();
		if (mouseInRect(quit)) m_running = false;
	}
}

void GameManager::renderText(const char* text, int x, int y, SDL_Color color, TTF_Font* font, bool centered)
{
	SDL_Surface* surface = TTF_RenderText_Blended(font, text, color);
	if (!surface) return;
	SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
	SDL_FreeSurface(surface);
	if (!texture) return;

	int w, h;
	SDL_QueryTexture(texture, nullptr, nullptr, &w, &h);
	SDL_FRect dst = { (float)x, (float)y, (float)w, (float)h };
	if (centered) { dst.x -= w / 2.f; dst.y -= h / 2.f; }
	SDL_RenderCopyF(m_renderer, texture, nullptr, &dst);
	SDL_DestroyTexture(texture);
}

void GameManager::launchGame()
{
	m_state = GameState::PLAYING;

	Vector2D spawnTile = m_dungeonGenerator.generate(m_mapDown, m_mapUp, m_mt);

	// Construire la grille de pathfinding depuis la carte générée
	delete m_pathGrid;
	int mapW = (int)m_mapDown.size();
	int mapH = mapW > 0 ? (int)m_mapDown[0].size() : 0;
	m_pathGrid = new Grid(mapW * 32, mapH * 32);
	for (int x = 0; x < mapW; x++)
		for (int y = 0; y < mapH; y++)
			m_pathGrid->blocked[y][x] = !isWalkable(m_mapDown[x][y].type);

	SDL_FRect spawnRect = { spawnTile.x * 32, spawnTile.y * 32, 32, 56 };
	if (m_player == nullptr)
		m_player = createEntity<Player>(spawnRect, 300, 5);
	else
		m_player->setPosition({ spawnRect.x, spawnRect.y }, 0, 0);


	SDL_FRect spawn = spawnRect;
	spawn.x -= 40;

	BaseEnemy* t = createEntity<BaseEnemy>(spawn, 200, 3);
	t->setTexture(m_assetsManager.getTexture("TileSet"));
	t->GetAnimator().loadFromJson("assets/JsonAnimation/Orc.json");
	t->GetAnimator().play("Idle");

	spawn.x -= 40;
	t = createEntity<BaseEnemy>(spawn, 200, 3);
	t->setTexture(m_assetsManager.getTexture("TileSet"));
	t->GetAnimator().loadFromJson("assets/JsonAnimation/Orc.json");
	t->GetAnimator().play("Idle");
	spawn.x -= 40;

	t = createEntity<BaseEnemy>(spawn, 200, 3);
	t->setTexture(m_assetsManager.getTexture("TileSet"));
	t->GetAnimator().loadFromJson("assets/JsonAnimation/Orc.json");
	t->GetAnimator().play("Idle");


	addItemToInventory(new Bow());
	addItemToInventory(new RedStaff());
	addItemToInventory(new Sword());
	addItemToInventory(new SmallHealPotion());
	addItemToInventory(new BigHealPotion());
	addItemToInventory(new SmallManaPotion());
	addItemToInventory(new BigManaPotion());

	
}

bool GameManager::mouseInRect(SDL_FRect rect)
{
	Vector2D mouse = m_inputManager.getMousePos();
	return mouse.x >= rect.x && mouse.x <= rect.x + rect.w
		&& mouse.y >= rect.y && mouse.y <= rect.y + rect.h;
}

void GameManager::CollisionLogic()
{

	for (size_t i = 0; i < m_entities.size(); i++) {
		for (size_t j = i + 1; j < m_entities.size(); j++) {

			if (!m_entities[i]->collision(m_entities[j]->getRect())) continue;
			if (m_entities[i]->isStatic() && m_entities[j]->isStatic()) continue;
			if (m_entities[i]->isItem() || m_entities[j]->isItem()) continue; 

			if (m_entities[i]->isProjectile() && m_entities[j]->isAlive()) {
				static_cast<Projectile*>(m_entities[i])->Hit(static_cast<AliveEntity*>(m_entities[j]));
				if (!m_entities[i]->isPerforant() && m_entities[j] != m_player) m_entities[i]->marqForDelete = true; // la condition player est moche mais provisoir
				continue;
			}
			if (m_entities[i]->isAlive() && m_entities[j]->isProjectile()) {
				static_cast<Projectile*>(m_entities[j])->Hit(static_cast<AliveEntity*>(m_entities[i]));
				if (!m_entities[j]->isPerforant() && m_entities[i] != m_player) m_entities[j]->marqForDelete = true;
				continue;
			}

			if (m_entities[i]->isProjectile() && m_entities[j]->isProjectile()) continue;



			SDL_FRect eR = m_entities[i]->getRect();
			SDL_FRect oR = m_entities[j]->getRect();

			float overlapX = std::min(eR.x + eR.w, oR.x + oR.w) - std::max(eR.x, oR.x);
			float overlapY = std::min(eR.y + eR.h, oR.y + oR.h) - std::max(eR.y, oR.y);

			float eMult = m_entities[i]->isStatic() ? 0.f : (m_entities[j]->isStatic() ? 1.f : 0.5f);
			float oMult = m_entities[j]->isStatic() ? 0.f : (m_entities[i]->isStatic() ? 1.f : 0.5f);

			if (overlapX < overlapY) {
				float push = overlapX / 2.f;
				if (eR.x < oR.x) {
					m_entities[i]->setPosition(Vector2D(eR.x - push * eMult, eR.y), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x + push * oMult, oR.y), 0, 0);
				}
				else {
					m_entities[i]->setPosition(Vector2D(eR.x + push * eMult, eR.y), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x - push * oMult, oR.y), 0, 0);
				}
			}
			else {
				float push = overlapY / 2.f;
				if (eR.y < oR.y) {
					m_entities[i]->setPosition(Vector2D(eR.x, eR.y - push * eMult), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x, oR.y + push * oMult), 0, 0);
				}
				else {
					m_entities[i]->setPosition(Vector2D(eR.x, eR.y + push * eMult), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x, oR.y - push * oMult), 0, 0);
				}
			}
		}
	}
}

void GameManager::DrawUi()
{
	//inv
	{
		int slotSize = 64;
		int slotInter = 16;
		int startY = 772;
		int maxSize = 9;

		int screenW = 880, screenH = 880;


		int totalWidth = maxSize * slotSize + (maxSize - 1) * slotInter;
		int startX = (screenW - totalWidth) / 2;

		for (int i = 0; i < maxSize; i++)
		{
			SDL_FRect slot = { startX + i * (slotSize + slotInter), startY, slotSize, slotSize };

			SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);
			SDL_SetRenderDrawColor(m_renderer, 30, 30, 30, 128);
			SDL_RenderFillRectF(m_renderer, &slot);

			if (i == m_inventoryIndex)
			{
				
				SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
				for (int t = 0; t < 3; t++) // y'en a trois pour qu'on vois bien sinon c'est tt petit
				{
					SDL_Rect border = { slot.x - t, slot.y - t, slot.w + t * 2, slot.h + t * 2 };
					SDL_RenderDrawRect(m_renderer, &border);
				}
			}
			else
			{
				
				SDL_SetRenderDrawColor(m_renderer, 120, 120, 120, 220);
				SDL_RenderDrawRectF(m_renderer, &slot);
			}

			if (i != m_dragIndex && m_inventory[i]) m_inventory[i]->show(m_renderer, slot);
		}

		// item sous le curseur pendant le drag
		if (m_dragIndex != -1 && m_inventory[m_dragIndex]) {
			Vector2D mp = m_inputManager.getMousePos();
			SDL_FRect cursor = { mp.x - 32, mp.y - 32, 64, 64 };
			m_inventory[m_dragIndex]->show(m_renderer, cursor);
		}
	}
}
