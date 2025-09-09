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

// 返回像素 p 在内存中第 n 位下标的 bit 数据
int get_bit(Color *p, size_t n) {
	// 创建 uint8_t 精度的指针
	uint8_t *fields = (uint8_t *)p;
	// 获取当前 bit 下标 n 对应的字段位置的数据 field
	uint8_t field = fields[n / 8];
	// 求 p 第 n 位的 bit 数据，也就是 field 的第 bit_index 位的 bit
	size_t bit_index = 7 - (n % 8);
	int bit = (field >> bit_index) & 1;
	return bit;
}

// 将像素 p 在内存中第 n 位下标的 bit 数据修改为 v
void set_bit(Color *p, size_t n, size_t v) {

	// 定位当前指向的 R G B 通道字段 field
	uint8_t *fields = (uint8_t *)p;
	uint8_t *field = &fields[n / 8];

	// 计算 p 第 n 位 bit 数值在 field 中的位数 bit_index
	size_t bit_index = 7 - (n % 8);

	// 将 field 的第 bit_index 位清零
	*field &= ~(1 << bit_index);

	// 将第 field 第 bit_index 位内存修改为 v
	*field |= (v << bit_index);
}


//Determines what color the cell at the given row/col should be. This function allocates space for a new Color.
//Note that you will need to read the eight neighbors of the cell in question. The grid "wraps", so we treat the top row as adjacent to the bottom row
//and the left column as adjacent to the right column.
Color *evaluateOneCell(Image *image, int row, int col, uint32_t rule)
{
	//YOUR CODE HERE

	// 获取 image 的最大行与最大列信息
	int max_row = (int)image->rows;
	int max_col = (int)image->cols;

	// 为新像素点 pixel 数据分配内存
	Color *pixel = malloc(sizeof(Color));
	if (!pixel) return NULL;

	// pixel 先复制原始像素数据
	*pixel = image->image[row][col];

	// 获取 pixel 周围的 8 个邻居像素 Color 数据
	Color neighbors[8];
	int k = 0;
	for (int dr = -1; dr < 2; dr++) {
		for (int dc = -1; dc < 2; dc++) {
			if (dr == 0 && dc == 0) {
				continue;
			}
			int neighbor_r = ((row + dr) % max_row + max_row) % max_row;
			int neighbor_c = ((col + dc) % max_col + max_col) % max_col;
			neighbors[k++] = image->image[neighbor_r][neighbor_c];
		}
	}

	// 遍历每一位 bit
	size_t total_bits = sizeof(Color) * 8;
	for (size_t i = 0; i < total_bits; i++) {
		// 如果 pixel 的第 i 位 bit 不为 0，使用 rule 的后 9 位
		uint32_t cur_rule = rule;
		if (get_bit(pixel, i)) {
			cur_rule >>= 9;
		}

		// 统计 8 个邻居的第 i 位 bit 的存活情况（0->死亡 1->存活）
		size_t live_count = 0;
		for (size_t j = 0; j < 8; j++) {
			if (get_bit(&neighbors[j], i)) {
				live_count++;
			}
		}
		// 将 rule 右移 live_count 位，根据结果决定把 pixel 的第 n bit 修改为 0 或 1
		size_t is_survive = (cur_rule >> live_count) & 1;
		set_bit(pixel, i, is_survive);
	}
	return pixel;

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
			// 传入每个像素点数据，计算得到新的像素点数据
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
	// 偷懒省略了大部分合法性检测，比如 filename 是否存在，rule 是否合法等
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
	char *filename;
	uint32_t rule;
	processCLI(argc,argv,&filename, &rule);
	// 读取原图像 image
	Image *image = readData(filename);
	if (!image) {
		return -1;
	}
	// 进行计算得到新图像 result
	Image *result = life(image, rule);

	// 释放 imge 内存
	freeImage(image);
	if (!result) {
		return -1;
	}

	// 输出新图像 result
	writeData(result);
	freeImage(result);
	return 0;
}
