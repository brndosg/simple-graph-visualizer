#ifndef GRAPH_H
#define GRAPH_H

typedef struct {
	float* X;
	float* Y;
} graphData;

graphData* inputGraphData(float* x, float* y, int sizeOfArray);
void freeGraph(graphData* g);
void drawCoordGraph(graphData* g, int sizeOfArray, float scale);
void drawSinusoidalGraph(int trigFunc, float amplitude, float frequency, float phaseShift, float verticalShift, int scaleX, int scaleY, float samplingRate);
void labelAxis(int scaleX, int scaleY, float amplitude);
#endif
