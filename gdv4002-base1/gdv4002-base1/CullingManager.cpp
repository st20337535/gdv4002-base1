#include "CullingManager.h"
#include "Engine.h"

// Singleton

CullingManager* CullingManager::instance = nullptr;

// CullingManager impl

CullingManager::CullingManager() {
	this->first = nullptr;
	this->last = nullptr;
}

void CullingManager::queueObject(GameObject2D* object) {
	Item* item = new Item(object);
	
	if (this->first == nullptr) {
		this->first = item;
		this->last = item;
		return;
	}

	if (this->last != nullptr)
		this->last->next = item;

	this->last = item;
}

void CullingManager::process() {
	Item* cursor = this->first;
	while (cursor != nullptr) {
		Item* next = cursor->next;
		deleteObject(cursor->ptr);
		delete cursor;
		cursor = next;
	}

	this->first = nullptr;
	this->last = nullptr;
}

// CullingManager::Item

CullingManager::Item::Item(GameObject2D* ptr) {
	this->ptr = ptr;
	this->next = nullptr;
}