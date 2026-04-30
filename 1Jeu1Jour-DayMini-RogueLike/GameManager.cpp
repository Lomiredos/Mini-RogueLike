#include "GameManager.h"
#include "Entity.h"
#include "Player.h"
#include "BaseEnemy.h"
#include "Enemies.h"
#include <SDL_image.h>
#include <algorithm>
#include <random>
#include <functional>
#include <cmath>
#include "Weapon.h"
#include "InputManager.h"
#include "Item.h"
#include "Edible.h"
#include "Projectile.h"
#include "Object.h"
#include <fstream>
#include "../nlohmann/json.hpp"

using json = nlohmann::json;

std::mt19937 GameManager::m_mt;

bool GameManager::addItemToInventory(Item* item)
{
	int count = 0;
	for (Item*& slot : m_inventory) {
		if (count == m_inventorySize) return false;
		if (!slot) { item->isEquipped = true; slot = item; return true; }
		count++;
	}
	return false;
}

int GameManager::getSlotAt(Vector2D mousePos)
{
	const int slotSize = 64, slotInter = 16, startY = 772, screenW = 880;
	const int startX = (screenW - (m_inventorySize * slotSize + (m_inventorySize - 1) * slotInter)) / 2;
	for (int i = 0; i < m_inventorySize; i++) {
		SDL_FRect slot = { (float)(startX + i * (slotSize + slotInter)), (float)startY, (float)slotSize, (float)slotSize };
		if (mousePos.x >= slot.x && mousePos.x < slot.x + slot.w &&
			mousePos.y >= slot.y && mousePos.y < slot.y + slot.h)
			return i;
	}
	return -1;
}

