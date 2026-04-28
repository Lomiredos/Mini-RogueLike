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

	m_window = SDL_CreateWindow(_title,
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


	m_texture = IMG_LoadTexture(m_renderer, "assets/TileSet.png");
	SDL_SetTextureBlendMode(m_texture, SDL_BLENDMODE_BLEND);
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
		Vector2D NextPos = e->getPosition() + e->getVelocity() * e->getSpeed() * _dt;
		int tx = (int)(NextPos.x / 32), ty = (int)(NextPos.y / 32);
		if (tx < 0 || ty < 0 || tx >= m_mapDown.size() || ty >= m_mapDown.size()) continue;

		if (isWalkable(m_mapDown[(int)(NextPos.x / 32)][(int)(NextPos.y / 32)].type))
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

	for (size_t x = 0; x < m_mapDown.size(); x++) {
		for (size_t y = 0; y < m_mapDown[x].size(); y++) {
			if (m_mapDown[x][y].type == Tile::EMPTY) continue;

			SDL_Rect srcRect = getRectFromId(m_mapDown[x][y].type);
			SDL_Rect rect = { x * 32, y * 32, 32, 32 };
			rect.x -= m_cam.x;
			rect.y -= m_cam.y;
			SDL_RenderCopy(m_renderer, m_texture, &srcRect, &rect);
		}
	}

	for (Entity* e : m_entities) {
		e->render(m_renderer, m_cam);
	}

	for (size_t x = 0; x < m_mapUp.size(); x++) {
		for (size_t y = 0; y < m_mapUp[x].size(); y++) {
			if (m_mapUp[x][y].type == Tile::EMPTY) continue;
			SDL_Rect srcRect = getRectFromId(m_mapUp[x][y].type);

			SDL_Rect rect = { x * 32, y * 32, 32, 32 };
			if (m_mapUp[x][y].type == Tile::WALL_TOP_LEFT) rect.w = 30; //juste moi je trouve que ca rend mieux
			if (m_mapUp[x][y].type == Tile::WALL_TOP_RIGHT) rect.x += 2; //same
			rect.x -= m_cam.x;
			rect.y -= m_cam.y;
			SDL_RenderCopy(m_renderer, m_texture, &srcRect, &rect);
		}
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
		if (m_inputManager.IsKeyDown(SDLK_g))  launchGame();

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
			&& _B.y < _A.y + _A.h);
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

	do {
		m_mapDown.resize(110);
		for (int i = 0; i < m_mapDown.size(); i++) m_mapDown[i].resize(m_mapDown.size());

		for (int i = 0; i < m_mapDown.size(); i++) {
			for (int j = 0; j < m_mapDown.size(); j++) {
				m_mapDown[i][j].type = Tile::EMPTY;
			}
		}

		m_mapUp.resize(110);
		for (int i = 0; i < m_mapUp.size(); i++) m_mapUp[i].resize(m_mapUp.size());

		for (int i = 0; i < m_mapUp.size(); i++) {
			for (int j = 0; j < m_mapUp.size(); j++) {
				m_mapUp[i][j].type = Tile::EMPTY;
			}
		}


		std::uniform_int_distribution<int> dist_pos(15, 45);


		Vector2D pos = { (float)dist_pos(m_mt), (float)dist_pos(m_mt) };

		SDL_FRect rect = { pos.x * 32, pos.y * 32, 24, 24 };
		if (m_player == nullptr)
			m_player = createEntity<Player>(rect, 0.3f);
		else
			m_player->setPosition({ rect.x, rect.y });




		createMaze(pos.x, pos.y);

		//ouvrire les murs
		for (size_t x = 1; x < m_mapDown.size() - 2; x++) {
			for (size_t y = 1; y < m_mapDown[x].size() - 2; y++) {

				if (isWalkable(m_mapDown[x][y].type)) continue;

				if (isWalkable(m_mapDown[x - 1][y].type) && isWalkable(m_mapDown[x + 1][y].type) || (isWalkable(m_mapDown[x][y - 1].type) && isWalkable(m_mapDown[x][y + 1].type))) {

					std::uniform_int_distribution<int> dist_isBreak(1, 4);
					std::uniform_int_distribution<int> dist_floor(1, 8);
					m_mapDown[x][y] = { (Tile)(dist_isBreak(m_mt) == 1 ? (dist_floor(m_mt)) : 1) };
				}
			}
		}

		//virer les petit truc de con
		for (size_t x = 2; x < m_mapDown.size() - 2; x++) {
			for (size_t y = 2; y < m_mapDown[x].size() - 2; y++) {
				if (!isWall(m_mapDown[x][y].type)) continue;

				std::vector<std::pair<int, int>> group;
				CountAdj(x, y, group);

				if (group.size() < 9) {
					for (auto& p : group)
						m_mapDown[p.first][p.second].type = Tile::EMPTY;
				}
			}
		}



	} while (CountWalkableSize() < 500);



	//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	for (size_t x = m_mapDown.size() - 2; x > 1; x--) {
		for (size_t y = m_mapDown[x].size() - 2; y > 1; y--) {


			if (isWalkable(m_mapDown[x][y].type)) continue;


			bool up = isWalkable(m_mapDown[x][y + 1].type);
			bool down = isWalkable(m_mapDown[x][y - 1].type);

			bool left = isWalkable(m_mapDown[x - 1][y].type);
			bool right = isWalkable(m_mapDown[x + 1][y].type);

			//mur du haut & bas
			if (up || down) {

				//le sol est en dessous
				if (up) {

					if (!isWalkable(m_mapUp[x + 1][y].type) && !isWalkable(m_mapDown[x + 1][y].type) && m_mapUp[x + 1][y - 1].type == Tile::EMPTY)
						m_mapUp[x + 1][y - 1].type = Tile::WALL_OUTER_TOP_RIGHT;

					if (!isWalkable(m_mapUp[x - 1][y].type) && !isWalkable(m_mapDown[x - 1][y].type) && m_mapUp[x - 1][y - 1].type == Tile::EMPTY)
						m_mapUp[x - 1][y - 1].type = Tile::WALL_OUTER_TOP_LEFT;


					if (isWall(m_mapDown[x - 1][y].type) && isWall(m_mapDown[x + 1][y].type)) {
						m_mapDown[x][y].type = Tile::WALL_MID;
						m_mapUp[x][y - 1].type = Tile::WALL_TOP_MID;

					}
					else if (isWall(m_mapDown[x - 1][y].type))
					{
						m_mapDown[x][y].type = Tile::WALL_MID_LEFT;

						if (isWall(m_mapDown[x][y - 1].type))
							m_mapUp[x][y - 1].type = Tile::WALL_EDGE_BOTTOM_RIGHT;
						else {
							m_mapUp[x][y - 1].type = Tile::WALL_TOP_LEFT;
						}
					}
					else
					{
						m_mapDown[x][y].type = Tile::WALL_MID_RIGHT;

						if (isWall(m_mapDown[x][y - 1].type))
							m_mapUp[x][y - 1].type = Tile::WALL_EDGE_BOTTOM_LEFT;
						else {
							m_mapUp[x][y - 1].type = Tile::WALL_TOP_RIGHT;
							if (m_mapUp[x + 1][y - 1].type == Tile::EMPTY && isWall(m_mapDown[x + 1][y].type))
								m_mapUp[x + 1][y - 1].type = Tile::WALL_OUTER_TOP_RIGHT;
						}
					}
				}

				//dessus
				else if (down) { // condtion initile mais au cas ou
					m_mapDown[x][y].type = Tile::EMPTY;

					if (!isWalkable(m_mapDown[x - 1][y].type) && !isWalkable(m_mapDown[x + 1][y].type)) {
						m_mapUp[x][y].type = Tile::WALL_MID;
						m_mapUp[x][y - 1].type = Tile::WALL_TOP_MID;

					}
					else if (!isWalkable(m_mapDown[x - 1][y].type)) {

						m_mapUp[x][y].type = Tile::WALL_MID;

						if (!isWalkable(m_mapDown[x][y + 1].type)) {
							m_mapUp[x][y].type = Tile::WALL_EDGE_MID_RIGHT;
							if (m_mapUp[x][y + 1].type == Tile::EMPTY && !isWalkable(m_mapDown[x][y].type) && !isWall(m_mapDown[x][y + 1].type))
								m_mapUp[x][y + 1].type = Tile::WALL_OUTER_FRONT_LEFT;
						}

						m_mapUp[x][y - 1].type = Tile::WALL_TOP_LEFT;

					}
					else {


						m_mapUp[x][y].type = Tile::WALL_MID;
						if (!isWalkable(m_mapDown[x][y + 1].type)) {
							m_mapUp[x][y].type = Tile::WALL_EDGE_MID_LEFT;
							if (m_mapUp[x][y + 1].type == Tile::EMPTY && !isWalkable(m_mapDown[x][y].type) && !isWall(m_mapDown[x][y + 1].type))
								m_mapUp[x][y + 1].type = Tile::WALL_OUTER_FRONT_RIGHT;
						}

						m_mapUp[x][y - 1].type = Tile::WALL_TOP_RIGHT;


					}
				}
			}

			//mur gauche et droite
			else if (left || right) {
				if (left) {
					m_mapDown[x][y].type = Tile::EMPTY;
					if (m_mapUp[x][y].type == Tile::EMPTY)
						m_mapUp[x][y].type = Tile::WALL_EDGE_MIDDOWN_LEFT;
					if (m_mapUp[x][y - 1].type == Tile::EMPTY)
						m_mapUp[x][y - 1].type = Tile::WALL_EDGE_MIDDOWN_LEFT;
					if (m_mapUp[x][y + 1].type == Tile::EMPTY && !isWalkable(m_mapDown[x][y].type) && !isWall(m_mapDown[x][y + 1].type))
						m_mapUp[x][y + 1].type = Tile::WALL_OUTER_FRONT_RIGHT;
				}
				if (right) {
					m_mapDown[x][y].type = Tile::EMPTY;

					if (m_mapUp[x][y].type == Tile::EMPTY)
						m_mapUp[x][y].type = Tile::WALL_EDGE_MIDDOWN_RIGHT;
					if (m_mapUp[x][y - 1].type == Tile::EMPTY)
						m_mapUp[x][y - 1].type = Tile::WALL_EDGE_MIDDOWN_RIGHT;
					if (m_mapUp[x][y + 1].type == Tile::EMPTY && !isWalkable(m_mapDown[x][y].type) && !isWall(m_mapDown[x][y + 1].type))
						m_mapUp[x][y + 1].type = Tile::WALL_OUTER_FRONT_LEFT;
				}
			}


			else {
				m_mapDown[x][y].type = Tile::EMPTY;

			}
		}
	}



}
void GameManager::createMaze(int _posX, int _posY) {

	std::uniform_int_distribution<int> dist_pos(10, 80);
	std::uniform_int_distribution<int> dist_size(15, 22);

	createRoom({ (float)_posX - 5, (float)_posY - 5 , (float)dist_size(m_mt), (float)dist_size(m_mt) }, true);



}

