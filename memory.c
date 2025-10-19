#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "functions.h"
#include "commands.h"
#include "memory.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "functions.h"
#include "commands.h"
#include "memory.h"

rgb_pixel **allocate_rgb_mat(int height, int width)
{
	rgb_pixel **pix_map = (rgb_pixel **)calloc(height, sizeof(rgb_pixel *));
	if (!pix_map) {
		fprintf(stderr, "Memory allocation failed.\n");
		return NULL;
	}
	for (int i = 0; i < height; i++) {
		pix_map[i] = (rgb_pixel *)calloc(width, sizeof(rgb_pixel));
		if (!pix_map[i]) {
			fprintf(stderr, "Memory allocation failed.\n");
			free_rgb_mat(pix_map, height);
			return NULL;
		}
	}
	return pix_map;
}

void free_rgb_mat(rgb_pixel **matrix, int height)
{
	// Check if the matrix is already NULL
	if (!matrix)
		return;
	for (int i = 0; i < height; i++) {
		free(matrix[i]);
	}
	// Free the array of row pointers
	free(matrix);
}

int **allocate_grey_map(int height, int width)
{
	int **pix_map = (int **)malloc(height * sizeof(int *));
	if (!pix_map) {
		fprintf(stderr, "Memory allocation failed.\n");
		return NULL;
	}
	for (int i = 0; i < height; i++) {
		pix_map[i] = (int *)malloc(width * sizeof(int));
		if (!pix_map[i]) {
			fprintf(stderr, "Memory allocation failed.\n");
			free_grey_mat(pix_map, height);
			return NULL;
		}
	}
	return pix_map;
}

void free_grey_mat(int **matrix, int height)
{
	if (!matrix)
		return;
	for (int i = 0; i < height; i++) {
		free(matrix[i]);
	}
	free(matrix);
}

void free_image(image *img)
{
	if (!img) {
		return;
	}
	// Free RGB map if the image type is PPM
	if (img->type == PPM && img->rgb_map) {
		free_rgb_mat(img->rgb_map, img->height);
		img->rgb_map = NULL;
	}
	// Free grayscale map if the image type is PGM
	if (img->type == PGM && img->grey_map) {
		free_grey_mat(img->grey_map, img->height);
		img->grey_map = NULL;
	}
	// Free the image structure itself
	free(img);
}