void GameManager::ApplySkillsEffect()
{
	for (int i = 0; i < SKILL_COUNT; i++) {
		if (m_skillUnlocked[i]) {
			SKILLS[i].callback();
		}
	}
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
	m_cam = { 435, 435 };
	m_running = true;
	m_windowSize = { (float)width, (float)height };

	//sound
	m_soundManager.init();
	m_soundManager.loadMusic("music", "assets/sounds/music.mp3");
	m_soundManager.playMusic("music");
	m_soundManager.setMusicVolume(1);
	LoadPlayerSound();

	//load du tileSet
	m_assetsManager.getTexture(m_renderer, "TileSet", "assets/TileSet.png");

	//animateur du menu
	loadMenuAnimator(m_playerPerso);

	//charge les saves
	loadAllSaves();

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

	saveGame(m_currentSaveSlot);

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

const std::vector<Entity*>& GameManager::getEntities() const
{
	return m_entities;
}

void GameManager::update(float dt)
{


	if (m_player && m_player->marqForDelete) m_state = GameState::MENU;

	if (m_state == GameState::MENU || m_state == GameState::CHARACTER_SELECT) {
		SDL_Texture* tex = m_assetsManager.getTexture("TileSet")->getTexture();
		m_menuAnimator.update(dt, tex);
	}

	if (m_state == GameState::START || m_state == GameState::MENU || m_state == GameState::PAUSE || m_state == GameState::SHOP || m_state == GameState::CHARACTER_SELECT || m_state == GameState::SAVE_SELECT) return;


	for (Entity* e : m_entitiesToAdd) {
		m_entities.push_back(e);
	}
	m_entitiesToAdd.clear();


	m_entities.erase(std::remove_if(m_entities.begin(), m_entities.end(), [](Entity* e) {
		if (e->marqForDelete) { delete e; return true; }
		return false;
		}), m_entities.end());

	if (m_state == GameState::PLAYING) {
		float targetX = m_player->getPosition().x - m_windowSize.x / 2;
		float targetY = m_player->getPosition().y - m_windowSize.y / 2;
		m_cam.x = lerp(m_cam.x, targetX, 8.f * dt);
		m_cam.y = lerp(m_cam.y, targetY, 8.f * dt);
	}

	int mapW = (int)m_mapDown.size();
	int mapH = mapW > 0 ? (int)m_mapDown[0].size() : 0;

	int AliveCount = 0;
	for (Entity* e : m_entities) {

		if (e->isAlive()) AliveCount++;

		if (!e->isPerforant())
		{
			SDL_FRect r = e->getRect();
			int ox0 = std::max(0, (int)(r.x / 32));
			int ox1 = std::min(mapW - 1, (int)((r.x + r.w) / 32));
			int oy0 = std::max(0, (int)(r.y / 32));
			int oy1 = std::min(mapH - 1, (int)((r.y + r.h) / 32));

			for (int tx = ox0; tx <= ox1; tx++) {
				for (int ty = oy0; ty <= oy1; ty++) {
					if (isWalkable(m_mapDown[tx][ty].type)) continue;

					float tileX = tx * 32.f, tileY = ty * 32.f;
					float overlapX = std::min(r.x + r.w, tileX + 32.f) - std::max(r.x, tileX);
					float overlapY = std::min(r.y + r.h, tileY + 32.f) - std::max(r.y, tileY);
					if (overlapX <= 0.f || overlapY <= 0.f) continue;

					if (overlapX < overlapY) {
						float push = (r.x < tileX) ? -overlapX : overlapX;
						e->setPosition({ r.x + push, r.y }, 0, 0);
					}
					else {
						float push = (r.y < tileY) ? -overlapY : overlapY;
						e->setPosition({ r.x, r.y + push }, 0, 0);
					}
					r = e->getRect();
				}
			}
		}


		if (e->isProjectile() && e->isPerforant()) {
			Vector2D NextPos = e->getPosition() + e->getVelocity() * e->getSpeed() * dt;
			int tx = (int)((NextPos.x + e->getRect().w / 2 * (e->getVelocityX() < 0 ? -1 : 1)) / 32);
			int ty = (int)(NextPos.y / 32);
			if (tx >= 0 && ty >= 0 && tx < mapW && ty < mapH && !isWalkable(m_mapDown[tx][ty].type)) {
				e->setVelocity({ 0, 0 });
			}
		}

		if (e->isProjectile() && !e->isPerforant()) {
			Vector2D NextPos = e->getPosition() + e->getVelocity() * e->getSpeed() * dt;
			int tx = (int)((NextPos.x + e->getRect().w / 2 * (e->getVelocityX() < 0 ? -1 : 1)) / 32);
			int ty = (int)(NextPos.y / 32);
			if (tx >= 0 && ty >= 0 && tx < mapW && ty < mapH && !isWalkable(m_mapDown[tx][ty].type)) {
				e->marqForDelete = true;
				continue;
			}
		}

		e->update(dt);
	}

	if (AliveCount < 2) {
		m_state = GameState::CLEAN;
		m_soundManager.playSound("PlayerFinishDungeon");
	}
	if (m_inventory[m_inventoryIndex])
		m_inventory[m_inventoryIndex]->update(dt);

	//clean de popo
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


	if (m_state == GameState::SHOP) {
		//connections
		SDL_SetRenderDrawColor(m_renderer, 80, 80, 80, 255);
		for (int i = 0; i < SKILL_COUNT; i++) {
			if (SKILLS[i].requires.size() == 0) continue;
			for (int reqId : SKILLS[i].requires) {
				for (int k = 0; k < SKILL_COUNT; k++) {
					if (SKILLS[k].id != reqId) continue;
					int x1 = (int)(450 + SKILLS[i].worldPos.x * m_shopZoom + m_shopOffset.x);
					int y1 = (int)(450 + SKILLS[i].worldPos.y * m_shopZoom + m_shopOffset.y);
					int x2 = (int)(450 + SKILLS[k].worldPos.x * m_shopZoom + m_shopOffset.x);
					int y2 = (int)(450 + SKILLS[k].worldPos.y * m_shopZoom + m_shopOffset.y);
					SDL_RenderDrawLine(m_renderer, x1, y1, x2, y2);
					break;
				}
			}
		}

		// Skills
		for (int i = 0; i < SKILL_COUNT; i++) {
			const SkillNode& s = SKILLS[i];
			bool unlocked = m_skillUnlocked[s.id];
			bool prereqOk = true;
			for (int req : s.requires)
				if (!m_skillUnlocked[req]) { prereqOk = false; break; }

			bool canAfford = m_playerCoins >= s.cost;

			float nodeSize = 150 * m_shopZoom;
			SDL_Rect r = {
				(int)(450 + s.worldPos.x * m_shopZoom - nodeSize / 2 + m_shopOffset.x),
				(int)(450 + s.worldPos.y * m_shopZoom - nodeSize / 2 + m_shopOffset.y),
				(int)nodeSize, (int)nodeSize
			};

			if (unlocked)
				SDL_SetRenderDrawColor(m_renderer, 60, 180, 80, 255);   // vert
			else if (prereqOk && canAfford)
				SDL_SetRenderDrawColor(m_renderer, 200, 160, 30, 255);  // jaun
			else
				SDL_SetRenderDrawColor(m_renderer, 60, 60, 60, 255);    // gris

			SDL_RenderFillRect(m_renderer, &r);

			int cx = r.x + (int)(nodeSize / 2);
			int cy = r.y + (int)(nodeSize / 2);

			char costBuf[16];
			std::snprintf(costBuf, sizeof(costBuf), "%d$", s.cost);

			int tw, th;
			bool showName = TTF_SizeText(m_fontSmall, s.name, &tw, &th) == 0 && tw <= (int)nodeSize;
			bool showCost = !unlocked && TTF_SizeText(m_fontSmall, costBuf, &tw, &th) == 0 && tw <= (int)nodeSize;

			if (showName && showCost) {
				renderText(s.name, cx, cy - 30, white, m_fontSmall, true);
				renderText(costBuf, cx, cy + 30, white, m_fontSmall, true);
			}
			else if (showName) {
				renderText(s.name, cx, cy - th / 2, white, m_fontSmall, true);
			}
			else if (showCost) {
				renderText(costBuf, cx, cy - th / 2, white, m_fontSmall, true);
			}
		}

		// UI fixe
		renderText("SHOP", 450, 40, white, m_font, true);
		char moneyBuf[32];
		std::snprintf(moneyBuf, sizeof(moneyBuf), "Money: %d", m_playerCoins);

		SDL_Color yellow = { 255, 255, 0, 255 };
		renderText(moneyBuf, 20, 60, yellow, m_fontSmall, false);
		renderText("ECHAP pour reprendre", 450, 865, white, m_fontSmall, true);
	}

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

	if (m_state == GameState::MENU) {
		renderText("Mini-RogueLike", (int)(m_windowSize.x / 2.f), 40, white, m_font, true);

		//btn
		float btnW = 200.f, btnH = 70.f;
		float btnX = m_windowSize.x / 6.f - btnW / 2.f;
		SDL_FRect play = { btnX, m_windowSize.y * 0.35f, btnW, btnH };
		SDL_FRect shop = { btnX, m_windowSize.y * 0.50f, btnW, btnH };
		SDL_FRect quit = { btnX, m_windowSize.y * 0.65f, btnW, btnH };

		SDL_SetRenderDrawColor(m_renderer, 0, 200, 0, 255);
		SDL_RenderFillRectF(m_renderer, &play);
		SDL_SetRenderDrawColor(m_renderer, 0, 120, 255, 255);
		SDL_RenderFillRectF(m_renderer, &shop);
		SDL_SetRenderDrawColor(m_renderer, 200, 0, 0, 255);
		SDL_RenderFillRectF(m_renderer, &quit);

		renderText("Play", (int)(play.x + btnW / 2), (int)(play.y + btnH / 2), white, m_fontSmall, true);
		renderText("Shop", (int)(shop.x + btnW / 2), (int)(shop.y + btnH / 2), white, m_fontSmall, true);
		renderText("Quit", (int)(quit.x + btnW / 2), (int)(quit.y + btnH / 2), white, m_fontSmall, true);

		//perso
		float spriteW = 96.f, spriteH = 192.f;
		float spriteCX = m_windowSize.x / 2.f;
		float spriteCY = m_windowSize.y / 2.f;
		SDL_FRect spriteDst = { spriteCX - spriteW / 2.f, spriteCY - spriteH / 2.f, spriteW, spriteH };
		SDL_Texture* tileSet = m_assetsManager.getTexture("TileSet")->getTexture();
		SDL_FPoint center = { 0.f, 0.f };
		m_menuAnimator.draw(m_renderer, tileSet, spriteDst, 0.f, center, SDL_FLIP_NONE);


		//stats
		float statsX = m_windowSize.x * 2.f / 3.f + 30.f;
		float statsY = m_windowSize.y * 0.30f;
		float lineH = m_windowSize.y * 0.07f;

		char buf[64];
		snprintf(buf, sizeof(buf), "HP    : %d", m_playerMaxHealth);
		renderText(buf, (int)statsX, (int)(statsY), white, m_fontSmall);
		snprintf(buf, sizeof(buf), "Mana  : %d", m_playerMaxMana);
		renderText(buf, (int)statsX, (int)(statsY + lineH), white, m_fontSmall);
		snprintf(buf, sizeof(buf), "Speed : %.0f", m_playerSpeed);
		renderText(buf, (int)statsX, (int)(statsY + lineH * 2), white, m_fontSmall);
		snprintf(buf, sizeof(buf), "Coins : %d", m_playerCoins);
		renderText(buf, (int)statsX, (int)(statsY + lineH * 3), white, m_fontSmall);

		SDL_RenderPresent(m_renderer);
		return;
	}

	if (m_state == GameState::CHARACTER_SELECT) {
		const int persoCount = 10;
		PersoType cur = (PersoType)(m_selectedPersoIndex);
		PersoType prev = (PersoType)((m_selectedPersoIndex + persoCount - 1) % persoCount);
		PersoType next = (PersoType)((m_selectedPersoIndex + 1) % persoCount);

		SDL_Texture* tileSet = m_assetsManager.getTexture("TileSet")->getTexture();
		SDL_FPoint noCenter = { 0.f, 0.f };

		// tbn choisir
		float btnW = 240.f, btnH = 70.f;
		SDL_FRect choisir = { m_windowSize.x / 2.f - btnW / 2.f, 30.f, btnW, btnH };
		SDL_SetRenderDrawColor(m_renderer, 180, 140, 0, 255);
		SDL_RenderFillRectF(m_renderer, &choisir);
		renderText("Choisir", (int)(m_windowSize.x / 2.f), (int)(30.f + btnH / 2.f), white, m_fontSmall, true);

		// perso actuel
		float cx = m_windowSize.x / 2.f;
		float cy = m_windowSize.y / 2.f - 20.f;
		float cW = 96.f, cH = 192.f;
		SDL_FRect centerDst = { cx - cW / 2.f, cy - cH / 2.f, cW, cH };
		m_menuAnimator.draw(m_renderer, tileSet, centerDst, 0.f, noCenter, SDL_FLIP_NONE);

		// nom+stats
		PersoStats stats = getPersoStats(cur);
		renderText(getPersoName(cur), (int)cx, (int)(cy + cH / 2.f + 15.f), white, m_fontSmall, true);
		char buf[64];
		snprintf(buf, sizeof(buf), "HP %d  MP %d  SPD %.0f", stats.health, stats.mana, stats.speed);
		renderText(buf, (int)cx, (int)(cy + cH / 2.f + 55.f), white, m_fontSmall, true);

		// autre 
		float sW = 64.f, sH = 128.f;
		float leftCX = cx - 180.f;
		float rightCX = cx + 180.f;
		SDL_FRect leftDst = { leftCX - sW / 2.f, cy - sH / 2.f, sW, sH };
		SDL_FRect rightDst = { rightCX - sW / 2.f, cy - sH / 2.f, sW, sH };

		SDL_Rect srcPrev = getRectFromType(prev);
		SDL_Rect srcNext = getRectFromType(next);

		SDL_SetTextureAlphaMod(tileSet, 110);
		SDL_RenderCopyF(m_renderer, tileSet, &srcPrev, &leftDst);
		SDL_RenderCopyF(m_renderer, tileSet, &srcNext, &rightDst);
		SDL_SetTextureAlphaMod(tileSet, 255);

		SDL_RenderPresent(m_renderer);
		return;
	}

	if (m_state == GameState::SAVE_SELECT) {
		float cx = m_windowSize.x / 2.f;
		renderText("Sauvegardes", (int)cx, 60, white, m_font, true);

		const float btnW = 400.f, btnH = 70.f, xBtnSize = 50.f, gap = 20.f;
		const float startY = m_windowSize.y * 0.28f;

		for (int i = 0; i < 3; i++) {
			float y = startY + i * (btnH + gap);
			SDL_FRect btn = { cx - btnW / 2.f, y, btnW, btnH };

			if (m_saves[i].valid) {
				SDL_SetRenderDrawColor(m_renderer, 0, 160, 0, 255);
				SDL_RenderFillRectF(m_renderer, &btn);
				char buf[64];
				snprintf(buf, sizeof(buf), "Save %d - %s", i + 1, getPersoName((PersoType)m_saves[i].persoIndex));
				renderText(buf, (int)(btn.x + btnW / 2.f), (int)(y + btnH / 2.f), white, m_fontSmall, true);

				//croix
				SDL_FRect xBtn = { cx + btnW / 2.f + gap, y + (btnH - xBtnSize) / 2.f, xBtnSize, xBtnSize };
				SDL_SetRenderDrawColor(m_renderer, 200, 0, 0, 255);
				SDL_RenderFillRectF(m_renderer, &xBtn);
				renderText("X", (int)(xBtn.x + xBtnSize / 2.f), (int)(xBtn.y + xBtnSize / 2.f), white, m_fontSmall, true);
			}
			else {
				SDL_SetRenderDrawColor(m_renderer, 80, 80, 80, 255);
				SDL_RenderFillRectF(m_renderer, &btn);
				char buf[16];
				snprintf(buf, sizeof(buf), "Save %d - Vide", i + 1);
				renderText(buf, (int)(btn.x + btnW / 2.f), (int)(y + btnH / 2.f), white, m_fontSmall, true);
			}
		}

		//retour
		float retourY = startY + 3 * (btnH + gap) + gap;
		SDL_FRect retour = { cx - 120.f, retourY, 240.f, 60.f };
		SDL_SetRenderDrawColor(m_renderer, 100, 80, 0, 255);
		SDL_RenderFillRectF(m_renderer, &retour);
		renderText("Retour", (int)cx, (int)(retourY + 30.f), white, m_fontSmall, true);

		SDL_RenderPresent(m_renderer);
		return;
	}

	if (m_state == GameState::PLAYING || m_state == GameState::PAUSE) {


		m_mapRenderer.drawFloor(m_mapDown, m_cam, m_renderer);

		for (Entity* e : m_entities)
			e->render(m_renderer, m_cam);

		if (m_inventory[m_inventoryIndex] && m_inventory[m_inventoryIndex]->isWeapon())
			m_inventory[m_inventoryIndex]->render(m_renderer, m_cam);

		if (m_drawDebug)
		{
			// hitboxs
			SDL_SetRenderDrawColor(m_renderer, 0, 255, 0, 255);
			for (Entity* e : m_entities) {
				SDL_FRect r = e->getRect();
				r.x -= m_cam.x; r.y -= m_cam.y;
				SDL_RenderDrawRectF(m_renderer, &r);
			}

			// range
			if (m_inventory[m_inventoryIndex] && m_inventory[m_inventoryIndex]->isWeapon())
			{
				Vector2D playerPos = m_player->getPosition();
				Vector2D playerScr = { playerPos.x - m_cam.x, playerPos.y - m_cam.y };
				Vector2D mousePos = InputManager::getInstance().getMousePos();
				Vector2D dir = { playerScr.x - mousePos.x, playerScr.y - mousePos.y };
				float weaponAngle = atan2f(dir.y, dir.x) * (180.f / 3.14159f) - 180;
				float range = static_cast<Weapon*>(m_inventory[m_inventoryIndex])->getRange();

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
	}

	if (m_state == GameState::PAUSE) {

		SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);
		SDL_Rect screenRect = { 0, 0, m_windowSize.x, m_windowSize.y };
		SDL_SetRenderDrawColor(m_renderer, 40, 30, 30, 128);
		SDL_RenderFillRect(m_renderer, &screenRect);


		renderText("Game Pause", (int)(m_windowSize.x / 2.f), 80, white, m_font, true);

		SDL_FRect resume = { m_windowSize.x / 2 - 150, m_windowSize.y / 3,     300, 120 };
		SDL_FRect leave = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };

		SDL_SetRenderDrawColor(m_renderer, 0, 255, 0, 180);
		SDL_RenderFillRectF(m_renderer, &resume);
		SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 180);
		SDL_RenderFillRectF(m_renderer, &leave);

		renderText("Resume", m_windowSize.x / 2, m_windowSize.y / 3 + 60, white, m_fontSmall, true);
		renderText("Leave", m_windowSize.x / 2, m_windowSize.y / 3 * 2 + 60, white, m_fontSmall, true);

		SDL_RenderPresent(m_renderer);
	}

	if (m_state == GameState::CLEAN) {
		renderText("You clear the dungeon !", (int)(m_windowSize.x / 2.f), 80, white, m_font, true);

		SDL_FRect menu = { m_windowSize.x / 2 - 150, m_windowSize.y / 3,     300, 120 };
		SDL_FRect quit = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };

		SDL_SetRenderDrawColor(m_renderer, 0, 255, 0, 180);
		SDL_RenderFillRectF(m_renderer, &menu);
		SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 180);
		SDL_RenderFillRectF(m_renderer, &quit);

		renderText("Menu", m_windowSize.x / 2, m_windowSize.y / 3 + 60, white, m_fontSmall, true);
		renderText("Quit", m_windowSize.x / 2, m_windowSize.y / 3 * 2 + 60, white, m_fontSmall, true);
	}

	SDL_RenderPresent(m_renderer);
}