void GameManager::createRoom(SDL_FRect _rect, bool _first) {

	createRect(_rect);

	std::uniform_int_distribution<int> dist_size(10, _rect.w == _rect.h ? _rect.w : std::max(_rect.w, _rect.h));
	std::uniform_int_distribution<int> dist_large(4, 8);
	std::uniform_int_distribution<int> dist_plaX(1, _rect.w);
	std::uniform_int_distribution<int> dist_plaY(1, _rect.h);



	bool exist[4];
	std::vector<int> index = { 2, 0, 3, 1 };
	int Cree = 1;
	for (int i = 0; i < 4; i++) {
		std::uniform_int_distribution<int> dist_exist(0, Cree * (_first ? 2 : 4));
		std::uniform_int_distribution<int> dist_whitch(0, 3 - i);
		bool succes = dist_exist(m_mt) == 1;
		int j = dist_whitch(m_mt);
		exist[index[j]] = succes;
		if (succes) Cree++;
		index[j] = index[3 - i];
	}

	float size = 0;
	float large = 0;
	float pla = 0;


	if (exist[0]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaX(m_mt) - large));
		createTunnel({ _rect.x + pla - large / 2, _rect.y - size + 1, large, size }, 0, 0);
	}

	if (exist[1]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaX(m_mt) - large));
		createTunnel({ _rect.x + pla - large / 2, _rect.y + _rect.h - 1, large, size }, 0, 1);
	}

	if (exist[2]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaY(m_mt) - large));
		createTunnel({ _rect.x - size + 1, _rect.y + pla - large / 2, size, large }, 0, 0);
	}

	if (exist[3]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaY(m_mt) - large));
		createTunnel({ _rect.x + _rect.w - 1, _rect.y + pla - large / 2, size, large }, 1, 0);
	}

}

