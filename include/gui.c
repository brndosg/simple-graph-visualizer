#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <uchar.h>
#include "raylib.h"
#include "resource_dir.h"

int trigFunc, trigFuncIndex, amplitudeIndex, frequencyIndex, frequencyIndexEnd, psIndex, psIndexEnd, vsIndex, vsIndexEnd, scaleX, scaleY;
float amplitude, frequency, phaseShift, verticalShift, samplingRate;
char* userInput;
int index = 0;	

void inputToFunction() {
	amplitude = 0.0; frequency = 0.0; phaseShift = 0.0; verticalShift = 0.0;
	// Trig Function 
	for (int i = 0; i < index; i++) {
		if (trigFunc == NULL && userInput[i - 2] == 's' && userInput[i - 1] == 'i' && userInput[i] == 'n') {
			trigFuncIndex = i;
			trigFunc = 1;
		}
		if (trigFunc == NULL && userInput[i - 2] == 'c' && userInput[i - 1] == 'o' && userInput[i] == 's') {
			trigFuncIndex = i;
			trigFunc = 2;
		}
		if (frequencyIndex == NULL && trigFuncIndex && userInput[i] == '(') {
			frequencyIndex = i + 1;
		}
		if (frequencyIndexEnd == NULL && frequencyIndex && userInput[i] == 'x') {
			frequencyIndexEnd = i;
		}
		if (psIndex == NULL && frequencyIndexEnd && (userInput[i] == '+' || userInput[i] == '-')) {
			psIndex = index;
		}
		if (psIndexEnd == NULL  && userInput[i] == ')') {
			psIndexEnd = index-1;
		}
	}
	// Vertical shift
	if (vsIndex == NULL && psIndexEnd && index > psIndexEnd && (userInput[index-1] == '+' || userInput[index-1] == '-')) {
		vsIndex = index;
	}
	if (vsIndex && isdigit(userInput[index-1])) {
		vsIndexEnd = index-1;
	}
	if (vsIndexEnd && vsIndex && verticalShift == 0.0) {
		for (int k = vsIndex; k <= vsIndexEnd; k++) {
			if (isdigit(userInput[k])) {
				verticalShift = verticalShift * 10 + (userInput[k] - 48);
			}
			else {
				verticalShift = 0.0;
				vsIndex = NULL;
				vsIndexEnd = NULL;
				break;
			}
		}
	}
	// Phase shift
	if (psIndexEnd && psIndex && phaseShift == 0.0) {
		if (psIndexEnd == psIndex) {
			phaseShift = 0.0;
		}
		for (int k = psIndex; k < psIndexEnd; k++) {
			if (isdigit(userInput[k])) {
				phaseShift = phaseShift * 10 + (userInput[k] - 48);
			}
			else {
				phaseShift = 0.0;
				psIndex = NULL;
				psIndexEnd = NULL;
				break;
			}
		}
	}
	// Frequency
	if (frequencyIndexEnd && frequencyIndex && frequency == 0.0) {
		if (frequencyIndex == frequencyIndexEnd) {
			frequency = 1.0;
		}
		for (int k = frequencyIndex; k < frequencyIndexEnd; k++) {
			if (isdigit(userInput[k])) {
				frequency = frequency * 10 + (userInput[k] - 48);
			}
			else {
				frequency = 0.0;
				frequencyIndexEnd = NULL;
				frequencyIndex = NULL;
				break;
			}
		}
	}
	// Amplitude
	if (trigFuncIndex && amplitude == 0.0) {
		amplitudeIndex = trigFuncIndex - 3;
		if (amplitudeIndex < 0) amplitude = 1;
		for (int k = 0; k <= amplitudeIndex; k++) {
			if (isdigit(userInput[k])) {
				amplitude = amplitude * 10 + (userInput[k] - 48);
			}
			else {
				amplitude = 1;
				break;
			}
		}
	}
	// Delete detection
	if (trigFuncIndex > index || frequencyIndexEnd > index || psIndexEnd > index || vsIndexEnd > index) {
		trigFunc = NULL;
		trigFuncIndex = NULL;
		amplitudeIndex = NULL;
		frequencyIndexEnd = NULL;
		frequencyIndex = NULL;
		psIndex = NULL;
		psIndexEnd = NULL;
		vsIndex = NULL;
		vsIndexEnd = NULL;
	}
	printf("Index: %d, %d\n", index, trigFuncIndex);
	printf("Amplitude: %f, %d\n", amplitude, amplitudeIndex);
	printf("Frequency: %f, %d, %d\n", frequency, frequencyIndex, frequencyIndexEnd);
	printf("Phase shift: %f, %d, %d\n", phaseShift, psIndex, psIndexEnd);
	printf("Vertical shift: %f, %d, %d\n", verticalShift, vsIndex, vsIndexEnd);
}

void getInput(int posX, int posY) {
	posX = posX + 10;
	posY = posY + 20;
	int keyPressed = GetCharPressed();
	while (keyPressed > 0) {	// Detect ASCII keys
		if (keyPressed >= 32 && keyPressed <= 128) {
			userInput[index + 1] = '\0';
			userInput[index] = (char)keyPressed;
			printf("%c ", userInput[index]);
			index++;
			inputToFunction();
			char* temp = realloc(userInput, (index + 1) * sizeof(char32_t));	// Temporary store memory for realloc
			if (temp == NULL) { free(userInput); printf("Memory failed"); return; }
			else { userInput = temp; }
		}
		keyPressed = GetCharPressed();
	}
	if (IsKeyPressed(KEY_BACKSPACE)) {	// Detects backspace
		if (index == 0) {
			return;
		}
		else {
			userInput[index - 1] = NULL;
			index--;
			inputToFunction();
			char* temp = realloc(userInput, (index+1) * sizeof(char32_t));	// Temporary store memory for realloc
			if (temp == NULL) { free(userInput); printf("Memory failed"); return; }
			else { userInput = temp; }
		}
	}
	DrawText(userInput, posX, posY, 25, WHITE);
}

void drawInputBox(int sizeWidth, int sizeHeight) {
	int posX = GetScreenWidth() / 1.4;
	int posY = GetScreenHeight() / 10;
	Rectangle box = { posX, posY, sizeWidth, sizeHeight };
	Vector2 mousePos = { GetMousePosition().x, GetMousePosition().y };
	DrawRectangleLinesEx(box, 2.0f, WHITE);	// Main body of input box
	if (CheckCollisionPointRec(mousePos, box )) {
		getInput(posX, posY);
	}
}