void GameManager::handleInput()
{
	if (!m_inputManager.update()) {
		m_running = false;
		return;
	}

	if (m_state == GameState::PLAYING) {

		if (m_inputManager.IsKeyDown(SDLK_ESCAPE)) m_state = GameState::PAUSE;

		int velx = 0, vely = 0;
		if (m_inputManager.IsKeyHeld(SDLK_q) || m_inputManager.IsKeyHeld(SDLK_LEFT))  velx -= 1;
		if (m_inputManager.IsKeyHeld(SDLK_d) || m_inputManager.IsKeyHeld(SDLK_RIGHT)) velx += 1;
		if (m_inputManager.IsKeyHeld(SDLK_z) || m_inputManager.IsKeyHeld(SDLK_UP))    vely -= 1;
		if (m_inputManager.IsKeyHeld(SDLK_s) || m_inputManager.IsKeyHeld(SDLK_DOWN))  vely += 1;
		if (m_inputManager.IsKeyDown(SDLK_g)) launchGame();
		if (m_inputManager.IsKeyDown(SDLK_F1)) m_drawDebug = !m_drawDebug;

		m_player->setVelocity(Vector2D((float)velx, (float)vely).Normalized());
	}

	if (m_state == GameState::PLAYING) {
		if (m_inputManager.getMouseDelta() != 0) {
			m_inventoryIndex -= m_inputManager.getMouseDelta();
			m_inputManager.setMouseDelta(0);
			m_inventoryIndex %= m_inventorySize; // bornage
			if (m_inventoryIndex < 0) m_inventoryIndex = m_inventorySize - 1; //same
		}
	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::PLAYING) {
		Vector2D mp = m_inputManager.getMousePos();
		int slot = getSlotAt(mp);
		if (slot != -1 && m_inventory[slot]) {
			m_dragIndex = slot;
		}
		else {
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
		}
		else {
			// drop au pied du player
			Item* dropped = m_inventory[m_dragIndex];
			dropped->setRotation(0);
			dropped->isEquipped = false;
			dropped->setPosition(m_player->getPosition());
			m_entities.push_back(dropped);
			m_inventory[m_dragIndex] = nullptr;
		}
		m_dragIndex = -1;
	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::MENU) {
		float btnW = 200.f, btnH = 70.f;
		float btnX = m_windowSize.x / 6.f - btnW / 2.f;
		SDL_FRect play = { btnX, m_windowSize.y * 0.35f, btnW, btnH };
		SDL_FRect shop = { btnX, m_windowSize.y * 0.50f, btnW, btnH };
		SDL_FRect quit = { btnX, m_windowSize.y * 0.65f, btnW, btnH };
		if (mouseInRect(play)) {
			launchGame(!m_pendingLoad);
			if (m_pendingLoad) {
				const SaveData& s = m_saves[m_currentSaveSlot];
				for (int i = 0; i < 9; i++) {
					if (!s.inventory[i].empty()) {
						Item* item = createItemFromName(s.inventory[i]);
						if (item) { item->isEquipped = true; m_inventory[i] = item; }
					}
				}
				m_pendingLoad = false;
			}
		}
		if (mouseInRect(shop)) m_state = GameState::SHOP;
		if (mouseInRect(quit)) { m_pendingLoad = false; m_running = false; }
	}

	if (m_state == GameState::CHARACTER_SELECT) {
		const int persoCount = 10;

		// Molette = cycle
		int delta = m_inputManager.getMouseDelta();
		if (delta != 0) {
			m_selectedPersoIndex = (m_selectedPersoIndex - delta + persoCount) % persoCount;
			m_inputManager.setMouseDelta(0);
			loadMenuAnimator((PersoType)m_selectedPersoIndex);
		}

		if (m_inputManager.IsMouseDown(1)) {
			float cx = m_windowSize.x / 2.f;
			float cy = m_windowSize.y / 2.f - 20.f;
			float sW = 64.f, sH = 128.f;

			SDL_FRect leftDst = { cx - 180.f - sW / 2.f, cy - sH / 2.f, sW, sH };
			SDL_FRect rightDst = { cx + 180.f - sW / 2.f, cy - sH / 2.f, sW, sH };
			SDL_FRect choisir = { m_windowSize.x / 2.f - 120.f, 30.f, 240.f, 70.f };

			if (mouseInRect(leftDst)) {
				m_selectedPersoIndex = (m_selectedPersoIndex + persoCount - 1) % persoCount;
				loadMenuAnimator((PersoType)m_selectedPersoIndex);
			}
			if (mouseInRect(rightDst)) {
				m_selectedPersoIndex = (m_selectedPersoIndex + 1) % persoCount;
				loadMenuAnimator((PersoType)m_selectedPersoIndex);
			}
			if (mouseInRect(choisir)) {
				m_playerPerso = (PersoType)m_selectedPersoIndex;
				PersoStats s = getPersoStats(m_playerPerso);
				m_playerMaxHealth = s.health;
				m_playerMaxMana = s.mana;
				m_playerSpeed = s.speed;
				loadMenuAnimator(m_playerPerso);
				launchGame();
				if (m_currentSaveSlot >= 0) saveGame(m_currentSaveSlot);
			}
		}

		if (m_inputManager.IsKeyDown(SDLK_ESCAPE)) m_state = GameState::MENU;
	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::PAUSE) {
		SDL_FRect resume = { m_windowSize.x / 2 - 150, m_windowSize.y / 3,    300, 120 };
		SDL_FRect leave = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };
		if (mouseInRect(resume)) m_state = GameState::PLAYING;
		if (mouseInRect(leave)) {
			if (m_currentSaveSlot >= 0) saveGame(m_currentSaveSlot);
			m_state = GameState::MENU;
		}
	}

	if (m_state == GameState::SAVE_SELECT) {
		float cx = m_windowSize.x / 2.f;
		const float btnW = 400.f, btnH = 70.f, xBtnSize = 50.f, gap = 20.f;
		const float startY = m_windowSize.y * 0.28f;

		if (m_inputManager.IsMouseDown(1)) {
			for (int i = 0; i < 3; i++) {
				float y = startY + i * (btnH + gap);
				SDL_FRect btn = { cx - btnW / 2.f, y, btnW, btnH };
				SDL_FRect xBtn = { cx + btnW / 2.f + gap, y + (btnH - xBtnSize) / 2.f, xBtnSize, xBtnSize };

				if (m_saves[i].valid && mouseInRect(xBtn)) {
					deleteSave(i);
					break;
				}
				if (mouseInRect(btn)) {
					if (m_saves[i].valid) {
						//stats du perso
						const SaveData& s = m_saves[i];
						m_currentSaveSlot = i;
						m_pendingLoad = true;
						m_playerPerso = (PersoType)s.persoIndex;
						m_playerMaxHealth = s.maxHp;
						m_playerMaxMana = s.maxMana;
						m_playerSpeed = s.speed;
						m_playerCoins = s.coins;
						for (int i = 0; i < SKILL_COUNT; i++) {
							m_skillUnlocked[i] = s.skillUnlocked[i];
						}
						loadMenuAnimator(m_playerPerso);
						ApplySkillsEffect();
						m_state = GameState::MENU;
					}
					else {
						m_currentSaveSlot = i;
						m_pendingLoad = false;
						m_selectedPersoIndex = (int)m_playerPerso;
						m_state = GameState::CHARACTER_SELECT;
					}
					break;
				}
			}

			float retourY = startY + 3 * (btnH + gap) + gap;
			SDL_FRect retour = { cx - 120.f, retourY, 240.f, 60.f };
			if (mouseInRect(retour)) m_state = GameState::START;
		}

		if (m_inputManager.IsKeyDown(SDLK_ESCAPE)) m_state = GameState::START;
	}

	if (m_state == GameState::SHOP) {


		if (m_inputManager.IsKeyDown(SDLK_ESCAPE)) {
			m_state = GameState::MENU;
			return;
		}

		Vector2D mouse = m_inputManager.getMousePos();
		if (m_inputManager.IsMouseHeld(3)) {
			m_shopOffset.x += mouse.x - m_prevMousePos.x;
			m_shopOffset.y += mouse.y - m_prevMousePos.y;
		}
		int wheel = m_inputManager.getMouseDelta(); // pour le zoom de l'arbre
		if (wheel != 0) {
			float oldZoom = m_shopZoom;
			m_shopZoom *= (wheel > 0) ? 1.1f : 0.9f;
			if (m_shopZoom < 0.3f) m_shopZoom = 0.3f;
			if (m_shopZoom > 3.0f) m_shopZoom = 3.0f;
			m_inputManager.setMouseDelta(0);

			// on zoom vers la souris
			m_shopOffset.x = mouse.x - 450 - (mouse.x - 450 - m_shopOffset.x) * (m_shopZoom / oldZoom);
			m_shopOffset.y = mouse.y - 450 - (mouse.y - 450 - m_shopOffset.y) * (m_shopZoom / oldZoom);
		}
		m_prevMousePos = mouse;

	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::SHOP) {
		Vector2D mouse = m_inputManager.getMousePos();
		for (int i = 0; i < SKILL_COUNT; i++) {
			const SkillNode& s = SKILLS[i];
			if (m_skillUnlocked[s.id]) continue;
			bool prereqOk = true;
			for (int req : s.requires)
				if (!m_skillUnlocked[req]) { prereqOk = false; break; }
			if (!prereqOk) continue;
			if (m_playerCoins < s.cost) continue;

			float ns = 150 * m_shopZoom;
			float sx = 450 + s.worldPos.x * m_shopZoom - ns / 2 + m_shopOffset.x;
			float sy = 450 + s.worldPos.y * m_shopZoom - ns / 2 + m_shopOffset.y;
			if (mouse.x >= sx && mouse.x <= sx + ns && mouse.y >= sy && mouse.y <= sy + ns) {
				m_playerCoins -= s.cost;
				m_skillUnlocked[s.id] = true;
				if (s.callback) s.callback();
				break;
			}
		}
	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::START) {
		SDL_FRect play = { m_windowSize.x / 2 - 150, m_windowSize.y / 3,     300, 120 };
		SDL_FRect quit = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };
		if (mouseInRect(play)) {
			if (hasAnySave()) {
				m_state = GameState::SAVE_SELECT;
			}
			else {
				m_currentSaveSlot = 0;
				m_selectedPersoIndex = (int)m_playerPerso;
				m_state = GameState::CHARACTER_SELECT;
			}
		}
		if (mouseInRect(quit)) m_running = false;
	}

	if (m_inputManager.IsMouseDown(1) && m_state == GameState::CLEAN) {
		SDL_FRect menu = { m_windowSize.x / 2 - 150, m_windowSize.y / 3,     300, 120 };
		SDL_FRect quit = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };

		if (mouseInRect(menu)) {
			m_playerCoins += m_playerCoins / 10;
			m_state = GameState::MENU;
		}

		if (mouseInRect(quit)) {
			m_running = false;
		}
	}
}

