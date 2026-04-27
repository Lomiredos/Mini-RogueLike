#include "GameManager.h"
#include "Entity.h"
#include <SDL_image.h>
#include <iostream>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <fstream>

#include "Player.h"
#include "Wall.h"

std::mt19937 GameManager::m_mt;

int GameManager::init(const char* _title, int _width, int _height, Uint32 _flags)
{

	//Load de tous SDL
	if (SDL_Init(SDL_INIT_VIDEO) != 0) return 1;

	m_window = SDL_CreateWindow("_titme",
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		_width, _height, _flags);
	if (!m_window) return 1;

	m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED);
	if (!m_renderer) return 1;

	if (IMG_Init(IMG_INIT_PNG) == 0) return 1;

	if (TTF_Init() != 0) return 1;
	m_font = TTF_OpenFont("KiwiSoda.ttf", 72);
	if (!m_font) return 1;
	m_fontSmall = TTF_OpenFont("KiwiSoda.ttf", 32);
	if (!m_fontSmall) return 1;

	m_mt = std::mt19937(time(NULL));

	m_cam = { 435, 435, 0, 0 };


	m_running = true;

	m_windowSize = { (float)_width, (float)_height };

	m_soundManager.init();
	m_soundManager.loadMusic("music", "assets/sounds/music.mp3");
	m_soundManager.playMusic("music");

	return 0;
}