void GameManager::createTunnel(SDL_FRect _rect, float anchorX, float anchorY)
{
	createRect(_rect);

	std::uniform_int_distribution<int> dist_what(1, 4);
	std::uniform_int_distribution<int> dist_size(5, 12);
	if (dist_what(m_mt) == 1)
		createRoom({ _rect.x + _rect.w * anchorX - 1, _rect.y + _rect.h * anchorY - 1, std::min(_rect.w, _rect.h) + dist_size(m_mt), std::min(_rect.w, _rect.h) + dist_size(m_mt) }, false);
	else
		createIntersection({ _rect.x + _rect.w * anchorX - 1, _rect.y + _rect.h * anchorY - 1, std::min(_rect.w, _rect.h) + 2, std::min(_rect.w, _rect.h) + 2 });

}

void GameManager::createIntersection(SDL_FRect _rect)
{
	createRect(_rect);

	std::uniform_int_distribution<int> dist_size(10, 19);
	std::uniform_int_distribution<int> dist_large(4, 8);
	std::uniform_int_distribution<int> dist_plaX(1, _rect.w);
	std::uniform_int_distribution<int> dist_plaY(1, _rect.h);



	bool exist[4];
	std::vector<int> index = { 2, 0, 3, 1 };
	int Cree = 1;
	for (int i = 0; i < 4; i++) {
		std::uniform_int_distribution<int> dist_exist(0, Cree * 3);
		std::uniform_int_distribution<int> dist_whitch(0, 3 - i);
		bool succes = dist_exist(m_mt) == 1;
		int j = dist_whitch(m_mt);
		exist[index[j]] = succes;
		if (succes) Cree++;
		index[j] = index[3 - i];
	}


	float size = 0;
	float large = 0;
	float pla = 0;


	if (exist[0]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaX(m_mt) - large));
		createTunnel({ _rect.x + pla - large / 2, _rect.y - size + 1, large, size }, 0, 0);
	}

	if (exist[1]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaX(m_mt) - large));
		createTunnel({ _rect.x + pla - large / 2, _rect.y + _rect.h - 1, large, size }, 0, 1);
	}

	if (exist[2]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaY(m_mt) - large));
		createTunnel({ _rect.x - size + 1, _rect.y + pla - large / 2, size, large }, 0, 0);
	}

	if (exist[3]) {
		size = dist_size(m_mt);
		large = dist_large(m_mt);
		pla = std::max(large, (float)(dist_plaY(m_mt) - large));
		createTunnel({ _rect.x + _rect.w - 1, _rect.y + pla - large / 2, size, large }, 1, 0);
	}
}