void GameManager::LoadPlayerSound()
{
	m_soundManager.loadSound("PlayerDeath", "assets/sounds/PlayerSound/PlayerDeath.wav");
	m_soundManager.loadSound("PlayerFinishDungeon", "assets/sounds/PlayerSound/PlayerFinishDungeon.wav");
	m_soundManager.loadSound("PlayerFireBall", "assets/sounds/PlayerSound/PlayerFireBall.wav");
	m_soundManager.loadSound("PlayerPurchaseSkill", "assets/sounds/PlayerSound/PlayerPurchaseSkill.wav");
	m_soundManager.loadSound("PlayerSwordStrik", "assets/sounds/PlayerSound/PlayerSwordStrik.wav");
	m_soundManager.loadSound("PlayerTakeCoin", "assets/sounds/PlayerSound/PlayerTakeCoin.wav");
	m_soundManager.loadSound("PLayerHit", "assets/sounds/PlayerSound/PLayerHit.wav");
	m_soundManager.loadSound("PlayerUnterDungeon", "assets/sounds/PlayerSound/PlayerUnterDungeon.wav");
	m_soundManager.loadSound("PlayerWalk", "assets/sounds/PlayerSound/PlayerWalk.wav");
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

void GameManager::launchGame(bool _addDefaultItems)
{
	m_state = GameState::PLAYING;



	for (Entity* e : m_entities) delete e;
	m_entities.clear();
	m_player = nullptr;


	m_inventoryIndex = 0;
	std::vector<RoomInfo> rooms;
	Vector2D spawnTile = m_dungeonGenerator.generate(m_mapDown, m_mapUp, m_mt, rooms);


	delete m_pathGrid;
	int mapW = (int)m_mapDown.size();
	int mapH = mapW > 0 ? (int)m_mapDown[0].size() : 0;
	m_pathGrid = new Grid(mapW * 32, mapH * 32);
	for (int x = 0; x < mapW; x++)
		for (int y = 0; y < mapH; y++)
			m_pathGrid->blocked[y][x] = !isWalkable(m_mapDown[x][y].type);

	SDL_FRect spawnRect = { spawnTile.x * 32, spawnTile.y * 32, 16, 28 };
	m_player = createEntity<Player>(spawnRect, m_playerSpeed, m_playerMaxHealth, m_playerMaxMana, getPersoJsonPath(m_playerPerso));
	m_player->GetAnimator().setOffset({ -5, -10 });



	using Factory = std::function<BaseEnemy* ()>;
	std::vector<std::vector<Factory>> families = {
		{ [&] { return createEntity<BlackSlime>(); }, [&] { return createEntity<GreenSlime>(); } },
		{ [&] { return createEntity<BlueZombie>(); }, [&] { return createEntity<GreenZombie>(); } },
		{ [&] { return createEntity<MaskedOrc>(); },  [&] { return createEntity<NackedOrc>(); }, [&] { return createEntity<PaintedOrc>(); } },
		{ [&] { return createEntity<Imp>(); },         [&] { return createEntity<RedImp1>(); },  [&] { return createEntity<RedImp2>(); } },
		{ [&] { return createEntity<Skelet>(); } },
		{ [&] { return createEntity<DarkGuy>(); } },
	};

	std::uniform_int_distribution<int> dist_count(3, 7);

	for (const RoomInfo& room : rooms)
	{
		if (room.family < 0) continue; // spawn, personne (normalement)

		int rw = (int)room.rect.w - 2;
		int rh = (int)room.rect.h - 2;
		if (rw <= 0 || rh <= 0) continue;

		std::uniform_int_distribution<int> dist_rx(1, rw);
		std::uniform_int_distribution<int> dist_ry(1, rh);

		auto& pool = families[room.family];
		std::uniform_int_distribution<int> dist_type(0, (int)pool.size() - 1);

		int count = dist_count(m_mt);
		int spawned = 0;
		while (spawned < count)
		{
			bool placed = false;
			for (int attempt = 0; attempt < 30 && !placed; attempt++)
			{
				int tx = (int)room.rect.x + dist_rx(m_mt);
				int ty = (int)room.rect.y + dist_ry(m_mt);

				if (tx < 0 || ty < 0 || tx >= mapW || ty >= mapH) continue;
				if (!isWalkable(m_mapDown[tx][ty].type)) continue;

				BaseEnemy* e = pool[dist_type(m_mt)]();
				e->setPosition({ tx * 32.f, ty * 32.f }, 0, 0);
				placed = true;
			}
			spawned++;
		}
	}

}

void GameManager::loadMenuAnimator(PersoType type)
{
	m_menuAnimator = Animator{};
	m_menuAnimator.loadFromJson(getPersoJsonPath(type));
	m_menuAnimator.play("Idle");
}

SDL_Rect GameManager::getRectFromType(PersoType type)
{
	SDL_Texture* tex = m_assetsManager.getTexture("TileSet")->getTexture();
	int texW = 0;
	SDL_QueryTexture(tex, nullptr, nullptr, &texW, nullptr);

	const int frameW = 16, frameH = 32;
	int cols = texW / frameW;

	int frameId = 0;
	switch (type) {
	case PersoType::BLONDE_GIRL:   frameId = 8;   break;
	case PersoType::BLONDE_GUY:    frameId = 40;  break;
	case PersoType::BLUE_LIZARD:   frameId = 200; break;
	case PersoType::GREEN_LIZARD:  frameId = 232; break;
	case PersoType::ORANGE_GUY:    frameId = 296; break;
	case PersoType::ORANGE_KNIGHT: frameId = 104; break;
	case PersoType::PINK_KNIGHT:   frameId = 72;  break;
	case PersoType::WIZARD_F:      frameId = 136; break;
	case PersoType::WIZARD_M:      frameId = 168; break;
	case PersoType::YELLOW_GUY:    frameId = 264; break;
	}
	return { (frameId % cols) * frameW, (frameId / cols) * frameH, frameW, frameH };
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
			if (m_entities[i]->isPlayer() && m_entities[j]->isObject()) {
				static_cast<Object*>(m_entities[j])->OnPickup();
			}
			if (m_entities[i]->isObject() && m_entities[j]->isPlayer()) {
				static_cast<Object*>(m_entities[i])->OnPickup();
			}

			if (m_entities[i]->isObject() || m_entities[j]->isObject()) continue;

			if (m_entities[i]->isProjectile() && m_entities[j]->isProjectile()) continue;


			if (m_entities[i]->isAlive() && m_entities[j]->isAlive()) {
				if (m_entities[i] == m_player) m_player->damage(1);
				if (m_entities[j] == m_player) m_player->damage(1);
			}
			SDL_FRect eR = m_entities[i]->getRect();
			SDL_FRect oR = m_entities[j]->getRect();

			float overlapX = std::min(eR.x + eR.w, oR.x + oR.w) - std::max(eR.x, oR.x);
			float overlapY = std::min(eR.y + eR.h, oR.y + oR.h) - std::max(eR.y, oR.y);

			float eMult = m_entities[i]->isStatic() ? 0.f : (m_entities[j]->isStatic() ? 1.f : 0.5f);
			float oMult = m_entities[j]->isStatic() ? 0.f : (m_entities[i]->isStatic() ? 1.f : 0.5f);

			if (overlapX < overlapY) {
				float push = overlapX / 2.f;
				if (eR.x < oR.x) {

					m_entities[i]->setVelocityX(-1);
					m_entities[j]->setVelocityX(1);
					m_entities[i]->Stun(0.1);
					m_entities[j]->Stun(0.1);


					m_entities[i]->setPosition(Vector2D(eR.x - push * eMult, eR.y), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x + push * oMult, oR.y), 0, 0);
				}
				else {
					m_entities[i]->setVelocityX(1);
					m_entities[j]->setVelocityX(-1);
					m_entities[i]->Stun(0.1);
					m_entities[j]->Stun(0.1);



					m_entities[i]->setPosition(Vector2D(eR.x + push * eMult, eR.y), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x - push * oMult, oR.y), 0, 0);
				}
			}
			else {
				float push = overlapY / 2.f;
				if (eR.y < oR.y) {
					m_entities[i]->setVelocityY(-1);
					m_entities[j]->setVelocityY(1);
					m_entities[i]->Stun(0.1);
					m_entities[j]->Stun(0.1);

					m_entities[i]->setPosition(Vector2D(eR.x, eR.y - push * eMult), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x, oR.y + push * oMult), 0, 0);
				}
				else {
					m_entities[i]->setVelocityY(1);
					m_entities[j]->setVelocityY(-1);
					m_entities[i]->Stun(0.1);
					m_entities[j]->Stun(0.1);

					m_entities[i]->setPosition(Vector2D(eR.x, eR.y + push * eMult), 0, 0);
					m_entities[j]->setPosition(Vector2D(oR.x, oR.y - push * oMult), 0, 0);
				}
			}
		}
	}
}

