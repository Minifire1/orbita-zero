#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1100
#define IMM2D_HEIGHT 800
#define IMM2D_SCALE 1

#include "immediate2d.h"

//functions
void DrawStars();
void DrawComets();
void DrawComet(int headX, int headY);
void DrawMoon();
void DrawPlanet();
void DrawTitle();
void DrawButtons();
void credits();

//colors creation
static const Color Background = MakeColor(2, 3, 8);
static const Color Orange = MakeColor(255, 122, 26);
static const Color NicerCyan = MakeColor(127, 211, 255);
static const Color StarDim = MakeColor(128, 129, 131);
static const Color LineDim = MakeColor(40, 55, 80);
static const Color TailFaint = MakeColor(50, 70, 100);
static const Color TailMid = MakeColor(90, 120, 160);
static const Color TailBright = MakeColor(160, 190, 230);
static const Color ButtonFill = MakeColor(8, 22, 38);
static const Color ButtonOutline = MakeColor(127, 211, 255);
static const Color ButtonText = MakeColor(190, 235, 255);

//stars arrays
const int starsNumber = 300;

//natrix of the stars
int stars[starsNumber][3];

//matrix of the comets positions
const int cometsNumber = 15;
int comets[cometsNumber][4];

//images variables
Image terraNova;
Image moon;

//screen variables
int screen = 0;


void run() {

	//double buffer
	UseDoubleBuffering(true);

	//images declaration
	terraNova = LoadImage("terra_nova.png");
	moon = LoadImage("moon.png");

	//background color
	Clear(Background);

	//random generation of the stars
	for (int i = 0; i < starsNumber; i++) {
		stars[i][0] = RandomInt(0, IMM2D_WIDTH);		//random genaration of stars on x
		stars[i][1] = RandomInt(0, IMM2D_HEIGHT);		//random generation of stars on y

		//random brightness of stars
		stars[i][2] = RandomInt(0, 9);
	}

	//comets random positions
	for (int i = 0; i < cometsNumber; i++) {
		comets[i][0] = RandomInt(0, IMM2D_WIDTH);		//random position of comets on x
		comets[i][1] = RandomInt(0, IMM2D_HEIGHT);		//random position of comets on y
		comets[i][2] = 2;							//horizontal speed
		comets[i][3] = 1;							//vertical speed
	}

	//comets movement
	while (true) {
		Clear(Background);

		for (int i = 0; i < cometsNumber; i++)
		{
			//moves the comets on x
			comets[i][0] = comets[i][0] + comets[i][2];
			//moves the comets on y
			comets[i][1] = comets[i][1] + comets[i][3];

			if (comets[i][1] - 73 > IMM2D_HEIGHT) {
				comets[i][1] = -73;
			}

			//checks if the comets have arrived to the edge
			if (comets[i][0] - 170 > IMM2D_WIDTH) {
				comets[i][0] = -170;
			}
		}

		int mouseX = MouseX();
		int mouseY = MouseY();

		//checks if the player clicked one of the buttons
		if (LeftMousePressed()) {

			if (screen == 0) {
				//checks if the player clicked on the "Play" button
				if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 280 && mouseY <= 280 + 60) {
					DrawString(10, 10, "bottone premuto", "Calibri", 20, White, true);
					screen = 1;
				}
				//checks if the player clicked on the "Settings" button
				else if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 360 && mouseY <= 360 + 60) {
					DrawString(10, 10, "bottone premuto", "Calibri", 20, White, true);
					screen = 2;
				}
				//checks if the player clicked on the "Catalog" button
				else if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 440 && mouseY <= 440 + 60) {
					DrawString(10, 10, "bottone premuto", "Calibri", 20, White, true);
					screen = 3;
				}
				//checks if the player clicked on the "Credits" text
				else if (mouseX >= 1010 && mouseX <= 1010 + 80 && mouseY >= 13 && mouseY <= 13 + 14) {
					DrawString(10, 10, "bottone premuto", "Calibri", 20, White, true);
					screen = 4;
				}
			}
			if (screen == 4) {
				if (mouseX >= 70 && mouseX <= 70 + 50 && mouseY >= 725 && mouseY <= 725 + 20) {
					screen = 0;
				}
			}
		}

		if (screen == 0) {
			DrawStars();
			DrawComets();
			DrawMoon();
			DrawPlanet();
			DrawTitle();
			DrawButtons();
		}
		else if (screen == 1) {

		}
		else if (screen == 2) {

		}
		else if (screen == 3) {

		}
		else if (screen == 4) {
			credits();
			DrawString(100, 725, "Return", "Consolas", 15, ButtonText, true);
		}

		Present();
		Wait(30);
	}
}

void DrawStars()
{
	//cicle for drawings the stars
	for (int j = 0; j < starsNumber; j++)
	{
		//max brightness of the star
		if (stars[j][2] == 0) {
			DrawPixel(stars[j][0], stars[j][1], White);
		}
		else {
			DrawPixel(stars[j][0], stars[j][1], StarDim);
		}
	}
}

void DrawComets()
{
	for (int i = 0; i < cometsNumber; i++) {
		DrawComet(comets[i][0], comets[i][1]);
	}
}

void DrawComet(int headX, int headY)
{
	DrawLine(headX - 170, headY - 73, headX, headY, 5, TailFaint);
	DrawLine(headX - 155, headY - 66, headX, headY, 3, TailMid);
	DrawLine(headX - 140, headY - 60, headX, headY, 1, TailBright);
	DrawCircle(headX, headY, 2, TailMid);
	DrawCircle(headX, headY, 1, White);
}

void DrawMoon()
{
	DrawImage(665, 215, moon);
}

void DrawPlanet()
{
	DrawImage(-50, 600, terraNova);

	//Terra Nova's orbit
	DrawCircle(550, 1200, 640, Transparent, LineDim);
}

void DrawTitle()
{
	DrawString(450, 75, "ORBITA", "Impact", 70, White, true);
	DrawString(700, 75, "ZERO", "Impact", 70, Orange, true);

	DrawString(550, 50, "Colonize the galaxy and beyond", "Impact", 20, NicerCyan, true);
}

void DrawButtons()
{
	//button 1
	DrawRectangle(400, 280, 300, 60, ButtonFill, ButtonOutline);
	DrawString(550, 295, "Play", "Consolas", 24, ButtonText, true);

	//button 2
	DrawRectangle(400, 360, 300, 60, ButtonFill, ButtonOutline);
	DrawString(550, 375, "Settings", "Consolas", 24, ButtonText, true);

	//button 3
	DrawRectangle(400, 440, 300, 60, ButtonFill, ButtonOutline);
	DrawString(550, 455, "Catalog", "Consolas", 24, ButtonText, true);

	//credits button
	DrawString(1050, 10, "Credits", "Consolas", 14, ButtonText, true);
}

void credits()
{
	Clear(Background);
	DrawString(300, 100, "This game was created thanks to", "Consolas", 20, ButtonText, false);
	DrawString(300, 250, "Developer - Mattia Galtarossa (Minifire1)", "Consolas", 15, ButtonText, false);
	DrawString(300, 280, "Tech Lead - Claude Code", "Consolas", 15, ButtonText, false);
}
