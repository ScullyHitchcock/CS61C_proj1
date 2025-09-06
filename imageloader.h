#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

typedef struct Color 
{
	uint8_t R;
	uint8_t G;
	uint8_t B;
} Color;
typedef struct Image
{
	// image 是一个指向另一个指针 x 的嵌套指针，x 为指向 Color 结构的指针
	// 把 x 理解成一个 Color 数组（因为数组在构建时会退化成指针），那么这时 x 就指向这个数组的开头 Color 元素
	// 然后继续把 image 也理解为一个指针数组（元素为 Color * 指针，也就是 x）
	// 所以从拓扑结构上看，image 等价于一个二维数组，其中第一维（每一行）储存 x 数组，第二维（每列，x 数组内）储存 Color 元素
	Color **image;
	uint32_t rows;
	uint32_t cols;
} Image;

//Loads an image from a ppm file, and converts to an Image object
extern Image *readData(char *filename);

//Writes an image to stdout
extern void writeData(Image *image);

//Frees an image and all its associated data
extern void freeImage(Image *image);
