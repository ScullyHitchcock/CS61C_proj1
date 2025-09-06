/************************************************************************
**
** NAME:        imageloader.c
**
** DESCRIPTION: CS61C Fall 2020 Project 1
**
** AUTHOR:      Dan Garcia  -  University of California at Berkeley
**              Copyright (C) Dan Garcia, 2020. All rights reserved.
**              Justin Yokota - Starter Code
**				YOUR NAME HERE
**
**
** DATE:        2020-08-15
**
**************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include "imageloader.h"

//Opens a .ppm P3 image file, and constructs an Image object. 
//You may find the function fscanf useful.
//Make sure that you close the file with fclose before returning.
Image *readData(char *filename) 
{
	//YOUR CODE HERE

	// 打开文件
	FILE *file = fopen(filename, "r");
	if (!file) {
		return NULL;
	}

	// 将文件内容转换成 Image 结构
	// 格式
	char format[3];
	// 图片宽度、高度、最大色彩值
	unsigned int width, height, max_value;
	// 扫描并获取这四个 header 信息
	int headers = fscanf(file, "%s %u %u %u", format, &width, &height, &max_value);
	if (headers != 4) {
		fclose(file);
		return NULL;
	}

	Image *img = malloc(sizeof(Image));
	if (!img) {
		freeImage(img);
		fclose(file);
		return NULL;
	}
	// img->image 为一个长度为 height 的数组，储存的元素类型为 Color * 指针
	img->cols = width;
	img->rows = height;
	img->image = calloc(height, sizeof(Color *));
	if (!img->image) {
		freeImage(img);
		fclose(file);
		return NULL;
	}

	// 从左到右从上到下扫描 file
	for (size_t h = 0; h < height; h++) {
		// 扫描第 h 行时，分配一块内存用于储存该行的 Color 结构数据，用 image[h] 指向它
		img->image[h] = malloc(width * sizeof(Color));
		if (!img->image[h]) {
			freeImage(img);
			fclose(file);
			return NULL;
		}
		for (size_t w = 0; w < width; w++) {
			// 获取每个像素点的 r g b 值
			int r, g, b;
			int n_values = fscanf(file, "%d %d %d", &r, &g, &b);
			if (n_values != 3) {
				freeImage(img);
				fclose(file);
				return NULL;
			}
			// 储存在 img->image[h] 中
			img->image[h][w].R = r;
			img->image[h][w].G = g;
			img->image[h][w].B = b;
		}
	}

	// 关闭文件
	fclose(file);

	return img;
}

//Given an image, prints to stdout (e.g. with printf) a .ppm P3 file with the image's data.
void writeData(Image *image)
{
	//YOUR CODE HERE
	unsigned int rows = image->rows;
	unsigned int cols = image->cols;

	// 打印 headers
	printf("P3\n%u %u\n255\n", cols, rows);

	// 打印像素
	for (size_t h = 0; h < rows; h++) {
		for (size_t w = 0; w < cols; w++) {
			Color pixel = image->image[h][w];
			printf("%3u %3u %3u%s", pixel.R, pixel.G, pixel.B, w + 1 < cols ? "   " : "\n");
		}
	}
}

//Frees an image
void freeImage(Image *image)
{
	//YOUR CODE HERE
	if (image) {
		if (image->image) {
			for (size_t h = 0; h < image->rows; h++) {
				if (image->image[h]) {
					free(image->image[h]);
				}
			}
			free(image->image);
		}
		free(image);
	}
}