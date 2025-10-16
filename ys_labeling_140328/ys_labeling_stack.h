#ifndef YS_LEBELING_STACK_H
#define YS_LEBELING_STACK_H

#include <stdio.h>

#include "cv.h"
#include "highgui.h"

#define INPUT_PATH	"../testset/"
#define OUTPUT_PATH	"../output/"

#define EIGHT_CONNECTIVITY	0
#define FOUR_CONNECTIVITY	1

//Stack

typedef struct Point{
	int x;
	int y;
}Point;

typedef struct Node{
	struct Point point;
	struct Node* next;
}Node;

typedef struct Stack{	//head와 data갯수를 나타내는 구조체
	int count;
	Node* head;
}Stack;

void initStack( Stack* stack );
void Push( Stack* stack, int x, int y );
Point Pop( Stack* stack );
void freeStack( Stack* stack );

void GrassFire( IplImage* binaryImg, IplImage* EquivalentTable, Stack* ys_Stack, int *LabelNubmer, int Con_flag );
void Visualize( IplImage* srcImg, IplImage* outColorImg );

#endif