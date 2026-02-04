#include "Enemy.h"
#include "Utill//utill.h"
#include "Engine/Engine.h"
#include "Actor/EnemyBullet.h"
#include "Level/GameLevel.h"

Enemy::Enemy(const char* image, int yPosition)
	: super(image)
{
	//랜덤
	int random = Utill::RandomRange(1, 10);

	if (random % 2 == 0)
	{
		direction = MoveDirection::Left;
		xPos = static_cast<int>(Engine::Get().GetWidth() - width - 1);
	}
	else
	{
		direction = MoveDirection::Right;
		xPos = 0.0f;
	}
	//

	SetPosition(Vector2(xPos, yPosition));


	// 발사 타이머 목표 시간 설정.
	timer.SetTargetTime(Utill::RandomRange(1.0f, 3.0f));

	//
}

Enemy::~Enemy()
{
}

void Enemy::Tick(float deltaTime)
{

	//이동 처리.
	float dir = direction == MoveDirection::Left ? -1.0f : 1.0f;
	xPos = xPos + moveSpeed * dir * deltaTime;

	//좌표검사.
	if (xPos + width < 0)
	{
		Destroy();
		return ;
	}

	if (xPos > Engine::Get().GetWidth() -1 )
	{
		Destroy();
		return;
	}


	//위치 설정.
	SetPosition(Vector2(int(xPos), position.y));


	//발사 타이머...
	timer.Tick(deltaTime);
	if (!timer.IsTimeOut())
	{
		return;
	}

	timer.Reset();


	//적 탄약 발사.
	//todo: 적 탄약
	GetOwner()->AddNewActor(new EnemyBullet(
		Vector2(position.x + width / 2, position.y),
		Utill::RandomRange(10.0f, 20.0f)
	));

}

void Enemy::OnDamaged()
{

	Destroy();

	// todo: 이펙트 생성...
}
