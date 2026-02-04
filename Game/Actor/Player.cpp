#include "Player.h"
#include "Core/Input.h"
#include "Engine/Engine.h"
#include "PlayerBullet.h"
#include "Level/GameLevel.h"

Player::Player()
	: super("<=A=>", Vector2::Zero, Color::Green),
	fireMode(FireMode::Normal)
{
	// 생성 위치 설정.
	int xPosition = (Engine::Get().GetWidth() / 2) - (width / 2);
	int yPosition = Engine::Get().GetHeight() - 2;
	SetPosition(Vector2(xPosition, yPosition));


	timer.SetTargetTime(fireInterval);
}

Player::~Player()
{
}



void Player::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	if (Input::Get().GetKeyKey(VK_ESCAPE))
	{
		Engine::Get().QuitEngine();
	}


	//경과 시간 업뎃.


	timer.Tick(deltaTime);
	//elapsedTime += deltaTime;



	// 좌우 방향키 입력처리.
	if (Input::Get().GetKeyKey(VK_LEFT))
	{
		MoveLeft();
	}
	if (Input::Get().GetKeyKey(VK_RIGHT))
	{
		MoveRight();
	}



	if (fireMode == FireMode::Normal)
	{
		if (Input::Get().GetKeyDown(VK_SPACE))
		{
			Fire();
		}
	}
	else if (fireMode == FireMode::Repeat)
	{
		if (Input::Get().GetKeyKey(VK_SPACE))
		{
			Fire();
		}
	}
	
	//발사 모드 전환.
	if (Input::Get().GetKeyDown('R'))
	{
		int mode = static_cast<int>(fireMode);

		mode = 1 - mode;
		fireMode = static_cast<FireMode>(mode);
	}
	
}

void Player::MoveRight()
{
	// 오른쪽 이동 처리.
	position.x += 1;

	// 좌표 검사.
	// "<-=A=->"
	if (position.x + width > Engine::Get().GetWidth())
	{
		position.x -= 1;
	}
}

void Player::MoveLeft()
{
	// 왼쪽 이동 처리.
	position.x -= 1;

	// 좌표 검사.
	if (position.x < 0)
	{
		position.x = 0;
	}
}

void Player::Fire()
{
	timer.Reset();
	//elapsedTime = 0.0f;

	Vector2 bulletPos(position.x + int(width/2) -1 , position.y);

	GetOwner()->AddNewActor(new PlayerBullet(bulletPos));

}

void Player::FireInterval()
{
	if (!CanShot() || fireMode == FireMode::Repeat)
	{
		return;
	}

	Fire();
}


bool Player::CanShot()
{
	return timer.IsTimeOut();
}
