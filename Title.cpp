#include "DxLib.h"
#include "Color.h"
#include "Struct.h"

void ResetCircle(Object* circle, Color* color, int i);
void ResetBox(Object* box, Color* color, int i);

// タイトル画面
void Title(System* system, Object* box, Object* circle, Color* color)
{
	SetFontSize(50);
	DrawString(WIDTH / 2 - 310, HEIGHT / 2 - 100, "プリミティブキャッチャー", WHITE);
	if (system->timer % 40 < 25) // 点滅処理
	{
		SetFontSize(25);
		DrawString(WIDTH / 2 - 100, HEIGHT / 2 + 50, "PUSH START", WHITE);
	}
	if (CheckHitKey(KEY_INPUT_SPACE)) // スペースキーでゲーム画面へ
	{
		system->scene = GAME;
		
		// 初期化
		system->timer = 0;
		system->countDownTimer = 10;
		for (int i = 0; i < BOX_MAX; i++)
		{
			ResetBox(box, color, i);
		}
		for (int i = 0; i < CIRCLE_MAX; i++)
		{
			ResetCircle(circle, color, i);
		}
		
	}
}