void GameManager::createRect(SDL_FRect _rect)
{

	for (size_t x = 0; x < _rect.w; x++) {
		for (size_t y = 0; y < _rect.h; y++) {


			int indexX = std::min((int)(m_mapDown.size() - 1 - m_mapDown.size() / 10), std::max(2 + (int)m_mapDown.size() / 10, (int)(_rect.x + x)));
			int indexY = std::min((int)(m_mapDown.size() - 1 - m_mapDown.size() / 10), std::max(2 + (int)m_mapDown.size() / 10, (int)(_rect.y + y)));

			if (isWalkable(m_mapDown[indexX][indexY].type)) continue;

			if (x == 0 || x == _rect.w - 1 || y == 0 || y == _rect.h - 1)
				m_mapDown[indexX][indexY] = { Tile::WALL_MID };

			else {

				std::uniform_int_distribution<int> dist_isBreak(1, 4);
				std::uniform_int_distribution<int> dist_floor(1, 8);
				m_mapDown[indexX][indexY] = { (Tile)(dist_isBreak(m_mt) == 1 ? (dist_floor(m_mt)) : 1) };
			}
		}
	}
}

int GameManager::CountWalkableSize()
{
	int count = 0;
	for (size_t x = 0; x < m_mapDown.size(); x++) {
		for (size_t y = 0; y < m_mapDown[x].size(); y++) {
			if (isWalkable(m_mapDown[x][y].type))
				count++;

		}
	}
	return count;
}

