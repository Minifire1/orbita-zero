#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1100
#define IMM2D_HEIGHT 800
#define IMM2D_SCALE 1

#include "immediate2d.h"
#include <cmath>
#include <windows.h>
#include <mmsystem.h>

#pragma comment(lib, "winmm.lib")

//functions
void DrawStars();
void DrawMoon();
void DrawPlanet();
void DrawButtons(int mouseX, int mouseY);
void credits();
void DrawOss(int centerX, int centerY);
void planetDetails();
void drawVab();

//colors creation
static const Color Background = MakeColor(2, 4, 14);
//title colors
static const Color Orange = MakeColor(255, 122, 26);
static const Color NicerCyan = MakeColor(127, 211, 255);
//stars and orbits colors
static const Color StarDim = MakeColor(128, 129, 131);
static const Color LineDim = MakeColor(40, 55, 80);
//comets colors
static const Color TailFaint = MakeColor(50, 70, 100);
static const Color TailMid = MakeColor(90, 120, 160);
static const Color TailBright = MakeColor(160, 190, 230);
static const Color DustWarm = MakeColor(220, 200, 160);
static const Color DustFade = MakeColor(150, 130, 110);
static const Color IonBright = MakeColor(80, 160, 255);
static const Color IonFade = MakeColor(40, 90, 180);
static const Color CometHalo = MakeColor(60, 70, 95);
static const Color CometGlow = MakeColor(150, 170, 210);
static const Color CometCore = MakeColor(235, 245, 255);
//buttons colors
static const Color ButtonFill = MakeColor(10, 40, 18);
static const Color ButtonOutline = MakeColor(51, 255, 102);
static const Color ButtonText = MakeColor(51, 255, 102);
//station colors
static const Color StationBody = MakeColor(190, 198, 210);
static const Color StationLight = MakeColor(235, 240, 245);
static const Color PanelBlue = MakeColor(20, 45, 90);
static const Color PanelLine = MakeColor(60, 100, 160);
static const Color WindowLight = MakeColor(255, 220, 140);
static const Color MetalDark = MakeColor(95, 100, 110);
static const Color MetalLight = MakeColor(215, 220, 228);
static const Color Gold = MakeColor(205, 165, 60);
static const Color RadiatorWhite = MakeColor(240, 242, 245);
static const Color DockRing = MakeColor(200, 205, 212);
static const Color DockGrey = MakeColor(150, 155, 165);
//scanlines
static const Color scanLines = MakeColor(8, 12, 30);
static const Color scanLinesPlay = MakeColor(18, 65, 30);
//map planets
static const Color Sun = MakeColor(255, 215, 60);
static const Color Mercury = MakeColor(165, 160, 155);
static const Color Venus = MakeColor(235, 200, 130);
static const Color Earth = MakeColor(65, 145, 235);
static const Color Mars = MakeColor(215, 85, 60);
static const Color Jupiter = MakeColor(210, 175, 130);
static const Color Saturn = MakeColor(230, 210, 150);
static const Color Uranus = MakeColor(130, 215, 225);
static const Color Neptune = MakeColor(60, 100, 220);
//control panel
static const Color controlPanelBackground = MakeColor(6, 22, 12);
static const Color controlPanelGridLines = MakeColor(16, 52, 28);
//VAB
static const Color backWall = MakeColor(70, 76, 86);
static const Color steelBeams = MakeColor(110, 118, 128);
static const Color vabFloor = MakeColor(140, 144, 150);
static const Color centerRocketBay = MakeColor(30, 34, 40);
static const Color vabLights = MakeColor(255, 240, 200);
static const Color wallShade = MakeColor(60, 66, 76);
static const Color ceilingStrip = MakeColor(40, 44, 52);
static const Color seamLines = MakeColor(58, 63, 73);
static const Color beamHighlight = MakeColor(150, 158, 170);
static const Color beamShadow = MakeColor(60, 66, 76);
static const Color floorLines = MakeColor(110, 114, 120);
static const Color vabPad = MakeColor(170, 174, 180);
static const Color warningYellow = MakeColor(230, 190, 40);
static const Color warningBlack = MakeColor(30, 30, 30);
static const Color rivets = MakeColor(170, 178, 190);
static const Color windows = MakeColor(255, 220, 140);
static const Color craneSteel = MakeColor(90, 96, 106);
static const Color craneHighlight = MakeColor(150, 158, 170);
static const Color hook = MakeColor(60, 60, 60);
static const Color box = MakeColor(100, 104, 110);
static const Color boxTop = MakeColor(150, 154, 160);
//parts catalogue
static const Color capsuleIcon = MakeColor(215, 220, 228);
static const Color tankIcon = MakeColor(200, 205, 212);
static const Color tankBand = MakeColor(150, 155, 165);
static const Color engineIcon = MakeColor(95, 100, 110);
static const Color engineFlame = MakeColor(255, 140, 60);
static const Color boosterIcon = MakeColor(200, 205, 212);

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
int openCategory = -1;
int infoProbe = -1;
float ossAngle = 3.8;
int ossCenter[2];

//planets orbital data
const int planetNumber = 8;
int orbitRadius[planetNumber] = { 50, 85, 115, 150, 185, 220, 255, 290 };
int planetRadius[planetNumber] = { 5, 8, 9, 7, 15, 13, 11, 11 };
float planetAngle[planetNumber] = { 0.0, 1.2, 2.5, 4.0, 0.7, 3.1, 5.0, 1.9 };
float planetSpeed[planetNumber] = { 0.045, 0.032, 0.024, 0.018, 0.012, 0.009, 0.006, 0.004 };
Color planetColor[planetNumber] = { Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus, Neptune };

