#include "Animator.h"

#include "../nlohmann/json.hpp"
#include <fstream>

using json = nlohmann::json;

void Animator::loadFromJson(const char* _path)
{
	std::ifstream file(_path);
	json j = json::parse(file);

	m_animationSet.frameHeight = j["frame_size"]["height"];
	m_animationSet.frameWidth = j["frame_size"]["width"];

	for (auto& [name, anim] : j["animations"].items())
	{
		AnimationClip ac;

		ac.loop = anim["loop"].get<bool>();
		ac.frameTime = anim["frame_time"].get<float>();

		for (auto& frame : anim["frames"])
			ac.frames.push_back(frame.get<int>());
		m_animationSet.clips[name] = ac;
		if (m_currentAnimation.empty())
			m_currentAnimation = name;
	}

	m_currentFrame = 0;

}

void Animator::addClip(const std::string& _name, std::vector<int> _frames, float _frameTime, bool _loop, int _frameWidth, int _frameHeight)
{
	AnimationClip clip;
	clip.frames = _frames;
	clip.frameTime = _frameTime;
	clip.loop = _loop;
	m_animationSet.clips[_name] = clip;
	m_animationSet.frameWidth = _frameWidth;
	m_animationSet.frameHeight = _frameHeight;
	if (m_currentAnimation.empty())
		m_currentAnimation = _name;
}

void Animator::play(std::string _name)
{
	if (m_animationSet.clips.count(_name) < 1)
		return;

	if (m_currentAnimation == _name)
		return;

	m_currentAnimation = _name;
	m_currentFrame = 0;
}

void Animator::update(float _dt, SDL_Texture* _texture)
{
	m_timer += _dt;

	const AnimationClip& clip = getCurrentClip();

	if (m_timer < clip.frameTime)
		return;

	m_currentFrame++;
	m_timer = 0.f;

	const auto& frames = clip.frames;
	if (m_currentFrame >= (int)frames.size())
	{
		if (clip.loop)
			m_currentFrame = 0;
		else
		{
			m_currentFrame = (int)frames.size() - 1;
			return;
		}
	}

	int texW = 0;
	SDL_QueryTexture(_texture, nullptr, nullptr, &texW, nullptr);
	int cols = texW / m_animationSet.frameWidth;

	int col = frames[m_currentFrame] % cols;
	int row = frames[m_currentFrame] / cols;

	m_srcRect = { col * m_animationSet.frameWidth, row * m_animationSet.frameHeight, m_animationSet.frameWidth, m_animationSet.frameHeight };
}

void Animator::draw(SDL_Renderer* _renderer, SDL_Texture* _texture, SDL_FRect _destination, float _rotation, SDL_FPoint _center, SDL_RendererFlip _flip)
{
	if (m_hasDrawSize) {
		float cx = _destination.x + _destination.w / 2.f;
		float cy = _destination.y + _destination.h / 2.f;
		_destination = { cx - m_drawSize.x / 2.f, cy - m_drawSize.y / 2.f, m_drawSize.x, m_drawSize.y };
	}
	_destination.x += m_offset.x;
	_destination.y += m_offset.y;
	SDL_RenderCopyExF(_renderer, _texture, &m_srcRect, &_destination, _rotation, &_center, _flip);

}

bool Animator::isFinished() const
{
	const AnimationClip& clip = getCurrentClip();
	if (clip.loop)
		return false;
	return m_currentFrame >= (int)clip.frames.size() - 1;
}

const AnimationClip& Animator::getCurrentClip() const
{
	auto it = m_animationSet.clips.find(m_currentAnimation);
	if (it != m_animationSet.clips.end())
		return it->second;

	static AnimationClip empty{};
	return empty;
}
