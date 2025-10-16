#include "ys_labeling_stack.h"

// Grassfire Labeling
// 4연결성과 8연결성 구현
// stack사용

// VS2010 & opencv 2.4.5

void main()
{

	// Stack init.
	Stack *ys_Stack = (Stack *)malloc(sizeof(Stack));

	// Image input.
	IplImage *srcImage = cvLoadImage(INPUT_PATH "test001.png", CV_LOAD_IMAGE_GRAYSCALE);

	// Binary image
	IplImage *binaryImg = cvCreateImage(cvGetSize(srcImage), IPL_DEPTH_8U, CV_LOAD_IMAGE_GRAYSCALE);
	cvThreshold(srcImage, binaryImg, 125, 255, CV_THRESH_BINARY);

	// EquivalentTable
	IplImage *EquivalentTable = cvCreateImage(cvGetSize(srcImage), IPL_DEPTH_8U, CV_LOAD_IMAGE_GRAYSCALE);
	cvZero(EquivalentTable);

	// Output image init.
	IplImage *outColorImage = cvCreateImage(cvGetSize(srcImage), IPL_DEPTH_8U, 3);

	int labelNum = 0;

	initStack(ys_Stack);

	GrassFire(binaryImg, EquivalentTable, ys_Stack, &labelNum, FOUR_CONNECTIVITY);
	printf("%d", labelNum);
	Visualize(EquivalentTable, outColorImage);

	// Image ouput.
	cvSaveImage(OUTPUT_PATH "output001_10.png", outColorImage);

	// Memory free.
	freeStack(ys_Stack);
}

void GrassFire(IplImage *binaryImg, IplImage *EquivalentTable, Stack *ys_Stack, int *labelNumber, int Con_flag)
{

	for (int y = 0; y < binaryImg->height; y++)
	{
		for (int x = 0; x < binaryImg->width; x++)
		{

			// 바이너리 이미지의 포인트가 foreground이고 EquivalentTable(equivalent table)가 0일 경우
			if (binaryImg->imageData[y * binaryImg->widthStep + x] != 0 && EquivalentTable->imageData[y * EquivalentTable->widthStep + x] == 0)
			{
				*labelNumber += 3;	  // 레이블 증가
				Push(ys_Stack, x, y); // 해당 좌표를 스택에 푸쉬

				while (ys_Stack->count != 0) // 그 점부터 화끈하게 돌아보자 스택이 0될때 까지
				{
					// stack top의 label point를 받고 pop
					Point pt = Pop(ys_Stack);

					// label number를 EquivalentTable table에 저장
					EquivalentTable->imageData[pt.y * EquivalentTable->widthStep + pt.x] = *labelNumber;

					if (Con_flag == 0)
					{
						// 8-connectivity
						for (int p = pt.y - 1; p <= pt.y + 1; p++)
						{
							for (int q = pt.x - 1; q <= pt.x + 1; q++)
							{

								// 포인트 주변의 픽셀이 foreground이고 EquivalentTable(equivalent table)가 0일 경우 push
								if (binaryImg->imageData[p * binaryImg->widthStep + q] == -1 && EquivalentTable->imageData[p * binaryImg->widthStep + q] == 0)
									Push(ys_Stack, q, p);
								else
									continue;

								// 주변 해당 픽셀에 labeling
								EquivalentTable->imageData[p * EquivalentTable->widthStep + q] = *labelNumber;
							}
						}
					}
					else if (Con_flag == 1)
					{
						// 4-connectivity
						for (int p = pt.y - 1; p <= pt.y + 1; p++)
						{
							for (int q = pt.x - 1; q <= pt.x + 1; q++)
							{
								if ((p == pt.y - 1 && q == pt.x) || (p == pt.y && q == pt.x - 1) || (p == pt.y && q == pt.x) || (p == pt.y && q == pt.x + 1) || (p == pt.y + 1 && q == pt.x))
								{

									// 포인트 주변의 픽셀이 foreground이고 EquivalentTable(equivalent table)가 0일 경우 push
									if (binaryImg->imageData[p * binaryImg->widthStep + q] == -1 && EquivalentTable->imageData[p * binaryImg->widthStep + q] == 0)
										Push(ys_Stack, q, p);
									else
										continue;

									// 주변 해당 픽셀에 labeling
									EquivalentTable->imageData[p * EquivalentTable->widthStep + q] = *labelNumber;
								}
							}
						}
					}
				}
			}
			else
				continue;
		}
	}
}

void Visualize(IplImage *srcImg, IplImage *outColorImg)
{

	for (int y = 0; y < srcImg->height; y++)
	{
		for (int x = 0; x < srcImg->width; x++)
		{
			int label = srcImg->imageData[y * srcImg->widthStep + x];
			if (srcImg->imageData[y * srcImg->widthStep + x] == 0)
				cvSet2D(outColorImg, y, x, CV_RGB(200, 200, 200));
			else if (srcImg->imageData[y * srcImg->widthStep + x] > 0)
				cvSet2D(outColorImg, y, x, CV_RGB(label * 3, label * 10, label * 6));
		}
	}
}

void initStack(Stack *stack)
{
	stack->count = 0;
	stack->head = NULL;
}

void Push(Stack *stack, int x, int y)
{
	Node *newNodePtr = (Node *)malloc(sizeof(Node));

	newNodePtr->point.x = x; // 새로운 노드에 데이터 입력
	newNodePtr->point.y = y;

	newNodePtr->next = stack->head; // 새로운 노드 포인터에 이전에 head값을 넣어준다
	stack->head = newNodePtr;		// 현 stack의 head가 새로운 노드를 가르키도록

	stack->count++; // 횟수 증가
}

Point Pop(Stack *stack)
{
	if (stack->count > 0) // when data exist
	{
		Node *tempNode = stack->head;	  // init tmpNode for head
		stack->head = tempNode->next;	  // change head to the next node
		Point popPoint = tempNode->point; // pop
		free(tempNode);					  // delete
		stack->count--;					  // count--
		return popPoint;				  // return
	}
	else
	{
		printf("No data in stack\n");
	}
}

void freeStack(Stack *stack)
{
	while (stack->head != NULL)
		Pop(stack);
	free(stack);
}