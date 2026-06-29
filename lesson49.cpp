#include <iostream>
#include <vector>
#include "raylib.h"
#include <ctime>
#include <cstdlib>

using namespace std;

int screenSizeWidth = 800;
int screenSizeHeight = 600;

int FPS = 20;
int screen = 0;
int speed = 0;
int lvl = 0;
bool showMenu = true;

float shakeTime = 0;
float shakePower = 0;
int shakeX = 0;
int shakeY = 0;

Rectangle startbtn = { 300,200,200,60 };
Rectangle lvl1btn = { 300,300,200,60 };
Rectangle optionsbtn = { 300,400,200,60 };
Rectangle exitbtn = { 300,500,200,60 };

Rectangle optionManagerWrapperSpeed = { 525,400,200,60 };
Rectangle optionManagerMinusSpeed = { 550,425,20,20 };
Rectangle optionManagerPlusSpeed = { 675,425,20,20 };

Rectangle optionManagerWrapperFPS = { 525,500,200,60 };
Rectangle optionManagerMinusFPS = { 550,525,20,20 };
Rectangle optionManagerPlusFPS = { 675,525,20,20 };

Rectangle lvlbtnWrapper = { 25,300,250,60 };
Rectangle lvl1btn1 = { 50,315,60,30 };
Rectangle lvl1btn2 = { 120,315,60,30 };
Rectangle lvl1btn3 = { 190,315,60,30 };

void UpdateShake()
{
	if (lvl == 2)
	{
		shakeX = rand() % 11 - 5;
		shakeY = rand() % 11 - 5;
	}
	else if (lvl == 3)
	{
		shakeX = rand() % 21 - 10;
		shakeY = rand() % 21 - 10;
	}
	else
	{
		shakeX = 0;
		shakeY = 0;
	}
}

class Parts {
public:
	int x, y;
};

void StartGame() {
	vector<Parts> snake;
	snake.push_back(Parts{ 100, 100 });

	int score = 0;
	int targetScore = 10;
	if (lvl == 2) targetScore = 20;
	else if (lvl == 3) targetScore = 30;

	int item_x = rand() % (screenSizeWidth - 20);
	int item_y = rand() % (screenSizeHeight - 20);

	int size = 20;
	int vectorX = size;
	int vectorY = 0;

	bool won = false; 

	SetTargetFPS(FPS);

	while (!WindowShouldClose()) {

		if (IsKeyPressed(KEY_ESCAPE)) {
			break;
		}
		UpdateShake();

		if (IsKeyDown(KEY_RIGHT) && vectorX == 0)
		{
			vectorY = 0;
			vectorX = size;
		}
		if (IsKeyDown(KEY_LEFT) && vectorX == 0)
		{
			vectorY = 0;
			vectorX = -size;
		}
		if (IsKeyDown(KEY_UP) && vectorY == 0)
		{
			vectorY = -size;
			vectorX = 0;
		}
		if (IsKeyDown(KEY_DOWN) && vectorY == 0)
		{
			vectorY = size;
			vectorX = 0;
		}

		for (size_t i = snake.size() - 1; i > 0; i--) {
			snake[i] = snake[i - 1];
		}

		snake[0].x += vectorX;
		snake[0].y += vectorY;

		if (snake[0].x < 0) { snake[0].x = 0; }
		if (snake[0].y < 0) { snake[0].y = 0; }
		if (snake[0].x + size > screenSizeWidth) { snake[0].x = screenSizeWidth - size; }
		if (snake[0].y + size > screenSizeHeight) { snake[0].y = screenSizeHeight - size; }

		Rectangle playerRect = { (float)snake[0].x, (float)snake[0].y, (float)size, (float)size };
		Rectangle itemRect = { (float)item_x, (float)item_y, 10.0f, 10.0f };

		if (CheckCollisionRecs(playerRect, itemRect)) {
			score++;

			snake.push_back(snake.back());

			item_x = rand() % (screenSizeWidth - 20);
			item_y = rand() % (screenSizeHeight - 20);
		}

		if (score >= targetScore) {
			won = true;
			break;
		}

		BeginDrawing();
		ClearBackground(BLACK);

		DrawRectangle(item_x + shakeX, item_y + shakeY, 10, 10, RED);

		for (size_t i = 0; i < snake.size(); i++) {
			DrawRectangle(snake[i].x + shakeX, snake[i].y + shakeY, size, size, BLUE);
		}

		DrawText(TextFormat("Score: %i/%i", score, targetScore), 10, 10, 24, YELLOW);
		DrawText(TextFormat("FPS: %i", GetFPS()), 0, 40, 24, GREEN);
		EndDrawing();
	}

	if (won) {
		SetTargetFPS(60);
		while (!WindowShouldClose()) {
			if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
				break;
			}

			BeginDrawing();
			ClearBackground(BLACK);

			DrawText("YOU WIN!", screenSizeWidth / 2 - MeasureText("YOU WIN!", 40) / 2, 200, 40, GREEN);
			DrawText(TextFormat("You successfully completed LvL %i!", lvl), screenSizeWidth / 2 - MeasureText("You successfully completed LvL X!", 20) / 2, 270, 20, WHITE);
			DrawText(TextFormat("Final Score: %i", score), screenSizeWidth / 2 - MeasureText("Final Score: XX", 20) / 2, 310, 20, YELLOW);

			DrawText("Press ENTER to return to Main Menu", screenSizeWidth / 2 - MeasureText("Press ENTER to return to Main Menu", 20) / 2, 420, 20, GRAY);

			EndDrawing();
		}
	}
}

