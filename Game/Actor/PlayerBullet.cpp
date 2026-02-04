


#include "PlayerBullet.h"

PlayerBullet::PlayerBullet(const Vector2& position)
	: super("@", position, Color::Blue) 
{
}

PlayerBullet::~PlayerBullet()
{
}


void PlayerBullet::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	float yPosition = GetPosition().y;

	yPosition -= moveSpeed * deltaTime;

	if (yPosition < 0)
	{


		Destroy();
		return;

	}

	Vector2 newPos = GetPosition();
	newPos.y = (int)yPosition;
	

	//위치 갱신.
	SetPosition(newPos);


	
}