void GameManager::run()
{
	m_clock.tick();

	const int fps = 60;
	const float desiredDelta = 1000.f / fps;

	while (m_running) {
		handleInput();
		update(m_clock.delta);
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
	if (m_font) TTF_CloseFont(m_font);
	TTF_Quit();

	if (m_renderer) SDL_DestroyRenderer(m_renderer);
	if (m_window) SDL_DestroyWindow(m_window);
	SDL_Quit();
}


void GameManager::update(float _dt)
{
	if (m_state == GameState::PLAYING) {
		m_cam.x = m_player->getPosition().x - m_windowSize.x / 2;
		m_cam.y = m_player->getPosition().y - m_windowSize.y / 2;
	}

	for (Entity* e : m_entities) {
		e->update(_dt);
	}

	for (size_t i = 0; i < m_entities.size(); i++) {
		for (size_t j = i + 1; j < m_entities.size(); j++)
		{
			if (!m_entities[i]->collision(m_entities[j]->getRect())) continue;

			if (m_entities[i]->isStatic() && m_entities[j]->isStatic()) continue;

			SDL_FRect eR = m_entities[i]->getRect();
			SDL_FRect oR = m_entities[j]->getRect();

			float overlapX = std::min(eR.x + eR.w, oR.x + oR.w) - std::max(eR.x, oR.x);
			float overlapY = std::min(eR.y + eR.h, oR.y + oR.h) - std::max(eR.y, oR.y);

			Vector2D overlap = { overlapX, overlapY };

			float eMult = 0.5f;
			float oMult = 0.5f;

			if (m_entities[i]->isStatic()) {
				eMult = 0.f;
				oMult = 1.f;
			}

			if (m_entities[j]->isStatic()) {
				eMult = 1.f;
				oMult = 0.f;
			}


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

void GameManager::render()
{
	SDL_SetRenderDrawColor(m_renderer, 30, 30, 40, 255);
	SDL_RenderClear(m_renderer);


	SDL_Color white = { 255, 255, 255, 255 };
	SDL_Color yellow = { 0, 255, 0, 255 };
	SDL_Color grey = { 255, 0, 0, 255 };

	if (m_state == GameState::START) {

		char timeBuf[18] = "Mini-RogueLike";
		renderText(timeBuf, (int)(m_windowSize.x / 2.f), 80, white, m_font, true);

		SDL_FRect play = { m_windowSize.x / 2 - 150, m_windowSize.y / 3, 300, 120 };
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

	for (Entity* e : m_entities) {
		e->render(m_renderer, m_cam);
	}

	SDL_RenderPresent(m_renderer);
}

void GameManager::handleInput()
{
	if (!m_inputManager.update()) { //quit par la croix
		m_running = false;
		return;
	}
	if (m_state == GameState::PLAYING) {
		int velx = 0;
		int vely = 0;

		if (m_inputManager.IsKeyHeld(SDLK_q) || m_inputManager.IsKeyHeld(SDLK_LEFT))  velx -= 1;
		if (m_inputManager.IsKeyHeld(SDLK_d) || m_inputManager.IsKeyHeld(SDLK_RIGHT)) velx += 1;
		if (m_inputManager.IsKeyHeld(SDLK_z) || m_inputManager.IsKeyHeld(SDLK_UP))    vely -= 1;
		if (m_inputManager.IsKeyHeld(SDLK_s) || m_inputManager.IsKeyHeld(SDLK_DOWN))  vely += 1;

		Vector2D vel(velx, vely);
		m_player->setVelocity(vel.Normalized());
	}

	if (m_inputManager.IsMouseDown(1)) {
		switch (m_state) {
		case (GameState::START):
			SDL_FRect play = { m_windowSize.x / 2 - 150, m_windowSize.y / 3, 300, 120 };
			SDL_FRect quit = { m_windowSize.x / 2 - 150, m_windowSize.y / 3 * 2, 300, 120 };
			if (mouseInRect(play)) launchGame();
			if (mouseInRect(quit)) m_running = false;

			break;
		}
	}
}

bool GameManager::isInBounds(SDL_FRect _A, SDL_FRect _B)
{
	return (_B.x + _B.w > _A.x
		&& _B.x < _A.x + _A.w) && (
			_B.y + _B.h > _A.y
			&& _B.y < _A.h);
}

void GameManager::renderText(const char* text, int x, int y, SDL_Color color, TTF_Font* font, bool centered)
{
	// SDL_ttf cree une surface a chaque appel, on la detruit juste apres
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
	std::uniform_int_distribution<int> dist_pos(15, 45);


	Vector2D pos = { (float)dist_pos(m_mt), (float)dist_pos(m_mt) };

	SDL_FRect rect = { pos.x * 32, pos.y * 32, 16, 16 };
	m_player = createEntity<Player>(rect, 0.3f);

	createMaze(pos.x, pos.y);


}
void GameManager::createMaze(int _posX, int _posY) {
	std::uniform_int_distribution<int> dist_pos(0, 55);
	std::uniform_int_distribution<int> dist_size(15, 22);

	createRoom({ (float)_posX - 5, (float)_posY - 5 , 10, 10 });

}


void GameManager::createRoom(SDL_FRect _rect) {

	SDL_FRect rect;
	for (size_t x = 0; x < _rect.w; x++) {
		rect = { _rect.x * 32 + x * 32, _rect.y * 32 , 32, 32 };
		createEntity<Wall>(rect);

		rect = { _rect.x * 32 + x * 32, _rect.y * 32 + _rect.h * 32, 32, 32 };
		createEntity<Wall>(rect);
	}

	for (size_t y = 0; y < _rect.h; y++) {
		rect = { _rect.x * 32, _rect.y * 32 + y * 32, 32, 32 };
		createEntity<Wall>(rect);

		rect = { _rect.x * 32 + _rect.w * 32, _rect.y * 32 + y * 32, 32, 32 };
		createEntity<Wall>(rect);
	}

	rect = { _rect.x * 32 + _rect.w * 32, _rect.y * 32 + _rect.h * 32, 32, 32 };
	createEntity<Wall>(rect);
}


bool GameManager::mouseInRect(SDL_FRect _rect)
{
	Vector2D mouse = m_inputManager.getMousePos();
	return mouse.x >= _rect.x && mouse.x <= _rect.x + _rect.w
		&& mouse.y >= _rect.y && mouse.y <= _rect.y + _rect.h;
}
