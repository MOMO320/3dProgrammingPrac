#include <vector>
#include <string>
#include <iostream>

using namespace std;

constexpr int SCREEN_WIDTH = 60;
constexpr int SCREEN_HEIGHT = 20;

/*
	[선만들기]
 
	큐브의 꼭짓점 구조
	: 중심이 (0,0,0)이고 한 변의 길이가 10인 큐브라면, 중심에서 각 방향으로 5씩 떨어져 있다.

	| 실행 결과
	: 실행하면 큐브의 점은 8개인데, 화면에서는 4개만 보인다.
	두 점은 Z만 다르고 X,Y는 값다.(현재는 z값을 사용하지 않음)

*/

// p = (x,y,z) 3d 공간의 점 데이터 
struct Vec3
{
	float x;
	float y;
	float z;
};

std::vector<Vec3> createCubevertices(float halfSize)
{
	return
	{
		// 앞쪽 면: z가 음수
		{ -halfSize, -halfSize, -halfSize}, // 0
		{ halfSize, -halfSize, -halfSize }, // 1
		{ halfSize, halfSize, -halfSize },  // 2
		{ -halfSize, halfSize, -halfSize }, // 3

		// 뒤쪽 면: z가 양수
		{ -halfSize, -halfSize, halfSize }, // 4
		{ halfSize, -halfSize, halfSize},   // 5
		{ halfSize, halfSize, halfSize},    // 6
		{ -halfSize, halfSize, halfSize },  // 7
	};
}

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
	std::vector<std::string> screen(
		SCREEN_HEIGHT,
		std::string(SCREEN_WIDTH, ' ')
	);

	std::vector<Vec3> cubeVertices = createCubevertices(5.0f);

	for (int i = 0; i < static_cast<int>(cubeVertices.size()); ++i)
	{
		pointTransfer(screen, cubeVertices[i]);
	}

	for (const std::string& row : screen)
	{
		std::cout << row << '\n';
	}

	for (int i = 0; i < static_cast<int>(cubeVertices.size()); ++i)
	{
		const Vec3& point = cubeVertices[i];

		int screenX = SCREEN_WIDTH / 2 + static_cast<int>(point.x);

		int screenY = SCREEN_HEIGHT / 2 - static_cast<int>(point.y);

		std::cout << "Index " << i
			<< " | 3D: ("
			<< point.x << ", "
			<< point.y << ", "
			<< point.z << ")"
			<< " -> Screen: ("
			<< screenX << ", "
			<< screenY << ")\n";
	}

	return 0;
}