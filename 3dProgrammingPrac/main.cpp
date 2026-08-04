#include <iostream>
#include <vector>
#include <string>

using namespace std;

constexpr int SCREEN_WIDTH = 60;
constexpr int SCREEN_HEIGHT = 20;

// p = (x,y,z) 3d 공간의 점 데이터 
struct Vec3
{
	float x;
	float y;
	float z;
};

void pointTransfer(std::vector<std::string>& points, const Vec3& trans)
{
	static int index = 0;
	int pointX, pointY = 0;

	pointX = (int)trans.x;
	pointY = (int)trans.y;

	int	screenX = SCREEN_WIDTH / 2 + pointX;

	int	screenY = SCREEN_HEIGHT / 2 - pointY;

	if (false == (screenX >= 0 && SCREEN_WIDTH > screenX && screenY >= 0 && SCREEN_HEIGHT > screenY))
		return;
	
	char temp = *(std::to_string(index)).c_str();
	points[screenY][screenX] = temp;
	index++;
} 


int main()
{
	// 콘솔 화면을 문자 배열로 생성한다.
	// 빈 공간으로
	int index = 0;
	std::vector<std::string> screen(
		SCREEN_HEIGHT,
		std::string(SCREEN_WIDTH, ' ')
	);

	std::vector<Vec3> vecArr;

	// 3차원 공간에 존재하는 점 하나다.

	Vec3 pointZero =
	{
		0.0f,
		0.0f,
		0.0f,
	};
	vecArr.push_back(pointZero);

	Vec3 point1 =
	{
		10.0f, // x: 오른쪽 방향
		5.0f,  // y: 위쪽 방향
		0.0f,  // z: 앞뒤 방향, 현재 단계에서는 사용하지 않는다.
	};
	vecArr.push_back(point1);


	Vec3 point2 =
	{
		20.0f,
		10.0f,
		0.0f,
	};
	vecArr.push_back(point2);

	Vec3 point3 =
	{
		-30.0f,
		10.0f,
		0.0f,
	};
	vecArr.push_back(point3);

	// 수학 좌표계의 중심을 콘솔화면 중앙으로 이동한다.
	//int screenX = static_cast<int>(point.x) + SCREEN_WIDTH / 2;

	//// 콘솔은 아래쪽으로 갈수록 y가 증가하므로 부호를 반대로 한다.
	//int screenY = SCREEN_HEIGHT / 2 - static_cast<int>(point.y);

	//// 화면 범위 안에 있을 때만 점을 출력한다.
	//if (screenX >= 0 && screenX < SCREEN_WIDTH && screenY >= 0 && screenY < SCREEN_HEIGHT)
	//{
	//	screen[screenY][screenX] = '*';
	//}

	pointTransfer(screen, pointZero);
	pointTransfer(screen, point1);
	pointTransfer(screen, point2);
	pointTransfer(screen, point3);

	// 완성된 화면을 콘솔에 출력한다.
	for (const std::string& row : screen)
	{
		std::cout << row << '\n';
	}

	for (auto& temp : vecArr)
	{
		int screenX = SCREEN_WIDTH / 2 + static_cast<int>(temp.x);
		int screenY = SCREEN_HEIGHT / 2 - static_cast<int>(temp.y);

		std::cout
			<< "3D: (" << temp.x << ", " << temp.y << ", " << temp.z << ")"
			<< " -> Screen: (" << screenX << ", " << screenY << ")\n";
	}
	

	return 0;
}