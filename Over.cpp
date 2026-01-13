#include "DxLib.h"
#include "Color.h"
#include "Struct.h"

void Over(System* system) // ゲームオーバー画面
{
	SetFontSize(50);
	DrawString(WIDTH / 2 - 150, HEIGHT / 2 - 100, "GAME OVER", WHITE);
	
	SetFontSize(25);
	DrawFormatString(WIDTH / 2 - 140, HEIGHT / 2 + 50, YELLOW,  "最高コンボ数：%d", system->maxCombo);

	if (system->timer % 60 == 0)
	{
		system->countDownTimer--;
	}
	if (system->countDownTimer == 0)
	{
		system->scene = TITLE;
	}
}