#pragma once

#include "Actor/Actor.h"
#include "Utill/Timer.h"

using namespace wanted;

class EnemySpawner : public Actor
{
	RTTI_DECLARATIONS(EnemySpawner, Actor)

public:
	EnemySpawner();

public:
	virtual void Tick(float deltaTime)	override;

	void SpawnEnemy(float f);

private:
	Timer timer;

};

