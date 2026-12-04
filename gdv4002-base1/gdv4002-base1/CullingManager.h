#pragma once

#include "GameObject2D.h"

class CullingManager;

// CullingManager definition

class CullingManager {
	struct Item {
		GameObject2D* ptr;
		Item* next;
		
		Item(GameObject2D* ptr);
	};

private:
	Item* first;
	Item* last;
	
public:
	static CullingManager* instance;
	
	CullingManager();

	void queueObject(GameObject2D* object);
	void process();
};
