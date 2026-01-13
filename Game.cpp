#include "DxLib.h"
#include "Color.h"
#include "Struct.h"

void HitCheck(System* system, Sounds* sounds, Object* box, Object* circle, Object* line, Mouse* mouse, Color* color);
void ResetCircle(Object* circle, Color* color, int i);
void ResetBox(Object* box, Color* color, int i);

// ゲーム画面
void Game(System* system, Sounds* sounds, Object* box, Object* circle, Object* line, Mouse* mouse, Color* color, int spaceKeyInput)
{
	if (sounds->bgm == -1)
	{
		PlaySoundMem(sounds->bgm, DX_PLAYTYPE_LOOP);
	}

	if (system->timer % 60 == 0)
	{
		system->countDownTimer--;
	}
	SetFontSize(20);
	DrawFormatString(0, 0, WHITE, "残り %d秒", system->countDownTimer);
	DrawFormatString(WIDTH - 128, 0, WHITE, "コンボ数:%d", system->combo);
	DrawFormatString(WIDTH - 170, 20, YELLOW, "最大コンボ数:%d", system->maxCombo);
	if (system->countDownTimer == 0)
	{
		system->scene = OVER;
		system->timer = 0;
		system->countDownTimer = 3;

	}

	for (int i = 0; i < BOX_MAX; i++)
	{
		box[i].vector.y += box[i].speed; // 矩形の移動処理
	}
	for (int i = 0; i < CIRCLE_MAX; i++)
	{
		circle[i].vector.y += circle[i].speed; // 円の移動処理
	}

	DrawBox(0, HEIGHT - 50, WIDTH, HEIGHT - 40, RED, TRUE); // 赤線の表示
	for (int i = 0; i < BOX_MAX; i++) // 矩形の表示
	{
		DrawBox(box[i].vector.x - (box[i].size.width / 2), box[i].vector.y - (box[i].size.height / 2), box[i].vector.x + (box[i].size.width / 2), box[i].vector.y + (box[i].size.height / 2), box[i].color, TRUE);
	}

	for (int i = 0; i < CIRCLE_MAX; i++) // 円の表示
	{
		DrawCircle(circle[i].vector.x, circle[i].vector.y, circle[i].radius, circle[i].color, TRUE);
	}

	GetMousePoint(&mouse->object.vector.x, &mouse->object.vector.y); // マウスの座標を取得
	if (spaceKeyInput == 1) // スペースキーの状態が1なら
	{
		if (mouse->object.type == BOX) mouse->object.type = CIRCLE; // マウスの図形が矩形なら円に
		else if (mouse->object.type == CIRCLE) mouse->object.type = BOX; // 円なら矩形に
	}

	if (mouse->object.type == BOX) // マウスの座標に矩形表示
	{
		DrawBox(mouse->object.vector.x - (mouse->object.size.width / 2), mouse->object.vector.y - (mouse->object.size.height / 2),
			mouse->object.vector.x + (mouse->object.size.width / 2), mouse->object.vector.y + (mouse->object.size.height / 2), WHITE, TRUE);
	}

	else if (mouse->object.type == CIRCLE) // マウスの座標に円表示
	{
		DrawCircle(mouse->object.vector.x, mouse->object.vector.y, mouse->object.radius, WHITE, TRUE);
	}
	HitCheck(system, sounds, box, circle, line, mouse, color); // ヒットチェック

	if (system->maxCombo < system->combo) system->maxCombo = system->combo; // コンボ数が最高コンボ数を超えた場合、最高コンボ数を更新

	
}

void HitCheck(System* system, Sounds* sounds, Object* box, Object* circle, Object* line, Mouse* mouse, Color* color)
{
	for (int i = 0; i < BOX_MAX; i++)
	{
		int boxLineDy = abs(box[i].vector.y - line->vector.y);// 矩形と赤線の当たり判定
		if (boxLineDy <= (box[i].size.height / 2) + (line->size.height / 2))
		{
			system->combo = 0;
			ResetBox(box, color, i);
		}

		// 矩形とカーソルの当たり判定
		int boxCursorDx = abs(box[i].vector.x - mouse->object.vector.x);
		int boxCursorDy = abs(box[i].vector.y - mouse->object.vector.y);
		if (boxCursorDx <= (box[i].size.width / 2) + (mouse->object.size.width / 2) && 
			boxCursorDy <= (box[i].size.height / 2) + (mouse->object.size.height / 2) && mouse->mouseLeftKeyInput == 1)
		{
			if (mouse->object.type == BOX)
			{
				system->combo++;
				if (sounds->catchSe != -1)
				{
					PlaySoundMem(sounds->catchSe, DX_PLAYTYPE_BACK);
				}
				ResetBox(box, color, i);
			}
		}
	}
	// 円と赤線の判定
	{
		for (int i = 0; i < CIRCLE_MAX; i++)
		{
			int circleLineDy = abs(circle[i].vector.y - line->vector.y);
			if (circleLineDy <= circle[i].radius + (line->size.height / 2))
			{
				system->combo = 0;
				ResetCircle(circle, color, i);
			}

			// 円とカーソルの当たり判定
			int circleCursorDx = circle[i].vector.x - mouse->object.vector.x;
			int circleCursorDy = circle[i].vector.y - mouse->object.vector.y;
			int circleCursorD = (circleCursorDx * circleCursorDx) + (circleCursorDy * circleCursorDy);
			int circleR = circle[i].radius + mouse->object.radius;

			if (circleCursorD <= circleR * circleR && mouse->mouseLeftKeyInput == 1)
			{
				if (mouse->object.type == CIRCLE)
				{
					if (sounds->catchSe != -1)
					{
						PlaySoundMem(sounds->catchSe, DX_PLAYTYPE_BACK);
					}
					system->combo++;
					ResetCircle(circle, color, i);
				}
			}
		}
	}
}
		
	