//parts catalogue data
const char* planetName[planetNumber] = {"Kerrin", "Ashvel", "Terra Nova", "Rhaxis", "Gorvan", "Sythera", "Ilun", "Dremar"};
int partCategory[21] = { 1, 1, 2, 2, 3, 3, 4, 5, 5, 6, 6, 7, 8, 9, 9, 10, 10, 0, 0, 0, 0 };
const char* partName[21] = { "Battery", "Reaction Wheel", "Small fuel tank", "Small RCS tank", "Small liquid engine", "Small RCS thruster", "Solid booster", "Small antenna", "High-gain dish", "Camera", "Data logger", "Ablative heat shield", "Small parachute", "Nose cone", "Fins", "Drill", "Ore container", "Beacon", "Scout", "Surveyor", "Voyager" };
//mass of each part in kg, same order as partName
int partMass[21] = { 15, 40, 90, 20, 80, 15, 900, 5, 30, 5, 10, 150, 20, 40, 15, 60, 30, 84, 100, 203, 722 };
const char* partLine1[17] = { "15kg", "40kg", "90kg empty", "20kg empty", "80kg, 60000 N", "15kg, 110 N", "900kg, 400000 N", "5kg", "30kg", "5kg", "10kg", "150kg", "20kg", "40kg", "15kg", "60kg", "30kg" };
const char* partLine2[17] = { "Powers the probe", "Turns the rocket", "Up to 1000kg fuel", "Up to 100kg fuel", "Isp 310 s", "Isp 220 s", "Up to 6000kg fuel, Isp 250 s", "LOCKED", "LOCKED", "LOCKED", "LOCKED", "LOCKED", "LOCKED", "LOCKED", "LOCKED", "LOCKED", "LOCKED" };

//parts of the rocket being built
int rocketPart[10];
int rocketCount = 0;
int fuel = 0; //liquid fuel loaded
bool mouseWasDown = false;

