#include "graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "raylib.h"
#include "resource_dir.h"

// Function for inputting the data of graph
graphData* inputGraphData(float* x, float* y, int sizeOfArray) {
	graphData* graph = malloc(sizeof(graphData));	// Set size of struct
	graph->X = calloc(sizeOfArray, sizeof(float));	// Set size of X array
	graph->Y = calloc(sizeOfArray, sizeof(float));	// Set size of Y array
	if (graph == NULL) return NULL;
	if (graph->X == NULL || graph->Y == NULL) return NULL;

	for (int i = 0; i < sizeOfArray; i++) {
		graph->X[i] = x[i];
		graph->Y[i] = y[i];
	}
	return graph;
}

Vector2 getScreenCoords(float x, float y, int scaleX, int scaleY) {
	Vector2 screenCoords = { (GetScreenWidth() / 8) + (x * scaleX), (GetScreenHeight() / 2) - (y * scaleY) };
	return screenCoords;
}

void labelAxis(int scaleX, int scaleY, float amplitude) {
	// x-axis
	for (int i = 0; i < GetScreenWidth(); i += (scaleX/4)) {
		Vector2 screenCoords = getScreenCoords(i, 0, scaleX, scaleY);
		DrawText(TextFormat("%d", i), screenCoords.x - 5, screenCoords.y + 10, 20, RED);
		DrawLine(screenCoords.x, screenCoords.y - 10, screenCoords.x, screenCoords.y + 10, RED);
	}

	// y-axis
	for (int i = (-amplitude); i < GetScreenHeight(); i += amplitude) {
		Vector2 screenCoords = getScreenCoords(0, i, scaleX, scaleY);
		if (i != 0) {
			DrawText(TextFormat("%d", i), screenCoords.x - 50, screenCoords.y - 5, 20, RED);
			DrawLine(screenCoords.x - 10, screenCoords.y, screenCoords.x + 10, screenCoords.y, RED);
		}
	}
}

// Function for drawing a graph using individual coordinates
void drawCoordGraph(graphData* g, int sizeOfArray, float scale) {
	float scaleX = 0.0f;
	float scaleY = 0.0f;
	if (scale == 0) {
		scaleX = (g->X[1] - g->X[0]) * 5;	// Auto scale for x-axis
		scaleY = (g->Y[1] - g->Y[0]) * 5;	// Auto scale for y-axis
	}
	else {
		scaleX = scale;
		scaleY = scale;
	}
	for (int i = 0; i < sizeOfArray; i++) {
		Vector2 screenCoords = {(GetScreenWidth() / 8) + (g->X[i] * scaleX), (GetScreenHeight() / 2) - (g->Y[i] * scaleY)};
		DrawCircleV(screenCoords, 4, BLUE);	// Draws dot coordinates
		if (i != sizeOfArray) {
			Vector2 screenCoordsNext = { (GetScreenWidth() / 8) + (g->X[i + 1] * scaleX), (GetScreenHeight() / 2) - (g->Y[i + 1] * scaleY) };
			DrawLineV(screenCoords, screenCoordsNext, WHITE);	// Draws line between the dots
		}

	}
	
}

void drawSinusoidalGraph(int trigFunc, float amplitude, float frequency, float phaseShift, float verticalShift, int scaleX, int scaleY, float samplingRate) {
	float x;
	float y;
	float yNext;
	labelAxis(scaleX, scaleY, amplitude);
	for (x = 0; x < (GetScreenWidth() - (GetScreenWidth() / 8)); x += (1/samplingRate)) {
		switch (trigFunc) {
		case 1:		// Sine operation
			y = amplitude * sinf(frequency * (x - phaseShift)) + verticalShift;
			yNext = amplitude * sinf(frequency * ((x + (1 / samplingRate)) - phaseShift)) + verticalShift;
			break;
		case 2:		// Cosine operation
			y = amplitude * cosf(frequency * (x - phaseShift)) + verticalShift;
			yNext = amplitude * cosf(frequency * ((x + (1 / samplingRate)) - phaseShift)) + verticalShift;
			break;
		case 3:		// Tangent operation (WIP)
			y = amplitude * tanf(frequency * (x - phaseShift)) + verticalShift;
			yNext = amplitude * tanf(frequency * ((x + (1 / samplingRate)) - phaseShift)) + verticalShift;
			break;
		}
		Vector2 screenCoords = getScreenCoords(x, y, scaleX, scaleY);	// Coordinates based on pixel location
		if (screenCoords.x < GetScreenWidth()) {	// Edge of screen check
			Vector2 screenCoordsNext = { screenCoords.x + (scaleX/samplingRate), (GetScreenHeight() / 2) - (yNext * scaleY) };			// Next coordinates for line drawing
			if (x != (GetScreenWidth() - (GetScreenWidth() / 8))) {
				DrawLineEx(screenCoords, screenCoordsNext, 3.0,  WHITE);
			}
		}
		else {
			return;
		}
	}
}

// Function for freeing memory
void freeGraph(graphData* g) {
	free(g->X);
	free(g->Y);
	free(g);
}
