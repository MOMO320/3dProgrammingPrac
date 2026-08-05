#include <iostream>
#include <cmath>
#include <random>
#include <string>


using namespace std;

struct Vec3
{
	float x;
	float y;
	float z;
};

// 원점에서 벡터 끝까지의 길이를 계산한다.
float length(const Vec3& vec)
{
	// sqrt 제곱 하는 계산
	return std::sqrt(
		vec.x * vec.x +
		vec.y * vec.y +
		vec.z * vec.z
	);
}

// 두 점 사이의 거리를 게산한다.
float distance(const Vec3& a, const Vec3& b)
{
	Vec3 distance = { b.x - a.x, b.y - a.y , b.z - a.z };

	return length(distance);
}

float getRandomNumber()
{
	// static 선언해주어 함수 호출시 난수 엔진을 생성하지 않게 처리
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_int_distribution<int> dis(1, 10);

	return static_cast<float>(dis(gen));
}

bool isGoal(Vec3& a, Vec3& b)
{
	return (distance(a, b) < 1);
}

std::string getResult(Vec3& a, Vec3& b)
{
	std::string res = "";
	const float currentDistance = distance(a, b);
	if (5 >= currentDistance && currentDistance >= 2)
	{
		res = "거의 다와갑니다.";
	}
	else if (2 > currentDistance && currentDistance >= 1)
	{
		res = "가깝습니다!!!";
	}
	else if (currentDistance < 1)
	{
		res = "찾았습니다!! 얄루~~!!";
	}
	else
	{
		res = "멀었습니다. ㅋㅋㅋ";
	}
		
	return res;
}

void printVec3Trans(Vec3 player, Vec3 treasure)
{
	char buffer[256];
	snprintf(
		buffer,
		sizeof(buffer),
		"player : %.2f, %.2f, %.2f / treasure : %.2f, %.2f, %.2f [ distance : %.2f]",
		player.x, player.y, player.z,
		treasure.x, treasure.y, treasure.z
		, distance(player, treasure)
	);

	cout << buffer << endl;
}

void miniGame()
{
	cout << "미니 게임 >> 보물 찾기에 오신것을 환영합니다." << endl;
	cout << "보물 위치를 랜덤하게 배치하고 있습니다..." << endl;

	Vec3 player = { 0.f , 0.f, 0.f };
	Vec3 treasure = { getRandomNumber(), getRandomNumber(), 0 };

	cout << "----- 배치가 완료 되었습니다. -----" << endl;
	cout << " [ 조작 방법 : w, a, s, d ] " << endl;

	char input;
	while (!isGoal(player, treasure))
	{
		std::cout << "입력 하시오 : ";
		std::cin >> input;
		switch (input)
		{
		case 'w' : 
			player.y -= 1;
			break;

		case 'a' :
			player.x -= 1;
			break;

		case 's' :
			player.y += 1;
			break;

		case 'd' :
			player.x += 1;
			break;

			default:
				break;
		}

		cout << getResult(player, treasure) << endl;
		printVec3Trans(player, treasure);
	}

	cout << "[[[[[  골!! 보물을 찾으셨습니다!! ]]]]" << endl;
}

int main()
{
	//Vec3 point = { 2.0f, 3.0f, 6.0f };

	//std::cout << "벡터 길이: " << length(point) << '\n';

	//Vec3 a = { 1.0f, 2.0f, 0.0f };
	//Vec3 b = { 4.0f, 6.0f, 0.0f };

	//std::cout << " 두 점 사이의 거리 : " << distance(a, b) << '\n';

	miniGame();

	return 0;
}