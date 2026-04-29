#include "AssetsManager.h"


std::shared_ptr<Texture> AssetsManager::getTexture(std::string _name)
{

	if (m_textures.find(_name) == m_textures.end()) {
		return nullptr;
	}
	return m_textures[_name];
}

std::shared_ptr<Texture> AssetsManager::getTexture(SDL_Renderer* _renderer, std::string _name, const char* _path)
{
	if (m_textures.find(_name) != m_textures.end()) {
		return m_textures[_name];
	}
	std::shared_ptr<Texture> texture = std::shared_ptr<Texture>(new Texture(_path, _renderer));
	m_textures[_name] = texture;

	return m_textures[_name];
}

void AssetsManager::preloadAsync(const std::string& _name, const char* _path)
{

	if (m_textures.find(_name) != m_textures.end()) return; //Deja load

	m_textures[_name] = std::shared_ptr<Texture>(new Texture());
	m_loadQueue.push_back({ _name, std::string(_path) }); // on vien remplir le vecteur de commande
	++m_totalScheduled; // on a un truc de plus a load ++ avant car + opti, on a pas besoins de retourner la valeur comme avec val++

}

void AssetsManager::startBackgroundLoad()
{

	//donc le thread secondaire tourne sur ca, une fois que cette fonction est finis, le thread se libere tous seul
	m_bgThread = std::thread([this]() {
		for (auto& pair : m_loadQueue) {
			std::string name = pair.first, path = pair.second;
			Texture* tex = m_textures[name].get();
			tex->loadFromDisk(path.c_str()); //ici on est sur le thread 2, donc on load direct

			std::lock_guard<std::mutex> lock(m_pendingMutex); //on lock, pour pas que le thread 1 utilise m_pendingUplade en meme temps
			m_pendingUpload.push({ name, tex }); //on ajoute ce qu'on vien de faire 
		}
		m_loadQueue.clear();
		});
	//le lock est reset a chaque boucle for, on lock, on add, et ca unlock, comme ca si le thread 1 a besoins de m_pendingUpload entre deux loadfromdisk
	//il peut y acceder, si le truc est lock alors qu'on demande avec std::lock_guard<std::mutex> lock(m_pendingMutex), on attend jusqu'a ce qu'il sois plus lock


}

int AssetsManager::uploadPending(SDL_Renderer* _renderer)
{
	std::lock_guard<std::mutex> lock(m_pendingMutex);
	if (m_pendingUpload.empty()) return m_totalScheduled - m_uploadedCount;

	PendingUpload item = m_pendingUpload.front();
	m_pendingUpload.pop();
	item.texture->uploadToGPU(_renderer);
	++m_uploadedCount;
	return m_totalScheduled - m_uploadedCount;

}

bool AssetsManager::isLoadingComplete() const
{
	return m_uploadedCount.load() == m_totalScheduled.load();
}
