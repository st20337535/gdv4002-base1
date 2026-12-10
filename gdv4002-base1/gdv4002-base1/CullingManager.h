#pragma once

#include "GameObject2D.h"
#include <queue>

// CullingManager definition

class CullingManager {
private:
	std::queue<GameObject2D*> queue = {};
	
public:
	static CullingManager* instance;
	
	CullingManager();

	void queueObject(GameObject2D* object);
	void process();
};
