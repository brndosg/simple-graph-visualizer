
#include <stdio.h>
#include <stdlib.h>
#include "graph.c"
#include "gui.c"
#include "raylib.h"
#include "resource_dir.h"	// utility header for SearchAndSetResourceDir
const int screenWidth = 1400;
const int screenHeight = 800;

int main() {
	scaleX = 20;
	scaleY = 4;
	userInput = (char*)calloc(2, sizeof(char32_t));
	if (userInput == NULL) { printf("Memory failed"); return; }
	float x[] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 10.0};
	float y[] = {0.0, 2.0, 4.0, 6.0, 8.0, 10.0, 12.0};
	int sizeArray = sizeof(x) / sizeof(float);
	graphData* myGraph = inputGraphData(x, y, sizeArray);
	InitWindow(screenWidth, screenHeight, "Brando's Graphing");
	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);
		DrawLine((screenWidth / 8), 0, (screenWidth / 8), screenHeight, WHITE);		// y-axis of graph
		DrawLine(0, (screenHeight / 2), screenWidth, (screenHeight / 2), WHITE);	// x-axis of graph
		drawInputBox(300, 150);
		drawSinusoidalGraph(trigFunc, amplitude, frequency, phaseShift, verticalShift, scaleX, scaleY, 20);
		EndDrawing();
	}
	freeGraph(myGraph);
	free(userInput);
	CloseWindow();
	return 0;
}