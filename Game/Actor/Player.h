#pragma once

#include "Actor/Actor.h"
#include "Utill/Timer.h"

using namespace wanted;

class Player : public Actor
{

	enum FireMode {
		None = -1,
		Normal = 0,
		Repeat = 1,
		MAX
	};

	RTTI_DECLARATIONS(Player, Actor)



public:
	Player();
	~Player();

private:
	virtual void Tick(float deltaTime) override;

	// 오른쪽으로 이동하는 함수.
	void MoveRight();
	
	// 왼쪽으로 이동하는 함수.
	void MoveLeft();


	void Fire();


	void FireInterval();


	//발사 가능여부 확인 함수.
	bool CanShot();

private:

	FireMode fireMode = FireMode::None;

	float elapsedTime = 0.0f;

	float fireInterval = 0.2f;


	//타이머변수
	Timer timer;

};