//planet selection and positions
int selectedPlanet = -1;
int planetPosX[planetNumber];
int planetPosY[planetNumber];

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
		comets[i][2] = -2;							//horizontal speed
		comets[i][3] = -1;							//vertical speed
	}

	//menu music
	PlaySound(L"menu_music.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);

	//comets movement
	while (true) {
		Clear(Background);

		//scanlines
		for (int y = 0; y < IMM2D_HEIGHT; y = y + 4) {
			DrawLine(0, y, IMM2D_WIDTH, y, 1, scanLines);
		}

		//moves the comets
		for (int i = 0; i < cometsNumber; i++)
		{
			//moves the comets on x
			comets[i][0] = comets[i][0] + comets[i][2];
			//moves the comets on y
			comets[i][1] = comets[i][1] + comets[i][3];

			if (comets[i][1] + 73 < 0) {
				comets[i][1] = IMM2D_HEIGHT;
			}

			//checks if the comets have arrived to the edge
			if (comets[i][0] + 170 < 0) {
				comets[i][0] = IMM2D_WIDTH;
			}
		}

		int mouseX = MouseX();
		int mouseY = MouseY();

		bool planetHit = false;

		//checks if the player clicked one of the buttons
		if (LeftMousePressed()) {

			if (screen == 0) {
				//checks if the player clicked on the "Play" button
				if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 280 && mouseY <= 280 + 60) {
					PlaySound(L"map_music.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
					screen = 1;
				}
				//checks if the player clicked on the "Settings" button
				else if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 360 && mouseY <= 360 + 60) {
					PlaySound(NULL, NULL, 0);
					screen = 2;
				}
				//checks if the player clicked on the "Catalog" button
				else if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 440 && mouseY <= 440 + 60) {
					PlaySound(NULL, NULL, 0);
					screen = 3;
				}
				//checks if the player clicked on the "Credits" text
				else if (mouseX >= 1010 && mouseX <= 1010 + 80 && mouseY >= 13 && mouseY <= 13 + 14) {
					PlaySound(L"credits_music.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
					screen = 4;
				}
			}

			if (screen == 4) {
				if (mouseX >= 70 && mouseX <= 70 + 50 && mouseY >= 725 && mouseY <= 725 + 20) {
					PlaySound(L"menu_music.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
					screen = 0;
				}
			}
			if (screen == 1) {
				//checks if the player clicked one of the planets
				for (int i = 0; i < 8; i++) {
					int gapX = mouseX - planetPosX[i];
					int gapY = mouseY - planetPosY[i];
					if (gapX * gapX + gapY * gapY <= (planetRadius[i] + 4) * (planetRadius[i] + 4)) {
						selectedPlanet = i;
						planetHit = true;
					}
				}

				if (planetHit == false && mouseX >= 30 && mouseX < 30 + 620 && mouseY >= 50 && mouseY < 50 + 700) {
					selectedPlanet = -1;
				}

				//checks if the player clicked "Build a rocket"
				if (mouseX >= 680 && mouseX < 680 + 370 && mouseY >= 600 && mouseY < 600 + 50) {
					screen = 5;
				}

				//checks if the player clicked the return button
				if (mouseX >= 850 && mouseX <= 850 + 200 && mouseY >= 700 && mouseY <= 700 + 60) {
					PlaySound(L"menu_music.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
					selectedPlanet = -1;
					screen = 0;
				}
			}
		}

		//main menu screen
		if (screen == 0) {
			DrawStars();
			DrawMoon();
			DrawPlanet();
			DrawOss(ossCenter[0], ossCenter[1]);
			DrawButtons(mouseX, mouseY);
		}
		//solar system map screen
		else if (screen == 1) {
			Clear(controlPanelBackground);

			//scanlines
			for (int y = 0; y < IMM2D_HEIGHT; y = y + 4) {
				DrawLine(0, y, IMM2D_WIDTH, y, 1, controlPanelGridLines);
			}

			DrawRectangle(10, 10, 1080, 780, Transparent, ButtonOutline);
			DrawString(30, 18, "NAVIGATION", "Consolas", 16, ButtonText, false);

			//map
			DrawRectangle(30, 50, 620, 700, Background);

			//map planets
			int sunCenterX = 340;
			int sunCenterY = 400;
			DrawCircle(sunCenterX, sunCenterY, 20, Sun);
			for (int i = 0; i < planetNumber; i++) {
				//moves the planet around its orbit
				planetAngle[i] = planetAngle[i] + planetSpeed[i];
				//how far to the left or the right of the center the planet is
				int planetX = sunCenterX + (int)(cos(planetAngle[i]) * orbitRadius[i]);
				//how far up or down of the center the planet is
				int planetY = sunCenterY + (int)(sin(planetAngle[i]) * orbitRadius[i]);
				planetPosX[i] = planetX;
				planetPosY[i] = planetY;
				//draws the planets and orbits
				DrawCircle(sunCenterX, sunCenterY, orbitRadius[i], Transparent, LineDim);
				DrawCircle(planetX, planetY, planetRadius[i], planetColor[i]);
			}
			DrawRectangle(850, 700, 200, 60, ButtonFill, ButtonOutline);
			DrawString(890, 715, "Return", "Consolas", 24, ButtonText, false);

			//shows the details of the clicked planet
			planetDetails();
			if (selectedPlanet == 2) {
				DrawRectangle(680, 600, 370, 50, ButtonFill, ButtonOutline);
				DrawString(865, 613, "Build a rocket", "Consolas", 20, ButtonText, true);
			}

		}
		//settings screen
		else if (screen == 2) {
			
		}
		//catalog screen
		else if (screen == 3) {
			
		}
		//credits screen
		else if (screen == 4) {
			credits();
			DrawString(100, 725, "Return", "Consolas", 15, ButtonText, true);
		}
		//VAB screen
		else if (screen == 5) {
			Clear(Background);
			drawVab();
			//checks the Return and Launch buttons
			if (LeftMousePressed()) {
				if (mouseX >= 850 && mouseX < 850 + 200 && mouseY >= 700 && mouseY < 700 + 60) {
					screen = 1;
					infoProbe = -1;
				}
				else if (mouseX >= 630 && mouseX < 630 + 200 && mouseY >= 700 && mouseY < 700 + 60) {
					screen = 6;
				}
			}
			//adds the clicked part to the rocket
			if (LeftMousePressed() && !mouseWasDown && openCategory >= 0) {
				int row = 0;
				for (int i = 0; i < 21; i++) {
					if (partCategory[i] == openCategory) {
						if ((i < 7 || i >= 17) && !(openCategory == 0 && mouseX >= 238) && rocketCount < 10 && mouseX >= 40 && mouseX < 270 && mouseY >= 110 + row * 68 && mouseY < 170 + row * 68) {
							rocketPart[rocketCount] = i;
							rocketCount++;
						}
						row++;
					}
				}
			}

			//removes the top part of the rocket
			if (LeftMousePressed() && !mouseWasDown && rocketCount > 0 && mouseX >= 430 && mouseX < 610 && mouseY >= 700 && mouseY < 760) {
				rocketCount--;
			}
			//takes away 100 kg of fuel
			if (LeftMousePressed() && !mouseWasDown && fuel > 0 && mouseX >= 835 && mouseX < 885 && mouseY >= 200 && mouseY < 240) {
				fuel = fuel - 100;
			}
			//adds 100 kg of fuel
			if (LeftMousePressed() && !mouseWasDown && mouseX >= 895 && mouseX < 945 && mouseY >= 200 && mouseY < 240) {
				fuel = fuel + 100;
			}
			//remembers the mouse for the next frame
			mouseWasDown = LeftMousePressed();

			//checks which category the player opened
			if (LeftMousePressed() && openCategory == -1) {
				if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 100 && mouseY < 100 + 32) {
					openCategory = 0;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 140 && mouseY < 140 + 32) {
					openCategory = 1;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 180 && mouseY < 180 + 32) {
					openCategory = 2;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 220 && mouseY < 220 + 32) {
					openCategory = 3;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 260 && mouseY < 260 + 32) {
					openCategory = 4;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 300 && mouseY < 300 + 32) {
					openCategory = 5;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 340 && mouseY < 340 + 32) {
					openCategory = 6;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 380 && mouseY < 380 + 32) {
					openCategory = 7;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 420 && mouseY < 420 + 32) {
					openCategory = 8;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 460 && mouseY < 460 + 32) {
					openCategory = 9;
				}
				else if (mouseX >= 40 && mouseX < 40 + 230 && mouseY >= 500 && mouseY < 500 + 32) {
					openCategory = 10;
				}
			}

			//checks if the player clicked the ? button
			if (LeftMousePressed() && openCategory == 0 && infoProbe == -1) {
				if (mouseX >= 238 && mouseX < 238 + 24 && mouseY >= 128 && mouseY < 128 + 24) {
					infoProbe = 0;
				}
				else if (mouseX >= 238 && mouseX < 238 + 24 && mouseY >= 196 && mouseY < 196 + 24) {
					infoProbe = 1;
				}
				else if (mouseX >= 238 && mouseX < 238 + 24 && mouseY >= 264 && mouseY < 264 + 24) {
					infoProbe = 2;
				}
				else if (mouseX >= 238 && mouseX < 238 + 24 && mouseY >= 332 && mouseY < 332 + 24) {
					infoProbe = 3;
				}
			}

			//closes the details box when the player clicks Return
			if (LeftMousePressed() && openCategory != -1 && mouseX >= 50 && mouseX < 50 + 210 && mouseY >= 680 && mouseY < 680 + 40) {
				openCategory = -1;
				infoProbe = -1;
			}

			//checks the player clicked the X to close the details box
			if (LeftMousePressed() && infoProbe != -1) {
				if (mouseX >= 630 && mouseX < 630 + 30 && mouseY >= 120 && mouseY < 120 + 30) {
					infoProbe = -1;
				}
			}
		}
		//flight screen
		else if (screen == 6) {

		}

		//oss
		ossAngle = ossAngle + 0.0005;
		ossCenter[0] = (int)(550 + (640 * cos(ossAngle)));
		ossCenter[1] = (int)(1200 + (640 * sin(ossAngle)));

		Present();
		Wait(30);
	}
}

