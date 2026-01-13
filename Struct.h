#pragma once
enum Scene
{
	TITLE, GAME, OVER,
};

enum
{
	BOX, CIRCLE,
};

struct Vector
{
	int x;
	int y;
};

struct Size
{
	int width;
	int height;
};

struct System
{
	Scene scene;
	int timer;
	int countDownTimer;
	int combo;
	int maxCombo;
};

struct Object
{
	Vector vector;
	Size size;
	int radius;
	int speed;
	int color;
	int type;
};

struct Mouse
{
	Object object;
	int mouseLeftKeyInput;
};



struct Color
{
	int r;
	int g;
	int b;
};

struct Sounds
{
	int bgm;
	int catchSe;
};

const int BOX_MAX = 2;
const int CIRCLE_MAX = 2;
const int WIDTH = 960, HEIGHT = 640;