void GameManager::CountAdj(int _x, int _y, std::vector<std::pair<int, int>>& _visited)
{
	// Si déjà visité ou hors bounds → stop
	if (_x <= 1 || _x >= (int)m_mapDown.size() - 2) return;
	if (_y <= 1 || _y >= (int)m_mapDown[_x].size() - 2) return;

	// Si pas un mur → stop
	if (!isWall(m_mapDown[_x][_y].type)) return;

	// Si déjà dans la liste → stop
	for (auto& p : _visited)
		if (p.first == _x && p.second == _y) return;

	_visited.push_back({ _x, _y });

	CountAdj(_x - 1, _y, _visited);
	CountAdj(_x + 1, _y, _visited);
	CountAdj(_x, _y - 1, _visited);
	CountAdj(_x, _y + 1, _visited);
}


bool GameManager::mouseInRect(SDL_FRect _rect)
{
	Vector2D mouse = m_inputManager.getMousePos();
	return mouse.x >= _rect.x && mouse.x <= _rect.x + _rect.w
		&& mouse.y >= _rect.y && mouse.y <= _rect.y + _rect.h;
}

SDL_Rect GameManager::getRectFromId(Tile _tile)
{
	//fait avec une IA, comme l'enum class Tile


	switch (_tile) {

		// Sol
	case Tile::FLOOR_1: return { 16, 64, 16, 16 };
	case Tile::FLOOR_2: return { 32, 64, 16, 16 };
	case Tile::FLOOR_3: return { 48, 64, 16, 16 };
	case Tile::FLOOR_4: return { 16, 80, 16, 16 };
	case Tile::FLOOR_5: return { 32, 80, 16, 16 };
	case Tile::FLOOR_6: return { 48, 80, 16, 16 };
	case Tile::FLOOR_7: return { 16, 96, 16, 16 };
	case Tile::FLOOR_8: return { 32, 96, 16, 16 };

					  // Mur haut
	case Tile::WALL_TOP_LEFT:  return { 16,  0, 16, 16 };
	case Tile::WALL_TOP_MID:   return { 32,  0, 16, 16 };
	case Tile::WALL_TOP_RIGHT: return { 48,  0, 16, 16 };

							 // Mur milieu (tranche)
	case Tile::WALL_MID_LEFT:  return { 16, 16, 16, 16 };
	case Tile::WALL_MID:       return { 32, 16, 16, 16 };
	case Tile::WALL_MID_RIGHT: return { 48, 16, 16, 16 };

							 // Coins extérieurs
	case Tile::WALL_OUTER_TOP_LEFT:    return { 0, 136, 16, 16 };
	case Tile::WALL_OUTER_TOP_RIGHT:   return { 16, 136, 16, 16 };
	case Tile::WALL_OUTER_MID_LEFT:    return { 0, 152, 16, 16 };
	case Tile::WALL_OUTER_MID_RIGHT:   return { 16, 152, 16, 16 };
	case Tile::WALL_OUTER_FRONT_LEFT:  return { 0, 168, 16, 16 };
	case Tile::WALL_OUTER_FRONT_RIGHT: return { 16, 168, 16, 16 };

									 // Coins intérieurs
	case Tile::WALL_EDGE_TOP_LEFT:     return { 32, 120, 16, 16 };
	case Tile::WALL_EDGE_TOP_RIGHT:    return { 48, 120, 16, 16 };
	case Tile::WALL_EDGE_MID_LEFT:     return { 32, 136, 16, 16 };
	case Tile::WALL_EDGE_MID_RIGHT:    return { 48, 136, 16, 16 };
	case Tile::WALL_EDGE_MIDDOWN_LEFT: return { 32, 152, 16, 16 };
	case Tile::WALL_EDGE_MIDDOWN_RIGHT:return { 48, 152, 16, 16 };
	case Tile::WALL_EDGE_BOTTOM_LEFT:  return { 32, 168, 16, 16 };
	case Tile::WALL_EDGE_BOTTOM_RIGHT: return { 48, 168, 16, 16 };

									 // Jonctions en T
	case Tile::WALL_TSHAPE_BOTTOM_RIGHT: return { 64, 152, 16, 16 };
	case Tile::WALL_TSHAPE_BOTTOM_LEFT:  return { 80, 152, 16, 16 };
	case Tile::WALL_TSHAPE_RIGHT:        return { 64, 168, 16, 16 };
	case Tile::WALL_TSHAPE_LEFT:         return { 80, 168, 16, 16 };

	default: return { 0, 0, 0, 0 };
	}
}
