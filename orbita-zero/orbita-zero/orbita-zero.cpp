#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1100
#define IMM2D_HEIGHT 800
#define IMM2D_SCALE 1

#include "immediate2d.h"

//functions
void DrawStars();
void DrawComets();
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
const int StarsNumber = 150;
int StarsXArray[StarsNumber];
int StarsYArray[StarsNumber];
int StarsBrightArray[StarsNumber];

void run() {
	//color background
	Clear(Background);

	//title and subtitle
	DrawTitle();

	//stars
	DrawStars();

	//comets
	DrawComets();

	//moon
	DrawMoon();

	//planet
	DrawPlanet();
}

void DrawStars()
{
	//cicle for choosing the random number of stars in x and y
	for (int i = 0; i < StarsNumber; i++) {
		StarsXArray[i] = RandomInt(0, IMM2D_WIDTH);			//how many stars on x
		StarsYArray[i] = RandomInt(0, IMM2D_HEIGHT);		//how many stars on y

		//random brightness of stars
		StarsBrightArray[i] = RandomInt(0, 9);
	}

	//cicle for drawings the stars
	for (int j = 0; j < StarsNumber; j++)
	{
		//max brightness of the star
		if (StarsBrightArray[j] == 0) {
			DrawPixel(StarsXArray[j], StarsYArray[j], White);
		}
		else {
			DrawPixel(StarsXArray[j], StarsYArray[j], StarDim);
		}
	}
}

void DrawComets()
{
	DrawLine(70, 137, 240, 210, 5, TailFaint);
	DrawLine(85, 144, 240, 210, 3, TailMid);
	DrawLine(100, 150, 240, 210, 1, TailBright);
	DrawCircle(240, 210, 2, TailMid);
	DrawCircle(240, 210, 1, White);

	DrawLine(60, 37, 230, 110, 5, TailFaint);
	DrawLine(75, 44, 230, 110, 3, TailMid);
	DrawLine(90, 50, 230, 110, 1, TailBright);
	DrawCircle(230, 110, 2, TailMid);
	DrawCircle(230, 110, 1, White);

	DrawLine(830, 47, 1000, 120, 5, TailFaint);
	DrawLine(845, 54, 1000, 120, 3, TailMid);
	DrawLine(860, 60, 1000, 120, 1, TailBright);
	DrawCircle(1000, 120, 2, TailMid);
	DrawCircle(1000, 120, 1, White);

	DrawLine(90, 347, 260, 420, 5, TailFaint);
	DrawLine(105, 354, 260, 420, 3, TailMid);
	DrawLine(120, 360, 260, 420, 1, TailBright);
	DrawCircle(260, 420, 2, TailMid);
	DrawCircle(260, 420, 1, White);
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