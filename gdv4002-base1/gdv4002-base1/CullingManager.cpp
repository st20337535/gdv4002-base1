#include "CullingManager.h"
#include "Engine.h"

// Singleton

CullingManager* CullingManager::instance = nullptr;

// CullingManager impl

CullingManager::CullingManager() = default;

void CullingManager::queueObject(GameObject2D* object) {
	this->queue.push(object);
}

void CullingManager::process() {
	while (!this->queue.empty()) {
		GameObject2D* object = this->queue.front();
		if (object != nullptr)
			deleteObject(object);
		this->queue.pop();
	}
}