#pragma once

#include "Actor/Actor.h"
#include "Actor/Enemy.h"
#include "Utill/Timer.h"

using namespace wanted;

class Enemy : public Actor
{
	RTTI_DECLARATIONS(Enemy, Actor)

		// 이동 방향 열거형
		enum class MoveDirection
	{
		None = -1,
		Left,
		Right,
	};

public:
	Enemy(const char* image = "(oOo)", int  yPosition =5);
	~Enemy();


	virtual void Tick(float deltaTime) override;


	//데미지 받았을때 함수.
	void OnDamaged();

private:

	MoveDirection direction = MoveDirection::None;

	//조ㅘ우 이동 처리
	float xPos = 0.0f;
	float moveSpeed = 5.0f;


	//: 발사 타이머.
	Timer timer;

};

