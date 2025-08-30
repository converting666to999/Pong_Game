#include <iostream>
#include "raylib.h"
using namespace std;

// custom colors
Color Dark_Green = Color{ 20, 160, 133, 255 };
Color Light_Green = Color{ 129,204,184,255 };
Color Yellow = Color{ 243,213,91,255 };

int P_Score; // player score
int C_Score; // cpu score

class Ball
{
	public:
		float x; 
		float y; 
		int speed_x;
		int speed_y;
		float r; // radius

	// draws the ball		
	void Draw_ball()
	{
		DrawCircle(x, y, r, Yellow); 
	}

	void update_ball_PS() // it updates ball position
	{
		x += speed_x;
		y += speed_y;
		
		// collision for edges
		if(y + r >= GetScreenHeight() || y - r <= 0)
		{
			speed_y *= -1;
		}
		if(x + r >= GetScreenWidth()) // player wins
		{
			P_Score++;
			Reset_Ball();
		}
			
		if(x- r <= 0) // cpu wins
		{
			C_Score++;
			Reset_Ball();
		}
	}

	void Reset_Ball()
	{
		int speed_choice[2] = { -1,1 };

		x = GetScreenWidth() / 2;
		y = GetScreenHeight() / 2;

		// randomizes direction of the ball
		speed_x *= speed_choice[GetRandomValue(0, 1)];
		speed_y *= speed_choice[GetRandomValue(0, 1)];

	}
};

class Paddle {

	protected:
		
	void LimitMovement()
	{
		if (y <= 0)
		{
			y = 0;
		}
		if (y + height >= GetScreenHeight())
		{
			y = GetScreenHeight() - height;
		}
	}

	public:
		float x;
		float y;
		float width;
		float height;
		int speed;

	void Draw_paddle()
	{
		DrawRectangleRounded(Rectangle{ x,y,width,height }, 0.8, 0, WHITE);
	}

	void update_Player_PS()
	{	
		// event handling for player
		if(IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
		{
			y -= speed;
		}
		else if(IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
		{
			y += speed;
		}
		
		LimitMovement();
	}


};

class CpuPaddle : public Paddle
{
	public:

	void Update_cpu_PS(int ball_y)
	{
		if(y + height/2 > ball_y)
		{
			y -= speed;
		}
		if(y + height/2 < ball_y)
		{
			y += speed;
		}

		LimitMovement();
	}
};

Ball ball; // creating ball object
Paddle Player; // creating player object
CpuPaddle cpu; // creating cpu object

int main()
{
	// initializing variable
	const int window_width = 1280;
	const int window_height = 800;
	Color green = { 20,0, 133 ,255 };

	InitWindow(window_width, window_height, "Pong Game!");
	SetTargetFPS(60);

	// initializing variable for ball
	ball.x = window_width / 2;
	ball.y = window_height / 2;
	ball.r = 20;
	ball.speed_x = 7;
	ball.speed_y = 7;

	// initializing parameter for player paddle
	Player.x = 10;
	Player.y = window_height / 2 - 60;
	Player.width = 20;
	Player.height = 120;
	Player.speed = 6;

	// initializing parameter for cpu paddle
	cpu.x = window_width - 35;
	cpu.y = window_height / 2 - 60;
	cpu.width = 20;
	cpu.height = 120;
	cpu.speed = 6;


	// game loop
	while(WindowShouldClose() != true)
	{
		// event handling


		// updating position
		ball.update_ball_PS();
		Player.update_Player_PS();
		cpu.Update_cpu_PS(ball.y);

		// checking collision
		if(CheckCollisionCircleRec(Vector2{ball.x,ball.y}, ball.r,Rectangle{Player.x,Player.y,Player.width,Player.height}))
		{
			ball.speed_x *= -1;
		}
		else if(CheckCollisionCircleRec(Vector2{ball.x,ball.y},ball.r,Rectangle{cpu.x,cpu.y,cpu.width,cpu.height}))
		{
			ball.speed_x *= -1;
		}

		// drawing object
		BeginDrawing();

		ClearBackground(Dark_Green);
		DrawLine(window_width / 2, 0, window_width / 2, window_height, WHITE); 
		ball.Draw_ball();
		Player.Draw_paddle();
		cpu.Draw_paddle(); 
		// displays score of the player
		DrawText(TextFormat("%i", P_Score), window_width / 4 - 20, 20, 90, WHITE);
		// displays score of the cpu
		DrawText(TextFormat("%i", C_Score), 3 * window_width / 4 - 20, 20, 90, WHITE);


		EndDrawing();
	
	}

	CloseWindow();
	return 0;
}