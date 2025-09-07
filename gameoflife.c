/************************************************************************
**
** NAME:        gameoflife.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Justin Yokota - Starter Code
**				YOUR NAME HERE
**
**
** DATE:        2020-08-23
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include "imageloader.h"


//Determines what color the cell at the given row/col should be. This function allocates space for a new Color.
//Note that you will need to read the eight neighbors of the cell in question. The grid "wraps", so we treat the top row as adjacent to the bottom row
//and the left column as adjacent to the right column.
Color *evaluateOneCell(Image *image, int row, int col, uint32_t rule)
{
	//YOUR CODE HERE
	int max_row = (int)image->rows;
	int max_col = (int)image->cols;

	Color *c = malloc(sizeof(Color));
	if (!c) return NULL;

	// 原始像素值
	const Color pixel = image->image[row][col];

}

//The main body of Life; given an image and a rule, computes one iteration of the Game of Life.
//You should be able to copy most of this from steganography.c
Image *life(Image *image, uint32_t rule)
{
	//YOUR CODE HERE
	// 为 Image *result 分配内存
	Image *result = malloc(sizeof(Image));
	if (!result) {
		return NULL;
	}

	// 设置 result 的 cols 和 rows 字段
	result->cols = image->cols;
	result->rows = image->rows;

	// 为 result->image 指针分配内存
	result->image = calloc(result->rows, sizeof(Color *));
	if (!result->image) {
		freeImage(result);
		return NULL;
	};

	for (int r = 0; r < result->rows; r++) {
		// 为每行分配内存，用于储存 Color 数据
		result->image[r] = malloc(result->cols * sizeof(Color));
		if (!result->image[r]) {
			freeImage(result);
			return NULL;
		}
		for (int c = 0; c < result->cols; c++) {
			// 分析每列像素，得出黑或白像素点
			Color *pixel = evaluateOneCell(image, r, c, rule);
			if (!pixel) {
				freeImage(result);
				return NULL;
			}
			// result 复制像素点
			result->image[r][c] = *pixel;
			// 释放内存
			free(pixel);
		}
	}
	return result;
}

void processCLI(int argc, char **argv, char **filename, uint32_t *rule)
{
	if (argc != 3) {
		printf("usage: %s filename rule\n",argv[0]);
		printf("filename is an ASCII PPM file (type P3) with maximum value 255.\n");
		printf("rule is a hex number beginning with 0x; Life is 0x1808.\n");
		exit(-1);
	}
	*filename = argv[1];
	*rule = (uint32_t)strtol(argv[2], NULL, 0);
}

/*
Loads a .ppm from a file, computes the next iteration of the game of life, then prints to stdout the new image.

argc stores the number of arguments.
argv stores a list of arguments. Here is the expected input:
argv[0] will store the name of the program (this happens automatically).
argv[1] should contain a filename, containing a .ppm.
argv[2] should contain a hexadecimal number (such as 0x1808). Note that this will be a string.
You may find the function strtol useful for this conversion.
If the input is not correct, a malloc fails, or any other error occurs, you should exit with code -1.
Otherwise, you should return from main with code 0.
Make sure to free all memory before returning!

You may find it useful to copy the code from steganography.c, to start.
*/
int main(int argc, char **argv)
{
	//YOUR CODE HERE
	Image *image;
	char *filename;
	uint32_t rule;
	processCLI(argc,argv,&filename, &rule);
	image = readData(filename);
	if (!image) {
		return -1;
	}
	Image *result = life(image, rule);
	freeImage(image);
	if (!result) {
		return -1;
	}
	writeData(result);
	freeImage(result);
	return 0;
}
