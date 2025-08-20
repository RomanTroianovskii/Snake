#pragma once
#include<stdio.h>
#include<malloc.h>
#define _CRT_SECURE_NO_WARNINGS

#define SIZE_CUBE 8
typedef struct Point {
	int x, y;
} Point;

typedef struct {
	unsigned short direction;
	Point position;
} SnakeCube;

typedef struct {
	int x_max, y_max;
} ScreenSize;

typedef struct {
	unsigned short newDirection;
	Point position;
} UpdatePoint;

typedef struct {
	int continueGame;
	int snackEated;
} UpdateCubeReturn;

UpdateCubeReturn UpdateCube(SnakeCube* cube, ScreenSize size, UpdatePoint updatePoints[], int isLast, int* sizeUpdatePoints, Point snack)
{
	UpdateCubeReturn result;
	result.continueGame = 1;
	result.snackEated = 0;

	for (size_t i = 0; i < *sizeUpdatePoints; i++)
	{
		UpdatePoint current = updatePoints[i];
		if (current.position.x == cube->position.x && current.position.y == cube->position.y)
		{
			cube->direction = current.newDirection;
			if (isLast)
			{
				for (size_t j = 0; j < *sizeUpdatePoints - 1; j++)
				{
					updatePoints[j] = updatePoints[j + 1];
				}

				sizeUpdatePoints--;
			}
		}
	}

	switch (cube->direction)
	{
	case 1:
		cube->position.y -= 1;
		break;
	case 2:
		cube->position.x += 1;
		break;
	case 3:
		cube->position.y += 1;
		break;
	case 4:
		cube->position.x -= 1;
		break;
	default:
		break;
	}

	if (cube->position.x < 0 || cube->position.y < 0 || cube->position.x * SIZE_CUBE > size.x_max || cube->position.y * SIZE_CUBE > size.y_max)
	{
		result.continueGame = 0;
	}

	if (snack.x == cube->position.x && snack.y == cube->position.y)
	{
		result.snackEated = 1;
	}

	return result;
}

void DrawCube(HDC hdc, int x, int y, COLORREF color)
{
	for (size_t i = 0; i < SIZE_CUBE; i++)
	{
		for (size_t j = 0; j < SIZE_CUBE; j++)
		{
			SetPixel(hdc, SIZE_CUBE * x + i, SIZE_CUBE * y + j, color);
		}
	}
}