void GameManager::DrawUi()
{
	//Health & mana
	int mana = m_player->getMana(), maxMana = m_player->getMaxMana();
	int hp = m_player->getHp(), maxHp = m_player->getMaxHp();
	float manaMulti = (float)mana / maxMana;
	float hpMulti = (float)hp / maxHp;


	//on est pas des sagoin
	int barWidth = 300;
	int barHeight = 70;
	int barInter = 40;
	int startX = 40;
	int startY = 40;



	SDL_SetRenderDrawColor(m_renderer, 255, 0, 0, 255);
	SDL_Rect partialLifeRect = { startX, startY, barWidth * hpMulti, barHeight };
	SDL_RenderFillRect(m_renderer, &partialLifeRect);


	//bordure
	SDL_Rect LifeRect = { startX, startY, barWidth, barHeight };
	for (int t = 0; t < 3; t++) // y'en a trois pour qu'on vois bien sinon c'est tt petit
	{
		SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);

		SDL_Rect border = { LifeRect.x - t, LifeRect.y - t, LifeRect.w + t * 2, LifeRect.h + t * 2 };
		SDL_RenderDrawRect(m_renderer, &border);
	}

	SDL_SetRenderDrawColor(m_renderer, 0, 0, 255, 255);
	SDL_Rect partialManaRect = { startX, startY + barHeight + barInter, barWidth * manaMulti, barHeight };
	SDL_RenderFillRect(m_renderer, &partialManaRect);

	SDL_Rect ManaRect = { startX , startY + barHeight + barInter, barWidth, barHeight };
	for (int t = 0; t < 3; t++) // y'en a trois pour qu'on vois bien sinon c'est tt petit
	{
		SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);

		SDL_Rect border = { ManaRect.x - t, ManaRect.y - t, ManaRect.w + t * 2, ManaRect.h + t * 2 };
		SDL_RenderDrawRect(m_renderer, &border);
	}


	//inv
	{
		int slotSize = 64;
		int slotInter = 16;
		int startY = 772;
		int maxSize = m_inventorySize;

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

std::string GameManager::saveFilePath(int slot)
{
	return "save_" + std::to_string(slot + 1) + ".json";
}

bool GameManager::hasAnySave() const
{
	return m_saves[0].valid || m_saves[1].valid || m_saves[2].valid;
}

Item* GameManager::createItemFromName(const std::string& name)
{
	if (name == "LoveSword")        return new LoveSword();
	if (name == "RedStaff")         return new RedStaff();
	if (name == "Bow")              return new Bow();
	if (name == "Axe")              return new Axe();
	if (name == "Club")             return new Club();
	if (name == "DoubleAxe")        return new DoubleAxe();
	if (name == "FatSword")         return new FatSword();
	if (name == "GoldenKnife")      return new GoldenKnife();
	if (name == "GoldenSword")      return new GoldenSword();
	if (name == "GreenStaff")       return new GreenStaff();
	if (name == "Hammer")           return new Hammer();
	if (name == "Knife")            return new Knife();
	if (name == "Mass")             return new Mass();
	if (name == "NiceSword")        return new NiceSword();
	if (name == "RustedSword")      return new RustedSword();
	if (name == "SilverBigSword")   return new SilverBigSword();
	if (name == "SilverButtonKnife") return new SilverButtonKnife();
	if (name == "SilverRapier")     return new SilverRapier();
	if (name == "SilverSword")      return new SilverSword();
	if (name == "Spear")            return new Spear();
	if (name == "Sword")            return new Sword();
	if (name == "Sword2")           return new Sword2();
	if (name == "SmallHealPotion")  return new SmallHealPotion();
	if (name == "BigHealPotion")    return new BigHealPotion();
	if (name == "SmallManaPotion")  return new SmallManaPotion();
	if (name == "BigManaPotion")    return new BigManaPotion();
	return nullptr;
}

void GameManager::saveGame(int slot)
{
	if (slot < 0 || slot >= 3) return;

	json j;
	j["persoIndex"] = (int)m_playerPerso;
	j["maxHp"] = getPersoStats((PersoType)(m_playerPerso)).health;
	j["maxMana"] = getPersoStats((PersoType)(m_playerPerso)).mana;
	j["speed"] = getPersoStats((PersoType)(m_playerPerso)).speed;
	j["coins"] = m_playerCoins;

	json inv = json::array();
	for (int i = 0; i < 9; i++) {
		if (m_inventory[i]) inv.push_back(m_inventory[i]->typeName());
		else                inv.push_back(nullptr);
	}
	j["inventory"] = inv;
	j["Skill"] = m_skillUnlocked;
	std::ofstream f(saveFilePath(slot));
	f << j.dump(2);

	//cache
	m_saves[slot].valid = true;
	m_saves[slot].persoIndex = (int)m_playerPerso;
	m_saves[slot].maxHp = m_playerMaxHealth;
	m_saves[slot].maxMana = m_playerMaxMana;
	m_saves[slot].speed = m_playerSpeed;
	m_saves[slot].coins = m_playerCoins;
	for (int i = 0; i < 9; i++)
		m_saves[slot].inventory[i] = m_inventory[i] ? m_inventory[i]->typeName() : "";
}

void GameManager::loadSave(int slot)
{
	if (slot < 0 || slot >= 3 || !m_saves[slot].valid) return;

	const SaveData& s = m_saves[slot];
	m_playerPerso = (PersoType)s.persoIndex;
	m_playerMaxHealth = s.maxHp;
	m_playerMaxMana = s.maxMana;
	m_playerSpeed = s.speed;
	m_playerCoins = s.coins;
	for (int i = 0; i < SKILL_COUNT; i++) {
		m_skillUnlocked[i] = s.skillUnlocked[i];
	}
	loadMenuAnimator(m_playerPerso);

	launchGame(false);

	for (int i = 0; i < 9; i++) {
		if (!s.inventory[i].empty()) {
			Item* item = createItemFromName(s.inventory[i]);
			if (item) { item->isEquipped = true; m_inventory[i] = item; }
		}
	}
}

void GameManager::deleteSave(int slot)
{
	if (slot < 0 || slot >= 3) return;
	std::remove(saveFilePath(slot).c_str());
	m_saves[slot] = SaveData{};
}

void GameManager::loadAllSaves()
{
	for (int i = 0; i < 3; i++) {
		std::ifstream f(saveFilePath(i));
		if (!f.is_open()) continue;
		m_saves[i].valid = true;
		try {
			json j = json::parse(f);
			m_saves[i].persoIndex = j["persoIndex"].get<int>();
			m_saves[i].maxHp = j["maxHp"].get<int>();
			m_saves[i].maxMana = j["maxMana"].get<int>();
			m_saves[i].speed = j["speed"].get<float>();
			m_saves[i].coins = j["coins"].get<int>();
			for (int k = 0; k < 9; k++) {
				auto& entry = j["inventory"][k];
				m_saves[i].inventory[k] = entry.is_null() ? "" : entry.get<std::string>();
			}
			for (int k = 0; k < SKILL_COUNT; k++) {
				m_saves[i].skillUnlocked[k] = j["Skill"][k];
			}

		}
		catch (...) {} //json corrompu
	}
}
