#include "DxLib.h"
#include "Struct.h"

void RandColor(Color* color) // RGB‚»‚ê‚¼‚ê‚ðƒ‰ƒ“ƒ_ƒ€‚É
{
	color->r = rand() % 150 + 100;
	color->g = rand() % 150 + 100;
	color->b = rand() % 150 + 100;
}


void ResetBox(Object* box, Color* color, int i) // ‹éŒ`‚ÌÝ’è
{
	box[i].vector.y = rand() % 100 - 150;
	box[i].vector.x = rand() % WIDTH;
	box[i].size.width = rand() % 51 + 50;
	box[i].size.height = rand() % 51 + 50;
	box[i].speed = rand() % 6 + 3;
	RandColor(color);
	box[i].color = GetColor(color->r, color->g, color->b);
}
void ResetCircle(Object* circle, Color* color, int i) // ‰~‚ÌÝ’è
{
	circle[i].vector.y = rand() % 100 - 150;
	circle[i].vector.x = rand() % WIDTH;
	circle[i].radius = rand() % 51 + 50;
	circle[i].speed = rand() % 6 + 3;
	RandColor(color);
	circle[i].color = GetColor(color->r, color->g, color->b);
}