//draws the stars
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

//draws the moon in the menu
void DrawMoon()
{
	DrawImage(665, 215, moon);

	//moon's orbit
	DrawCircle(780, 330, 135, Transparent, LineDim);
}

//draws Terra Nova in the menu
void DrawPlanet()
{
	DrawImage(-50, 600, terraNova);

	//Terra Nova's orbit
	DrawCircle(550, 1200, 640, Transparent, LineDim);
}

//draws the menu buttons
void DrawButtons(int mouseX, int mouseY)
{
	//button 1
	DrawRectangle(400, 280, 300, 60, ButtonFill, ButtonOutline);
	DrawString(550, 295, "Play", "Consolas", 24, ButtonText, true);
	if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 280 && mouseY <= 280 + 60) {
		DrawString(365, 295, "> ", "Consolas", 24, ButtonText, false);
	}
	//button 2
	DrawRectangle(400, 360, 300, 60, ButtonFill, ButtonOutline);
	DrawString(550, 375, "Settings", "Consolas", 24, ButtonText, true);
	if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 360 && mouseY <= 360 + 60) {
		DrawString(365, 375, "> ", "Consolas", 24, ButtonText, false);
	}

	//button 3
	DrawRectangle(400, 440, 300, 60, ButtonFill, ButtonOutline);
	DrawString(550, 455, "Catalog", "Consolas", 24, ButtonText, true);
	if (mouseX >= 400 && mouseX <= 400 + 300 && mouseY >= 440 && mouseY <= 440 + 60) {
		DrawString(365, 455, "> ", "Consolas", 24, ButtonText, false);
	}

	//credits button
	DrawString(1050, 10, "Credits", "Consolas", 14, ButtonText, true);
}

//draws the credits screen
void credits()
{
	Clear(Background);
	DrawString(300, 100, "This game was created thanks to", "Consolas", 20, ButtonText, false);
	DrawString(300, 250, "Developer - Mattia Galtarossa (Minifire1)", "Consolas", 15, ButtonText, false);
	DrawString(300, 280, "Tech Lead - Claude Code", "Consolas", 15, ButtonText, false);
}

//draws the space station
void DrawOss(int centerX, int centerY)
{
	//oss left solar panels
	DrawRectangle(centerX - 50, centerY - 6, 23, 12, PanelBlue);
	DrawRectangle(centerX - 50, centerY - 6, 23, 12, Transparent, MetalLight);
	//oss right solar panels
	DrawRectangle(centerX + 27, centerY - 6, 23, 12, PanelBlue);
	DrawRectangle(centerX + 27, centerY - 6, 23, 12, Transparent, MetalLight);
	//left strut
	DrawLine(centerX - 15, centerY, centerX - 27, centerY, 1, MetalDark);
	//right strut
	DrawLine(centerX + 15, centerY, centerX + 27, centerY, 1, MetalDark);
	//hub
	DrawRectangle(centerX - 15, centerY - 4, 30, 8, StationBody);
	DrawRectangle(centerX - 15, centerY + 2, 30, 2, MetalDark);
	//hub stripe
	DrawRectangle(centerX - 15, centerY - 4, 30, 2, StationLight);
	//hub rivets
	DrawPixel(centerX - 10, centerY - 2, MetalLight);
	DrawPixel(centerX - 5, centerY - 2, MetalLight);
	DrawPixel(centerX + 5, centerY - 2, MetalLight);
	DrawPixel(centerX + 10, centerY - 2, MetalLight);
	//lab module
	DrawRectangle(centerX - 24, centerY - 4, 9, 7, StationBody);
	DrawRectangle(centerX - 24, centerY - 4, 9, 2, Gold);
	DrawRectangle(centerX - 24, centerY + 3, 9, 1, MetalDark);
	//habitat module
	DrawRectangle(centerX + 15, centerY - 4, 9, 7, StationBody);
	DrawRectangle(centerX + 15, centerY - 4, 9, 2, Gold);
	DrawRectangle(centerX + 15, centerY + 3, 9, 1, MetalDark);
	//left radiator
	DrawRectangle(centerX - 9, centerY + 4, 2, 6, RadiatorWhite);
	DrawRectangle(centerX - 9, centerY + 7, 2, 1, MetalDark);
	//right radiator
	DrawRectangle(centerX + 7, centerY + 4, 2, 6, RadiatorWhite);
	DrawRectangle(centerX + 7, centerY + 7, 2, 1, MetalDark);
	//antenna
	DrawLine(centerX, centerY - 4, centerX, centerY - 13, 1, StationLight);
	DrawCircle(centerX, centerY - 13, 1, White);
	DrawLine(centerX -2, centerY - 10, centerX + 2, centerY - 10, 1, MetalLight);
	//docking port
	DrawCircle(centerX, centerY + 4, 4, MetalDark);
	DrawCircle(centerX, centerY + 4, 3, DockRing);
	DrawCircle(centerX, centerY + 4, 2, DockGrey);
	DrawRectangle(centerX - 3, centerY + 7, 6, 2, MetalDark);
	//windows
	DrawPixel(centerX -22, centerY -2, WindowLight);
	DrawPixel(centerX - 19, centerY - 2, WindowLight);
	DrawPixel(centerX - 22, centerY + 1, WindowLight);
	DrawPixel(centerX - 19, centerY + 1, WindowLight);
	DrawPixel(centerX + 17, centerY - 2, WindowLight);
	DrawPixel(centerX + 20, centerY - 2, WindowLight);
	DrawPixel(centerX + 17, centerY + 1, WindowLight);
	DrawPixel(centerX + 20, centerY + 1, WindowLight);
}

