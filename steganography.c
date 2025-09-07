/************************************************************************
**
** NAME:        steganography.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Dan Garcia  -  University of California at Berkeley
**              Copyright (C) Dan Garcia, 2020. All rights reserved.
**				Justin Yokota - Starter Code
**				YOUR NAME HERE
**
** DATE:        2020-08-23
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include "imageloader.h"

//Determines what color the cell at the given row/col should be. This should not affect Image, and should allocate space for a new Color.
Color *evaluateOnePixel(Image *image, int row, int col)
{
	//YOUR CODE HERE
	Color *c = malloc(sizeof(Color));
	if (!c) return NULL;
	Color pixel = image->image[row][col];
	uint8_t value = (pixel.B & 1 ? 255 : 0);
	c->R = value;
	c->G = value;
	c->B = value;
	return c;
}

//Given an image, creates a new image extracting the LSB of the B channel.
Image *steganography(Image *image)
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
			Color *pixel = evaluateOnePixel(image, r, c);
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

void processCLI(int argc, char **argv, char **filename)
{
	if (argc != 2) {
		printf("usage: %s filename\n",argv[0]);
		printf("filename is an ASCII PPM file (type P3) with maximum value 255.\n");
		exit(-1);
	}
	*filename = argv[1];
}

/*
Loads a file of ppm P3 format from a file, and prints to stdout (e.g. with printf) a new image, 
where each pixel is black if the LSB of the B channel is 0, 
and white if the LSB of the B channel is 1.

argc stores the number of arguments.
argv stores a list of arguments. Here is the expected input:
argv[0] will store the name of the program (this happens automatically).
argv[1] should contain a filename, containing a file of ppm P3 format (not necessarily with .ppm file extension).
If the input is not correct, a malloc fails, or any other error occurs, you should exit with code -1.
Otherwise, you should return from main with code 0.
Make sure to free all memory before returning!
*/
int main(int argc, char **argv)
{
	//YOUR CODE HERE
	Image *image;
	char *filename;
	processCLI(argc,argv,&filename);
	image = readData(filename);
	if (!image) {
		return -1;
	}
	Image *result = steganography(image);
	freeImage(image);
	if (!result) {
		return -1;
	}
	writeData(result);
	freeImage(result);
	return 0;
}
