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

//colors creation
static const Color Background = MakeColor(2, 3, 8);
static const Color Orange = MakeColor(255, 122, 26);
static const Color NicerCyan = MakeColor(127, 211, 255);
static const Color Ocean = MakeColor(18, 70, 140);
static const Color LandForest = MakeColor(60, 120, 50);
static const Color LandDesert = MakeColor(120, 90, 55);
static const Color PlanetEdge = MakeColor(47, 95, 138);
static const Color OuterHaze = MakeColor(24, 42, 64);
static const Color MiddleGlow = MakeColor(46, 82, 119);
static const Color GlowBright = MakeColor(72, 129, 186);
static const Color StarDim = MakeColor(128, 129, 131);
static const Color LineDim = MakeColor(40, 55, 80);
static const Color MoonGrey = MakeColor(160, 160, 170);
static const Color MoonEdge = MakeColor(95, 95, 105);
static const Color MoonMid = MakeColor(130, 130, 140);
static const Color MoonLight = MakeColor(175, 175, 185);
static const Color MoonCrater = MakeColor(110, 110, 120);
static const Color MoonCraterRim = MakeColor(130, 130, 140);
static const Color MoonCraterDark = MakeColor(80, 80, 90);
static const Color TailFaint = MakeColor(50, 70, 100);
static const Color TailMid = MakeColor(90, 120, 160);
static const Color TailBright = MakeColor(160, 190, 230);

//stars arrays
const int starsNumber = 150;
int starsXArray[starsNumber];
int starsYArray[starsNumber];
int starsBrightArray[starsNumber];

//matrix of the comets positions
int comets[8][4] = { { 240, 210, 2 ,1 },{ 230, 110, 2, 1 },{ 1000, 120, 2 ,1 },{ 260, 420, 2, 1 },{ 420, 300, 2, 1 },{ 600, 430, 2, 1 },{ 1060, 260, 2, 1 },{ 180, 560, 2, 1 } };

void run() {
	//color background
	Clear(Background);

	//comets
	while (true) {
		Clear(Background);
		DrawTitle();
		DrawStars();
		for (int i = 0; i < 8; i++)
		{
			//moves the comets on x
			comets[i][0] = comets[i][0] + comets[i][2];
			//moves the comets on y
			comets[i][1] = comets[i][1] + comets[i][3];

			if (comets[i][1] - 73 > IMM2D_HEIGHT) {
				comets[i][1] = -73;
			}

			//checks if the comets arrived to the edge
			if (comets[i][0] - 170 > IMM2D_WIDTH) {
				comets[i][0] = -170;
			}
		}
		DrawComets();
		DrawMoon();
		DrawPlanet();
		Present();
		Wait(16);
	}
}

void DrawStars()
{
	//cicle for choosing the random number of stars in x and y
	for (int i = 0; i < starsNumber; i++) {
		starsXArray[i] = RandomInt(0, IMM2D_WIDTH);			//how many stars on x
		starsYArray[i] = RandomInt(0, IMM2D_HEIGHT);		//how many stars on y

		//random brightness of stars
		starsBrightArray[i] = RandomInt(0, 9);
	}

	//cicle for drawings the stars
	for (int j = 0; j < starsNumber; j++)
	{
		//max brightness of the star
		if (starsBrightArray[j] == 0) {
			DrawPixel(starsXArray[j], starsYArray[j], White);
		}
		else {
			DrawPixel(starsXArray[j], starsYArray[j], StarDim);
		}
	}
}

void DrawComets()
{
	for (int i = 0; i < 8; i++) {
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
	DrawCircle(780, 330, 115, MoonEdge);
	DrawCircle(780, 330, 110, MoonMid);
	DrawCircle(780, 330, 105, MoonLight);
	DrawCircle(780, 330, 100, MoonGrey);
	DrawCircle(760, 280, 25, MoonCraterRim);
	DrawCircle(760, 280, 20, MoonCrater);
	DrawCircle(760, 280, 10, MoonCraterDark);
	DrawCircle(830, 330, 45, MoonCraterRim);
	DrawCircle(830, 330, 40, MoonCrater);
	DrawCircle(830, 330, 30, MoonCraterDark);
	DrawCircle(740, 380, 35, MoonCraterRim);
	DrawCircle(740, 380, 30, MoonCrater);
	DrawCircle(740, 380, 20, MoonCraterDark);
	DrawCircle(800, 380, 23, MoonCraterRim);
	DrawCircle(800, 380, 18, MoonCrater);
	DrawCircle(800, 380, 8, MoonCraterDark);
	DrawCircle(790, 250, 17, MoonCraterRim);
	DrawCircle(790, 250, 12, MoonCrater);
	DrawCircle(790, 250, 2, MoonCraterDark);
}

void DrawPlanet()
{
	DrawCircle(550, 1200, 630, OuterHaze);
	DrawCircle(550, 1200, 620, MiddleGlow);
	DrawCircle(550, 1200, 613, GlowBright);
	DrawCircle(550, 1200, 605, PlanetEdge);
	DrawCircle(550, 1200, 600, Ocean);
	DrawCircle(375, 1000, 275, LandForest);
	DrawCircle(675, 700, 70, LandDesert);
	DrawCircle(675, 800, 20, LandDesert);
	DrawCircle(750, 775, 30, LandDesert);

	//Terra Nova's orbit
	DrawCircle(550, 1200, 670, Transparent, LineDim);
}

void DrawTitle()
{
	DrawString(450, 75, "ORBITA", "Impact", 70, White, true);
	DrawString(700, 75, "ZERO", "Impact", 70, Orange, true);

	DrawString(550, 50, "Colonize the galaxy and beyond", "Impact", 20, NicerCyan, true);
}