//writes the info of the selected planet
void planetDetails()
{
	if (selectedPlanet == 0) {
		DrawString(680, 60, "Kerrin", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: Rocky", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 58.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 88 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 176 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 0.38 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: -180 to 430 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: almost none", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: Iron Ore", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 4 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: Unexplored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 91 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
	else if (selectedPlanet == 1) {
		DrawString(680, 60, "Ashvel", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: Rocky", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 108.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 225 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 243 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 0.91 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: 460 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: thick carbon dioxide", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: Sulphur", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 3 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: Unexplored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 145 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
	else if (selectedPlanet == 2) {
		DrawString(680, 60, "Terra Nova", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: Rocky", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 150.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 365 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 24 hours", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 1.00 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: -88 to 58 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: nitrogen and oxygen", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 1", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: water, food, metals", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 5 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: explored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 0 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
	else if (selectedPlanet == 3) {
		DrawString(680, 60, "Rhaxis", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: Rocky", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 228.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 687 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 25 hours", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 0.38 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: -125 to 20 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: thin carbon dioxide", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 2", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: iron ore, titanium", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 4 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: unexplored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 258 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
	else if (selectedPlanet == 4) {
		DrawString(680, 60, "Gorvan", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: gas giant", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 778.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 11.9 years", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 10 hours", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 2.50 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: -150 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: dense hydrogen and helium", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 79", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: helium, hydrogen", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 2 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: unexplored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 1000 days", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
	else if (selectedPlanet == 5) {
		DrawString(680, 60, "Sythera", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: gas giant", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 1.430.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 29.5 years", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 11 hours", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 1.10 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: -178 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: hydrogen and helium", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 83", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: ice, rare metals", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 3 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: unexplored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 6 years", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
	else if (selectedPlanet == 6) {
		DrawString(680, 60, "Ilun", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: ice giant", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 2.870.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 84 years", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 17 hours", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 0.90 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: -224 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: hydrogen, helium, methane", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 27", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: methane, ice", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 2 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: unexplored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 16 years", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
	else if (selectedPlanet == 7) {
		DrawString(680, 60, "Dremar", "Consolas", 20, ButtonText, false);
		DrawString(680, 135, "DETAILS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 175, "Type: ice giant", "Consolas", 15, ButtonText, false);
		DrawString(680, 200, "Distance from the sun: 4.500.000.000Km", "Consolas", 15, ButtonText, false);
		DrawString(680, 225, "Year: 165 years", "Consolas", 15, ButtonText, false);
		DrawString(680, 250, "Day: 16 hours", "Consolas", 15, ButtonText, false);
		DrawString(680, 275, "Gravity: 1.10 g", "Consolas", 15, ButtonText, false);
		DrawString(680, 300, "Temperature: -214 C", "Consolas", 15, ButtonText, false);
		DrawString(680, 325, "Atmosphere: hydrogen, helium, methane", "Consolas", 15, ButtonText, false);
		DrawString(680, 350, "Moons: 14", "Consolas", 15, ButtonText, false);
		DrawString(680, 375, "Main resource: methane, ice", "Consolas", 15, ButtonText, false);
		DrawString(680, 400, "Mining rating: 1 of 5", "Consolas", 15, ButtonText, false);

		DrawLine(680, 430, 1050, 430, 2, ButtonText);

		DrawString(680, 445, "MISSIONS:", "Consolas", 20, ButtonText, false);
		DrawString(680, 485, "Status: unexplored", "Consolas", 15, ButtonText, false);
		DrawString(680, 510, "Probes sent: 0", "Consolas", 15, ButtonText, false);
		DrawString(680, 535, "Travel time: 30 years", "Consolas", 15, ButtonText, false);
		DrawString(680, 560, "Mining sites: 0", "Consolas", 15, ButtonText, false);
	}
}

void drawVab()
{
	//draws the back wall
	DrawRectangle(20, 50, 1060, 430, backWall);
	//draws the lower wall shade
	DrawRectangle(20, 330, 1060, 150, wallShade);
	//draws the ceiling strip
	DrawRectangle(20, 50, 1060, 20, ceilingStrip);
	//draws the wall seams
	DrawLine(20, 110, 1080, 110, 1, seamLines);
	DrawLine(20, 170, 1080, 170, 1, seamLines);
	DrawLine(20, 230, 1080, 230, 1, seamLines);
	DrawLine(20, 290, 1080, 290, 1, seamLines);
	DrawLine(20, 350, 1080, 350, 1, seamLines);
	DrawLine(20, 410, 1080, 410, 1, seamLines);
	//draws the floor
	DrawRectangle(20, 480, 1060, 300, vabFloor);
	//draws the floor lines
	DrawLine(20, 550, 1080, 550, 1, floorLines);
	DrawLine(20, 525, 1080, 525, 1, floorLines);
	DrawLine(20, 555, 1080, 555, 1, floorLines);
	DrawLine(20, 590, 1080, 590, 1, floorLines);
	DrawLine(20, 635, 1080, 635, 1, floorLines);
	DrawLine(20, 690, 1080, 690, 1, floorLines);
	DrawLine(20, 760, 1080, 760, 1, floorLines);
	//draws the windows
	DrawRectangle(80, 95, 12, 8, windows);
	DrawRectangle(180, 95, 12, 8, windows);
	DrawRectangle(280, 95, 12, 8, windows);
	DrawRectangle(800, 95, 12, 8, windows);
	DrawRectangle(900, 95, 12, 8, windows);

	DrawRectangle(80, 255, 12, 8, windows);
	DrawRectangle(180, 255, 12, 8, windows);
	DrawRectangle(280, 255, 12, 8, windows);
	DrawRectangle(800, 255, 12, 8, windows);
	DrawRectangle(900, 255, 12, 8, windows);
	//draws the steel beams
	DrawRectangle(40, 50, 6, 430, steelBeams);
	DrawRectangle(140, 50, 6, 430, steelBeams);
	DrawRectangle(240, 50, 6, 430, steelBeams);
	DrawRectangle(340, 50, 6, 430, steelBeams);
	DrawRectangle(760, 50, 6, 430, steelBeams);
	DrawRectangle(860, 50, 6, 430, steelBeams);
	DrawRectangle(960, 50, 6, 430, steelBeams);
	DrawRectangle(1040, 50, 6, 430, steelBeams);
	//draws the centre rocket bay
	DrawRectangle(400, 150, 300, 330, centerRocketBay);
	//draws the rocket bay rails
	DrawRectangle(392, 150, 6, 330, steelBeams);
	DrawRectangle(702, 150, 6, 330, steelBeams);
	//draws the service towers
	DrawRectangle(60, 120, 70, 360, steelBeams);
	DrawRectangle(970, 120, 70, 360, steelBeams);
	//draws the towers ledges
	DrawRectangle(60, 160, 150, 8, steelBeams);
	DrawRectangle(60, 240, 150, 8, steelBeams);
	DrawRectangle(60, 320, 150, 8, steelBeams);
	DrawRectangle(60, 400, 150, 8, steelBeams);

	DrawRectangle(890, 160, 150, 8, steelBeams);
	DrawRectangle(890, 240, 150, 8, steelBeams);
	DrawRectangle(890, 320, 150, 8, steelBeams);
	DrawRectangle(890, 400, 150, 8, steelBeams);
	//draws the tower edge shadings
	DrawRectangle(60, 120, 3, 360, beamHighlight);
	DrawRectangle(127, 120, 3, 360, beamShadow);

	DrawRectangle(970, 120, 3, 360, beamHighlight);
	DrawRectangle(1037, 120, 3, 360, beamShadow);
	//draws the rivets
	DrawPixel(65, 140, rivets);
	DrawPixel(65, 220, rivets);
	DrawPixel(65, 300, rivets);
	DrawPixel(65, 380, rivets);
	DrawPixel(65, 440, rivets);

	DrawPixel(125, 140, rivets);
	DrawPixel(125, 220, rivets);
	DrawPixel(125, 300, rivets);
	DrawPixel(125, 380, rivets);
	DrawPixel(125, 440, rivets);
	//draws the warning stripes
	DrawRectangle(60, 460, 10, 20, warningYellow);
	DrawRectangle(70, 460, 10, 20, warningBlack);
	DrawRectangle(80, 460, 10, 20, warningYellow);
	DrawRectangle(90, 460, 10, 20, warningBlack);
	DrawRectangle(100, 460, 10, 20, warningYellow);
	DrawRectangle(110, 460, 10, 20, warningBlack);
	DrawRectangle(120, 460, 10, 20, warningYellow);

	DrawRectangle(970, 460, 10, 20, warningYellow);
	DrawRectangle(980, 460, 10, 20, warningBlack);
	DrawRectangle(990, 460, 10, 20, warningYellow);
	DrawRectangle(1000, 460, 10, 20, warningBlack);
	DrawRectangle(1010, 460, 10, 20, warningYellow);
	DrawRectangle(1020, 460, 10, 20, warningBlack);
	DrawRectangle(1030, 460, 10, 20, warningYellow);
	//draws the crane bar
	DrawRectangle(380, 128, 340, 8, craneSteel);
	DrawRectangle(380, 128, 340, 2, craneHighlight);
	//draws the crane hook
	DrawLine(550, 136, 550, 190, 2, hook);
	DrawCircle(550, 190, 4, warningYellow);
	//draws the lights
	DrawCircle(200, 60, 4, vabLights);
	DrawCircle(350, 60, 4, vabLights);
	DrawCircle(500, 60, 4, vabLights);
	DrawCircle(600, 60, 4, vabLights);
	DrawCircle(750, 60, 4, vabLights);
	DrawCircle(900, 60, 4, vabLights);
	//draws the boxes
	DrawRectangle(150, 500, 50, 40, box);
	DrawRectangle(900, 520, 50, 40, box);
	DrawLine(150, 500, 200, 500, 4, boxTop);
	DrawLine(900, 520, 950, 520, 4, boxTop);
	//draws the launch pad
	DrawRectangle(430, 460, 240, 20, vabPad);
	//draws the 2 buttons
	DrawRectangle(850, 700, 200, 60, ButtonFill, ButtonOutline);
	DrawRectangle(630, 700, 200, 60, ButtonFill, ButtonOutline);
	DrawString(890, 715, "Return", "Consolas", 24, ButtonText, false);
	DrawString(670, 715, "Launch", "Consolas", 24, ButtonText, false);
	DrawRectangle(430, 700, 180, 60, ButtonFill, ButtonOutline);
	DrawString(475, 715, "Remove", "Consolas", 24, ButtonText, false);

	//draws the rocket being built
	for (int i = 0; i < rocketCount; i++) {
		DrawRectangle(475, 430 - i * 30, 150, 28, Transparent, controlPanelGridLines);
		DrawString(550, 436 - i * 30, partName[rocketPart[i]], "Consolas", 12, ButtonText, true);
	}

	//draws the catalogue panel
	DrawRectangle(30, 60, 250, 680, controlPanelBackground, ButtonOutline);
	if (openCategory == -1) {
		//draws the parts catalogue
		DrawString(45, 70, "PARTS", "Consolas", 16, ButtonText, false);
		DrawRectangle(40, 100, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 108, "Probes", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 140, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 148, "Electronics", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 180, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 188, "Fuel Tanks", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 220, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 228, "Engines", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 260, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 268, "Boosters", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 300, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 308, "Communications", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 340, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 348, "Science", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 380, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 388, "Heat Shields", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 420, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 428, "Parachutes", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 460, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 468, "Aerodynamics", "Consolas", 15, ButtonText, false);
		DrawRectangle(40, 500, 230, 32, Transparent, controlPanelGridLines);
		DrawString(50, 508, "Mining", "Consolas", 15, ButtonText, false);
	}
	//draws the probes list
	else if (openCategory == 0) {
		DrawString(45, 70, "Probes", "Consolas", 16, ButtonText, false);
		DrawRectangle(40, 110, 230, 60, Transparent, controlPanelGridLines);
		DrawRectangle(238, 128, 24, 24, Transparent, controlPanelGridLines);
		DrawString(55, 116, "Beacon", "Consolas", 15, ButtonText, false);
		DrawString(55, 134, "84kg no SAS", "Consolas", 12, ButtonText, false);
		DrawString(55, 150, "Price = 2.000$", "Consolas", 12, ButtonText, false);
		DrawString(250, 131, "?", "Consolas", 15, ButtonText, true);
		DrawRectangle(40, 178, 230, 60, Transparent, controlPanelGridLines);
		DrawRectangle(238, 196, 24, 24, Transparent, controlPanelGridLines);
		DrawString(55, 184, "Scout", "Consolas", 15, ButtonText, false);
		DrawString(55, 202, "100kg hold SAS", "Consolas", 12, ButtonText, false);
		DrawString(55, 218, "Price = 8.000$", "Consolas", 12, ButtonText, false);
		DrawString(250, 199, "?", "Consolas", 15, ButtonText, true);
		DrawRectangle(40, 246, 230, 60, Transparent, controlPanelGridLines);
		DrawRectangle(238, 264, 24, 24, Transparent, controlPanelGridLines);
		DrawString(55, 252, "Surveyor", "Consolas", 15, ButtonText, false);
		DrawString(55, 270, "203kg 3 SAS modes", "Consolas", 12, ButtonText, false);
		DrawString(55, 286, "Price = 30.000$", "Consolas", 12, ButtonText, false);
		DrawString(250, 267, "?", "Consolas", 15, ButtonText, true);
		DrawRectangle(40, 314, 230, 60, Transparent, controlPanelGridLines);
		DrawRectangle(238, 332, 24, 24, Transparent, controlPanelGridLines);
		DrawString(55, 320, "Voyager", "Consolas", 15, ButtonText, false);
		DrawString(55, 338, "722kg all SAS modes", "Consolas", 12, ButtonText, false);
		DrawString(55, 354, "Price = 120.000$", "Consolas", 12, ButtonText, false);
		DrawString(250, 335, "?", "Consolas", 15, ButtonText, true);
		DrawRectangle(50, 680, 210, 40, Transparent, controlPanelGridLines);
		DrawString(155, 691, "Return", "Consolas", 15, ButtonText, true);
		//draws the details box
		if (infoProbe != -1) {
			DrawRectangle(290, 110, 380, 280, controlPanelBackground, ButtonOutline);
			DrawRectangle(630, 120, 30, 30, Transparent, ButtonOutline);
			DrawString(645, 127, "X", "Consolas", 15, ButtonText, true);
			//divider line
			DrawLine(300, 160, 660, 160, 1, ButtonOutline);
			if (infoProbe == 0) {
				DrawString(310, 125, "Beacon", "Consolas", 20, ButtonText, false);
				DrawString(310, 175, "Mass: 84kg", "Consolas", 15, ButtonText, false);
				DrawString(310, 200, "SAS: none", "Consolas", 15, ButtonText, false);
				DrawString(310, 225, "Science slots: 0", "Consolas", 15, ButtonText, false);
				DrawString(310, 250, "Price: 2.000$", "Consolas", 15, ButtonText, false);
				DrawString(310, 275, "Based on: Sputnik 1 (1957)", "Consolas", 15, ButtonText, false);
				DrawString(310, 320, "A simple radio sphere", "Consolas", 15, ButtonText, false);
				DrawString(310, 345, "Cheap and light, no steering", "Consolas", 15, ButtonText, false);
			}
			else if (infoProbe == 1) {
				DrawString(310, 125, "Scout", "Consolas", 20, ButtonText, false);
				DrawString(310, 175, "Mass: 100kg", "Consolas", 15, ButtonText, false);
				DrawString(310, 200, "SAS: hold", "Consolas", 15, ButtonText, false);
				DrawString(310, 225, "Science slots: 1", "Consolas", 15, ButtonText, false);
				DrawString(310, 250, "Price: 8.000$", "Consolas", 15, ButtonText, false);
				DrawString(310, 275, "Based on: game design", "Consolas", 15, ButtonText, false);
				DrawString(310, 320, "A small core that can", "Consolas", 15, ButtonText, false);
				DrawString(310, 345, "hold its direction", "Consolas", 15, ButtonText, false);
			}
			else if (infoProbe == 2) {
				DrawString(310, 125, "Surveyor", "Consolas", 20, ButtonText, false);
				DrawString(310, 175, "Mass: 203kg", "Consolas", 15, ButtonText, false);
				DrawString(310, 200, "SAS: hold, prograde, retrograde", "Consolas", 15, ButtonText, false);
				DrawString(310, 225, "Science slots: 2", "Consolas", 15, ButtonText, false);
				DrawString(310, 250, "Price: 30.000$", "Consolas", 15, ButtonText, false);
				DrawString(310, 275, "Based on: Mariner 2 (1962)", "Consolas", 15, ButtonText, false);
				DrawString(310, 320, "Built for visits to other", "Consolas", 15, ButtonText, false);
				DrawString(310, 345, "planets, with 2 instruments", "Consolas", 15, ButtonText, false);
			}
			else if (infoProbe == 3) {
				DrawString(310, 125, "Voyager", "Consolas", 20, ButtonText, false);
				DrawString(310, 175, "Mass: 722kg", "Consolas", 15, ButtonText, false);
				DrawString(310, 200, "SAS: all", "Consolas", 15, ButtonText, false);
				DrawString(310, 225, "Science slots: 4", "Consolas", 15, ButtonText, false);
				DrawString(310, 250, "Price: 120.000$", "Consolas", 15, ButtonText, false);
				DrawString(310, 275, "Based on: Voyager 1 (1977)", "Consolas", 15, ButtonText, false);
				DrawString(310, 320, "A deep space probe with", "Consolas", 15, ButtonText, false);
				DrawString(310, 345, "4 instruments and a dish", "Consolas", 15, ButtonText, false);
			}
		}
	}
	//draws the parts of the open category
	else {
		int row = 0;
		for (int i = 0; i < 17; i++) {
			if (partCategory[i] == openCategory) {
				DrawString(55, 110 + row * 68, partName[i], "Consolas", 15, ButtonText, false);
				DrawRectangle(40, 110 + row * 68, 230, 60, Transparent, controlPanelGridLines);
				DrawString(55, 134 + row * 68, partLine1[i], "Consolas", 12, ButtonText, false);
				DrawString(55, 150 + row * 68, partLine2[i], "Consolas", 12, ButtonText, false);
				row++;
			}
		}
		DrawRectangle(50, 680, 210, 40, Transparent, controlPanelGridLines);
		DrawString(155, 691, "Return", "Consolas", 15, ButtonText, true);
	}

	//draws the rocket statistics
	DrawRectangle(820, 60, 250, 580, controlPanelBackground, ButtonOutline);
	//adds up the mass of the parts and the room for fuel
	int mass = 0;
	int maxFuel = 0;
	for (int i = 0; i < rocketCount; i++) {
		mass = mass + partMass[rocketPart[i]];
		//part 2 is the small fuel tank
		if (rocketPart[i] == 2) {
			maxFuel = maxFuel + 1000;
		}
	}
	//no more fuel than the tanks can hold
	if (fuel > maxFuel) {
		fuel = maxFuel;
	}
	//shows the statistics
	DrawString(835, 70, "STATS", "Consolas", 16, ButtonText, false);
	std::string text = "Dry mass: " + std::to_string(mass) + " kg";
	DrawString(835, 110, text.c_str(), "Consolas", 15, ButtonText, false);
	text = "Fuel: " + std::to_string(fuel) + " / " + std::to_string(maxFuel) + " kg";
	DrawString(835, 140, text.c_str(), "Consolas", 15, ButtonText, false);
	text = "Total: " + std::to_string(mass + fuel) + " kg";
	DrawString(835, 165, text.c_str(), "Consolas", 15, ButtonText, false);
	//the - and + buttons
	DrawRectangle(835, 200, 50, 40, ButtonFill, ButtonOutline);
	DrawString(860, 210, "-", "Consolas", 16, ButtonText, true);
	DrawRectangle(895, 200, 50, 40, ButtonFill, ButtonOutline);
	DrawString(920, 210, "+", "Consolas", 16, ButtonText, true);
	//draws the frame and title
	DrawRectangle(10, 10, 1080, 780, Transparent, ButtonOutline);
	DrawString(30, 18, "VEHICLE ASSEMBLY BUILDING", "Consolas", 16, ButtonText, false);
}