#include <iostream>
#include <Windows.h>

#include "Utill/utill.h"
#include "Render/Renderer.h"
#include "Actor.h"
#include "Math/color.h"
#include "Engine/Engine.h"

namespace wanted
{

	Actor::Actor(const char* image ,
		const Vector2& position,
		Color color)
		: position(position), color(color)
	{

		size_t length = strlen(image) + 1;
		this->image = new char[length];
		strcpy_s(this->image, length, image);

		width = length;
	}

	Actor::~Actor()
	{
		SafeDeleteArray(image);

	}


	//게임 플레이 이벤트
	void Actor::BeginPlay()
	{
		//이벤트를 받은 후에는 플래그 설정.
		hasBeganPlay = true;
	}
	void Actor::Tick(float deltaTime)
	{
	}
	void Actor::Draw()
	{
		//Renderer::Draw(position, image, color);
		Renderer::Get().Submit(
			image, position, color, sortingorder);
	}

	void Actor::Destroy()
	{
		destroyRequested = true;
		OnDestroy();
	}

	void Actor::OnDestroy()
	{
	}

	void Actor::QuitGame()
	{
		Engine::Get().QuitEngine();
	}

	bool Actor::TestIntersect(const Actor* const other)
	{
		//aabb
		//x좌표만 고려하면됨 y는 크기가 1이기 때문...
		int xMin = position.x;
		int xMax = position.x + width - 1;


		//충돌을 비교할 다른액터의 x좌표 정보
		int otherXMin = other->GetPosition().x;
		int otherXMax = other->position.x + other->width - 1;


		//안겹치는지 조건 확인
		if (otherXMin > xMax)
		{
			return false;
		}
		else if (otherXMax < xMin)
		{
			return false;
		}
		
		return position.y == other->position.y;
	}

	void Actor::SetPosition(const Vector2& newPosition)
	{
		//Renderer::Draw(position, ' '); //이전 위치 지우기.

		if (position == newPosition)
		{
			return;
		}

		position = newPosition;

	}



}