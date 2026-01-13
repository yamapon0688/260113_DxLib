#include "DxLib.h"
#include "Color.h"
#include "Struct.h"

void Title(System* system, Object* box, Object* circle, Color* color);
void Game(System* system, Sounds* sounds, Object* box, Object* circle, Object* line, Mouse* mouse, Color* color, int spaceKeyInput);
void Over(System* system);

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	SetWindowText("プリミティブキャッチャー");
	SetGraphMode(WIDTH, HEIGHT, 32);
	ChangeWindowMode(TRUE);
	if (DxLib_Init() == -1) return -1;
	SetBackgroundColor(0, 0, 0);
	SetDrawScreen(DX_SCREEN_BACK);

	System system // システム関係
	{
		TITLE, // シーン
		0, // タイマー
		10, // カウントダウンタイマー
		0, // コンボ数
		0, // 最大コンボ数
	};

	Object box[BOX_MAX];	// 矩形
	for (int i = 0; i < BOX_MAX; i++)
	{
		box[i].vector.x = WIDTH / 2;
		box[i].vector.y = 0;
		box[i].size.width = 50;
		box[i].size.height = 50;
		box[i].speed = 5;
		box[i].color = WHITE;
		box[i].type = BOX;
	}

	Object circle[CIRCLE_MAX];	// 円
	for (int i = 0; i < CIRCLE_MAX; i++)
	{
		circle[i].vector.x = WIDTH / 2;
		circle[i].vector.y = 0;
		circle[i].radius = 50;
		circle[i].speed = 5;
		circle[i].color = WHITE;
		circle[i].type = CIRCLE;
	}
	Object line // 赤線
	{
		line.vector.x = WIDTH / 2,
		line.vector.y = HEIGHT - 50,
		line.size.width = WIDTH,
		line.size.height = 10,
		line.color = RED,
	};

	Mouse mouse // マウス関係
	{
		mouse.object.vector.x = 0,
		mouse.object.vector.y = 0,
		mouse.object.size.width = 30,
		mouse.object.size.height = 30,
		mouse.object.radius = 15,
		mouse.object.color = WHITE,
		mouse.object.type = BOX,
		mouse.mouseLeftKeyInput = 0,
	};

	Color color // 色
	{
		0, // R
		0, // G
		0, // B
	};

	Sounds sounds
	{
		LoadSoundMem("sounds/bgm"),
		LoadSoundMem("sounds/catchSe"),
	};

	int spaceKeyInput = 0; // スペースキーの状態を入れる変数

	while (true)
	{
		ClearDrawScreen();
		system.timer++; // フレーム毎タイマーを増やす


		if (CheckHitKey(KEY_INPUT_SPACE)) // スペースキーの状態。0なら押していない間、1なら押した瞬間、2ならホールド
		{
			if (spaceKeyInput == 0) spaceKeyInput = 1;
			else if (spaceKeyInput == 1) spaceKeyInput = 2;
		}
		else
		{
			spaceKeyInput = 0;
		}

		if ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0) // マウスの左ボタンの状態。0なら押していない間、1なら押した瞬間、2ならホールド
		{
			if (mouse.mouseLeftKeyInput == 0) mouse.mouseLeftKeyInput = 1;
			else if (mouse.mouseLeftKeyInput == 1) mouse.mouseLeftKeyInput = 2;
		}
		else
		{
			mouse.mouseLeftKeyInput = 0;
		}

		switch (system.scene) // 画面遷移
		{
		case TITLE:
			Title(&system, box, circle, &color);
			break;
		case GAME:
			Game(&system, &sounds, box, circle, &line, &mouse, &color, spaceKeyInput);
			break;
		case OVER:
			Over(&system);
		}

		ScreenFlip();
		WaitTimer(16);
		if (ProcessMessage() == -1) break;
		if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break;
	}

	InitSoundMem();
	DxLib_End();
	return 0;
}


