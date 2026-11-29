#include <string>
using namespace std;

struct Config {
	static const int SCREENWIDTH = 640;
	static const int SCREENHEIGHT = 640;
	static const int WINDOWWIDTH = 640;
	static const int WINDOWHEIGHT = 640;
	int fov = 60;
	float moveSpeed;
	float rotSpeed = 0.5;
	string wallSheetPath;
	string floorSheetPath;
	string ceilingSheetPath;
};