void DrawMenu() {
	ClearBackground(BLACK);
	if (lvl != 0)
	{
		DrawRectangle(startbtn.x, startbtn.y, startbtn.width, startbtn.height, GREEN);
	}
	DrawRectangle(exitbtn.x, exitbtn.y, exitbtn.width, exitbtn.height, RED);
	DrawRectangle(optionsbtn.x, optionsbtn.y, optionsbtn.width, optionsbtn.height, GRAY);
	DrawRectangle(lvl1btn.x, lvl1btn.y, lvl1btn.width, lvl1btn.height, ORANGE);
	DrawText("Start Game", 350, 225, 20, BLACK);
	DrawText("LvLs", 350, 325, 20, BLACK);
	DrawText("Options", 350, 425, 20, BLACK);
	DrawText("Exit Game", 350, 525, 20, BLACK);
}

void StartProgram() {
	Vector2 mouse = GetMousePosition();
	BeginDrawing();

	DrawMenu();

	if (showMenu == true) {

		if (CheckCollisionPointRec(mouse, startbtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		{
			screen = 1;
		}
		else if (CheckCollisionPointRec(mouse, lvl1btn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		{
			screen = 2;
		}
		else if (CheckCollisionPointRec(mouse, optionsbtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		{
			screen = 3;
		}
		else if (CheckCollisionPointRec(mouse, exitbtn) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		{
			screen = 4;
		}

		//START GAME
		if (screen == 1)
		{
			DrawText("Start Game", 350, 100, 20, GREEN);
			ClearBackground(BLACK);
			StartGame();
			showMenu = true;
			screen = 0;
		}

		//EXIT GAME
		else if (screen == 4)
		{
			DrawText("Exit Game", 350, 100, 20, RED);

			CloseWindow();
			exit(0);
		}

		//OPTIONS
		else if (screen == 3)
		{
			DrawText("Options", 350, 100, 20, GRAY);

			DrawRectangle(optionManagerWrapperSpeed.x, optionManagerWrapperSpeed.y, optionManagerWrapperSpeed.width, optionManagerWrapperSpeed.height, DARKGRAY);
			DrawText("Manage speed(dont do anything):", 550, 375, 20, WHITE);

			DrawRectangle(optionManagerMinusSpeed.x, optionManagerMinusSpeed.y, optionManagerMinusSpeed.width, optionManagerMinusSpeed.height, RED);
			DrawText("-", 555, 425, 20, WHITE);

			DrawRectangle(optionManagerPlusSpeed.x, optionManagerPlusSpeed.y, optionManagerPlusSpeed.width, optionManagerPlusSpeed.height, GREEN);
			DrawText("+", 680, 425, 20, WHITE);

			DrawText(TextFormat("%i", speed), 620, 425, 20, WHITE);

			if (CheckCollisionPointRec(mouse, optionManagerMinusSpeed) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
			{
				if (speed != 0) {
					speed--;
				}
			}
			else if (CheckCollisionPointRec(mouse, optionManagerPlusSpeed) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
			{
				speed++;
			}

			DrawRectangle(optionManagerWrapperFPS.x, optionManagerWrapperFPS.y, optionManagerWrapperFPS.width, optionManagerWrapperFPS.height, DARKGRAY);
			DrawText("Manage FPS:", 550, 475, 20, WHITE);

			DrawRectangle(optionManagerMinusFPS.x, optionManagerMinusFPS.y, optionManagerMinusFPS.width, optionManagerMinusFPS.height, RED);
			DrawText("-", 555, 525, 20, WHITE);

			DrawRectangle(optionManagerPlusFPS.x, optionManagerPlusFPS.y, optionManagerPlusFPS.width, optionManagerPlusFPS.height, GREEN);
			DrawText("+", 680, 525, 20, WHITE);

			DrawText(TextFormat("%i", FPS), 620, 525, 20, WHITE);

			if (CheckCollisionPointRec(mouse, optionManagerMinusFPS) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
			{
				if (FPS != 0) {
					FPS--;
				}
			}
			else if (CheckCollisionPointRec(mouse, optionManagerPlusFPS) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
			{
				FPS++;
			}
		}
		//LVLS
		else if (screen == 2)
		{
			DrawText("LvLs", 350, 100, 20, ORANGE);
			DrawRectangle(lvlbtnWrapper.x, lvlbtnWrapper.y, lvlbtnWrapper.width, lvlbtnWrapper.height, DARKGRAY);

			DrawRectangle(lvl1btn1.x, lvl1btn1.y, lvl1btn1.width, lvl1btn1.height, ORANGE);
			DrawText("LvL 1", 55, 317, 20, WHITE);
			if (CheckCollisionPointRec(mouse, lvl1btn1) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
				lvl = 1;
			}

			DrawRectangle(lvl1btn2.x, lvl1btn2.y, lvl1btn2.width, lvl1btn2.height, ORANGE);
			DrawText("LvL 2", 125, 317, 20, WHITE);
			if (CheckCollisionPointRec(mouse, lvl1btn2) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
				lvl = 2;
			}

			DrawRectangle(lvl1btn3.x, lvl1btn3.y, lvl1btn3.width, lvl1btn3.height, ORANGE);
			DrawText("LvL 3", 195, 317, 20, WHITE);
			if (CheckCollisionPointRec(mouse, lvl1btn3) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
				lvl = 3;
			}
		}
		EndDrawing();
	}
}

int main()
{
	InitWindow(screenSizeWidth, screenSizeHeight, "Menu");
	SetTargetFPS(FPS);
	while (!WindowShouldClose())
	{
		StartProgram();
	}
	CloseWindow();
	return 0;
}