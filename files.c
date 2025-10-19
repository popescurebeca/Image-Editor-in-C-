#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "functions.h"
#include "memory.h"
#include "files.h"

void ascii_file(FILE *file, image *img)
{
	// Ensure the file and image are valid
	if (!file || !img)
		return;
	// Read image dimensions and maximum pixel value
	fscanf(file, "%d %d\n", &img->width, &img->height);
	fscanf(file, "%d\n", &img->max_value);

	// Handle PPM (color image) format
	if (img->type == PPM) {
		// Allocate memory for RGB image
		img->rgb_map = allocate_rgb_mat(img->height, img->width);
		for (int i = 0; i < img->height; i++) {
			for (int j = 0; j < img->width; j++) {
				// Read RGB values for each pixel
				fscanf(file, "%d", &img->rgb_map[i][j].red);
				fscanf(file, "%d", &img->rgb_map[i][j].green);
				fscanf(file, "%d", &img->rgb_map[i][j].blue);
			}
		}
	} else if (img->type == PGM) {
		// Allocate memory for grayscale image
		img->grey_map = allocate_grey_map(img->height, img->width);
		for (int i = 0; i < img->height; i++) {
			for (int j = 0; j < img->width; j++) {
				// Read grayscale value for each pixel
				fscanf(file, "%d", &img->grey_map[i][j]);
			}
		}
	}
}

void binary_file(FILE **file, image *img, const char *name)
{
	// Ensure the file and image are valid
	if (!*file || !img)
		return;
	// Read image dimensions and maximum pixel value
	fscanf(*file, "%d %d\n", &img->width, &img->height);
	fscanf(*file, "%d\n", &img->max_value);

	// Get the current position in the file (start of pixel data)
	int pos = ftell(*file);
	fclose(*file);
	*file = fopen(name, "rb");
	fseek(*file, pos, SEEK_SET);

	// Handle PPM (color image) format
	if (img->type == PPM) {
		img->rgb_map = allocate_rgb_mat(img->height, img->width);
		for (int i = 0; i < img->height; i++) {
			for (int j = 0; j < img->width; j++) {
				unsigned char r, g, b;
				fread(&r, sizeof(r), 1, *file);
				fread(&g, sizeof(g), 1, *file);
				fread(&b, sizeof(b), 1, *file);
				img->rgb_map[i][j].red = r;
				img->rgb_map[i][j].green = g;
				img->rgb_map[i][j].blue = b;
			}
		}
	} else if (img->type == PGM) {
		// Handle PGM (grayscale image) format
		img->grey_map = allocate_grey_map(img->height, img->width);
		for (int i = 0; i < img->height; i++) {
			for (int j = 0; j < img->width; j++) {
				unsigned char pxl;
				fread(&pxl, sizeof(pxl), 1, *file);
				img->grey_map[i][j] = pxl;
			}
		}
	}
}
