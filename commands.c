#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "functions.h"
#include "commands.h"
#include "memory.h"
#include "files.h"

void load_file(const char *filename, image **img)
{
	FILE *file = fopen(filename, "r");
	// Check if the file can be opened
	if (!file) {
		printf("Failed to load %s\n", filename);
		return;
	}

	char header[16];
	// Read the image header
	if (!fgets(header, 16, file)) {
		printf("Failed to load %s\n", filename);
		fclose(file);
		return;
	}

	*img = (image *)malloc(sizeof(image));
	if (!*img) {
		printf("Memory allocation failed.\n");
		fclose(file);
		return;
	}
	// Remove newline character from header if present
	if (header[strlen(header) - 1] == '\n') {
		header[strlen(header) - 1] = '\0';
	}

	strcpy((*img)->header, header);

	// Determine image type based on header and load data accordingly
	if (strncmp(header, "P3", 2) == 0) {
		(*img)->type = PPM;
		// Load ASCII PPM
		ascii_file(file, *img);
	} else if (strncmp(header, "P6", 2) == 0) {
		(*img)->type = PPM;
		// Load binary PPM
		binary_file(&file, *img, filename);
	} else if (strncmp(header, "P2", 2) == 0) {
		(*img)->type = PGM;
		// Load ASCII PGM
		ascii_file(file, *img);
	} else if (strncmp(header, "P5", 2) == 0) {
		(*img)->type = PGM;
		// Load binary PGM
		binary_file(&file, *img, filename);
	} else {
		printf("Unsupported image format: %s\n", header);
		*img = NULL;
	}

	// Initialize selection to the entire image
	(*img)->selection.x1 = 0;
	(*img)->selection.y1 = 0;
	(*img)->selection.x2 = (*img)->width;
	(*img)->selection.y2 = (*img)->height;
	(*img)->selection.bool_select = 1;
	fclose(file);
	// Select the entire image
	select_all(*img);
}

void save_image(image *img, const char *filename, int is_ascii)
{
	// Check if an image is loaded
	if (!img) {
		printf("No image loaded\n");
		return;
	}
	// Validate image dimensions
	if (img->width <= 0 || img->height <= 0) {
		printf("Invalid image dimensions.\n");
		return;
	}
	FILE *file = fopen(filename, "wt");
	if (!file) {
		perror("Failed to open file for saving\n");
		return;
	}
	// Write the image header
	if (img->type == PGM) {
		if (is_ascii) {
			fprintf(file, "P2\n");
		} else {
			fprintf(file, "P5\n");
		}
	} else {
		if (is_ascii) {
			fprintf(file, "P3\n");
		} else {
			fprintf(file, "P6\n");
		}
	}
	fprintf(file, "%d %d\n%d\n", img->width, img->height, img->max_value);
	if (is_ascii == 0) {
		fclose(file);
		file = fopen(filename, "ab");
		if (!file) {
			perror("Failed to open file for saving binary\n");
		}
	}
	if (is_ascii) {
		if (img->type == PPM) {
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++) {
					int red = img->rgb_map[i][j].red;
					int green = img->rgb_map[i][j].green;
					int blue = img->rgb_map[i][j].blue;
					fprintf(file, "%d %d %d ", red, green, blue);
				}
				fprintf(file, "\n");
			}
		} else if (img->type == PGM) {
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++) {
					fprintf(file, "%d ", img->grey_map[i][j]);
				}
				fprintf(file, "\n");
			}
		}
	} else {
		if (img->type == PPM) {
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++) {
					unsigned char r = img->rgb_map[i][j].red;
					unsigned char g = img->rgb_map[i][j].green;
					unsigned char b = img->rgb_map[i][j].blue;
					fwrite(&r, sizeof(r), 1, file);
					fwrite(&g, sizeof(g), 1, file);
					fwrite(&b, sizeof(b), 1, file);
				}
			}
		} else if (img->type == PGM) {
			for (int i = 0; i < img->height; i++) {
				for (int j = 0; j < img->width; j++) {
					unsigned char pxl = img->grey_map[i][j];
					fwrite(&pxl, sizeof(pxl), 1, file);
				}
			}
		}
	}
	fclose(file);
	printf("Saved %s\n", filename);
}

// Helper function to check if selection coordinates are invalid
int are_coordinates_invalid(int x1, int y1, int x2, int y2, int w, int h)
{
	return (x1 < 0 || y1 < 0 ||
			x2 > w || y2 > h ||
			x1 == x2 || y1 == y2);
}

// Function to select a portion of the image
void select_surface(image *img, int x1, int y1, int x2, int y2)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}

	// Normalize coordinates to ensure top-left and bottom-right order
	if (x1 > x2) {
		int temp = x1;
		x1 = x2;
		x2 = temp;
	}
	if (y1 > y2) {
		int temp = y1;
		y1 = y2;
		y2 = temp;
	}
	if (are_coordinates_invalid(x1, y1, x2, y2, img->width, img->height)) {
		printf("Invalid set of coordinates\n");
		return;
	}

	// Update the selection
	img->selection.x1 = x1;
	img->selection.y1 = y1;
	img->selection.x2 = x2;
	img->selection.y2 = y2;
	img->selection.bool_select = 1;

	printf("Selected %d %d %d %d\n", x1, y1, x2, y2);
}

void crop_image(image *img)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}

	// If no selection is active, select the entire image
	if (!img->selection.bool_select) {
		select_all(img);
	}

	// Adjust coordinates
	int x1 = img->selection.x1;
	int y1 = img->selection.y1;
	int x2 = img->selection.x2;
	int y2 = img->selection.y2;

	int new_width = x2 - x1;
	int new_height = y2 - y1;

	// Allocate new memory for the cropped data
	if (img->type == PPM) {
		rgb_pixel **new_rgb_map = allocate_rgb_mat(new_height, new_width);
		if (!new_rgb_map) {
			printf("Failed to allocate memory for cropped RGB data.\n");
			return;
		}
		for (int i = 0; i < new_height; i++) {
			for (int j = 0; j < new_width; j++) {
				new_rgb_map[i][j] = img->rgb_map[y1 + i][x1 + j];
			}
		}
		free_rgb_mat(img->rgb_map, img->height);
		img->rgb_map = new_rgb_map;
	} else if (img->type == PGM) {
		int **new_grey_map = allocate_grey_map(new_height, new_width);
		if (!new_grey_map) {
			printf("Failed to allocate memory for cropped grayscale data.\n");
			return;
		}
		for (int i = y1; i < y2; i++) {
			for (int j = x1; j < x2; j++) {
				new_grey_map[i - y1][j - x1] = img->grey_map[i][j];
			}
		}
		free_grey_mat(img->grey_map, img->height);
		img->grey_map = new_grey_map;
	}

	// Update metadata for the cropped image
	img->width = new_width;
	img->height = new_height;

	// Reset selection to the entire cropped image
	select_all(img);
	printf("Image cropped\n");
}

void select_full_image(image *img)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}
	img->selection.x1 = 0;
	img->selection.y1 = 0;
	img->selection.x2 = img->width;
	img->selection.y2 = img->height;
	img->selection.bool_select = 1;
	printf("Selected ALL\n");
}

void select_all(image *img)
{
	img->selection.x1 = 0;
	img->selection.y1 = 0;
	img->selection.x2 = img->width;
	img->selection.y2 = img->height;
}

void rotate_rgb_90(image *img)
{
	int new_height = img->width;
	int new_width = img->height;
	rgb_pixel **rotated = malloc(new_height * sizeof(*rotated));
	if (!rotated) {
		perror("Malloc failed\n");
		return;
	}
	for (int i = 0; i < new_height; ++i) {
		rotated[i] = malloc(new_width * sizeof(**rotated));
		if (!rotated[i]) {
			perror("Malloc failed\n");
			return;
		}
	}
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			rotated[j][img->height - 1 - i] = img->rgb_map[i][j];
		}
	}
	free_rgb_mat(img->rgb_map, img->height);
	img->width = new_width;
	img->height = new_height;
	img->selection.x2 = img->width;
	img->selection.y2 = img->height;
	img->rgb_map = rotated;
}

void rotate_rgb_180(image *img)
{
	rgb_pixel **rotated = malloc(img->height * sizeof(*rotated));
	if (!rotated) {
		perror("Malloc failed\n");
		return;
	}
	for (int i = 0; i < img->height; ++i) {
		rotated[i] = malloc(img->width * sizeof(**rotated));
		if (!rotated[i]) {
			perror("Malloc failed\n");
			return;
		}
	}
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			int new_i = img->height - 1 - i;
			int new_j = img->width - 1 - j;
			rotated[new_i][new_j] = img->rgb_map[i][j];
		}
	}
	free_rgb_mat(img->rgb_map, img->height);
	img->rgb_map = rotated;
}

void rotate_rgb_270(image *img)
{
	int new_height = img->width;
	int new_width = img->height;
	rgb_pixel **rotated = malloc(new_height * sizeof(*rotated));
	if (!rotated) {
		perror("Malloc failed\n");
		return;
	}
	for (int i = 0; i < new_height; ++i) {
		rotated[i] = malloc(new_width * sizeof(**rotated));
		if (!rotated[i]) {
			perror("Malloc failed\n");
			return;
		}
	}
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			rotated[img->width - 1 - j][i] = img->rgb_map[i][j];
		}
	}
	free_rgb_mat(img->rgb_map, img->height);
	img->width = new_width;
	img->height = new_height;
	img->selection.x2 = img->width;
	img->selection.y2 = img->height;
	img->rgb_map = rotated;
}

void rotate_grey_90(image *img)
{

	int **rotated = malloc(img->width * sizeof(*rotated));
	if (!rotated) {
		perror("Malloc failed\n");
		return;
	}
	for (int i = 0; i < img->width; ++i) {
		rotated[i] = malloc(img->height * sizeof(**rotated));
		if (!rotated[i]) {
			perror("Malloc failed\n");
			return;
		}
	}
	int new_width = img->height;
	int new_height = img->width;
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			rotated[j][img->height - 1 - i] = img->grey_map[i][j];
		}
	}
	free_grey_mat(img->grey_map, img->height);
	img->grey_map = rotated;
	img->height = new_height;
	img->width = new_width;
	img->selection.x2 = new_width;
	img->selection.y2 = new_height;
}

void rotate_grey_180(image *img)
{
	int **rotated = malloc(img->height * sizeof(*rotated));
	if (!rotated) {
		perror("Malloc failed\n");
		return;
	}
	for (int i = 0; i < img->height; ++i) {
		rotated[i] = malloc(img->width * sizeof(**rotated));
		if (!rotated[i]) {
			perror("Malloc failed\n");
			return;
		}
	}
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			int new_i = img->height - 1 - i;
			int new_j = img->width - 1 - j;
			rotated[new_i][new_j] = img->grey_map[i][j];
		}
	}
	free_grey_mat(img->grey_map, img->height);
	img->grey_map = rotated;
}

void rotate_grey_270(image *img)
{
	int **rotated = malloc(img->width * sizeof(*rotated));
	if (!rotated) {
		perror("Malloc failed\n");
		return;
	}
	for (int i = 0; i < img->width; ++i) {
		rotated[i] = malloc(img->height * sizeof(**rotated));
		if (!rotated[i]) {
			perror("Malloc failed\n");
			return;
		}
	}
	int new_width = img->height;
	int new_height = img->width;
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			rotated[img->width - 1 - j][i] = img->grey_map[i][j];
		}
	}
	free_grey_mat(img->grey_map, img->height);
	img->grey_map = rotated;
	img->height = new_height;
	img->width = new_width;
	img->selection.x2 = new_width;
	img->selection.y2 = new_height;
}

void rotate_entire_image(image *img, int angle)
{
	// Check if the image is a PPM (colored)
	if (img->type == PPM) {
		if (angle == 90 || angle == -270) {
			rotate_rgb_90(img);
		}
		if (angle == 180 || angle == -180) {
			rotate_rgb_180(img);
		}
		if (angle == 270 || angle == -90) {
			rotate_rgb_270(img);
		}
	} else if (img->type == PGM) { // Check if the image is a PGM (grayscale)
		if (angle == 90 || angle == -270) {
			rotate_grey_90(img);
		}
		if (angle == 180 || angle == -180) {
			rotate_grey_180(img);
		}
		if (angle == 270 || angle == -90) {
			rotate_grey_270(img);
		}
	}
	printf("Rotated %d\n", angle);
}

int is_entire_image_selected(int x1, int y1, int x2, int y2, int w, int h)
{
	return (x1 == 0 && y1 == 0 && x2 == w && y2 == h);
}

void check_image_and_angle(image *img, int angle)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}

	// Check angle
	int valid_angles[] = {90, 180, 270, 360, 0, -90, -180, -270, -360};
	int is_valid_angle = 0;
	for (int i = 0; i < 9; i++) {
		if (angle == valid_angles[i]) {
			is_valid_angle = 1;
			break;
		}
	}
	if (!is_valid_angle) {
		printf("Unsupported rotation angle\n");
		return;
	}
}

void rotate_selection_ppm(image *img, int angle, int size, int x1, int y1)
{
	// Allocate memory for rotated selection
	rgb_pixel **rotated = (rgb_pixel **)malloc(size * sizeof(rgb_pixel *));
	for (int i = 0; i < size; i++) {
		rotated[i] = (rgb_pixel *)malloc(size * sizeof(rgb_pixel));
	}

	// Perform rotation based on angle
	if (angle == 90 || angle == -270) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				rotated[j][size - i - 1] = img->rgb_map[y1 + i][x1 + j];
			}
		}
	} else if (angle == 180 || angle == -180) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				int new_i = size - i - 1;
				int new_j = size - j - 1;
				rotated[new_i][new_j] = img->rgb_map[y1 + i][x1 + j];
			}
		}
	} else if (angle == 270 || angle == -90) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				rotated[size - j - 1][i] = img->rgb_map[y1 + i][x1 + j];
			}
		}
	} else if (angle == 360 || angle == -360 || angle == 0) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				rotated[i][j] = img->rgb_map[y1 + i][x1 + j];
			}
		}
	}
	// Replace initial matrix with rotated
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			img->rgb_map[y1 + i][x1 + j] = rotated[i][j];
		}
		free(rotated[i]);
	}
	free(rotated);
}

void rotate_selection_pgm(image *img, int angle, int size, int x1, int y1)
{
	// Allocate memory for rotated selection
	int **rotated = (int **)malloc(size * sizeof(int *));
	for (int i = 0; i < size; i++) {
		rotated[i] = (int *)malloc(size * sizeof(int));
	}

	// Perform rotation based on angle
	if (angle == 90 || angle == -270) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				rotated[j][size - i - 1] = img->grey_map[y1 + i][x1 + j];
			}
		}
	} else if (angle == 180 || angle == -180) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				int new_i = size - i - 1;
				int new_j = size - j - 1;
				rotated[new_i][new_j] = img->grey_map[y1 + i][x1 + j];
			}
		}
	} else if (angle == 270 || angle == -90) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				rotated[size - j - 1][i] = img->grey_map[y1 + i][x1 + j];
			}
		}
	} else if (angle == 360 || angle == -360 || angle == 0) {
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				rotated[i][j] = img->grey_map[y1 + i][x1 + j];
			}
		}
	}

	// Replace initial matrix with rotated
	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			img->grey_map[y1 + i][x1 + j] = rotated[i][j];
		}
		free(rotated[i]);
	}
	free(rotated);
}

int is_square_selection(const image *img)
{
	int width = img->selection.x2 - img->selection.x1;
	int height = img->selection.y2 - img->selection.y1;

	return width == height &&
			img->selection.x1 == 0 &&
			img->selection.y1 == 0 &&
			img->selection.x2 == img->width &&
			img->selection.y2 == img->height;
}

void rotate_image(image *img, int angle)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}

	// Check angle
	int valid_angles[] = {90, 180, 270, 360, 0, -90, -180, -270, -360};
	int is_valid_angle = 0;
	for (int i = 0; i < 9; i++) {
		if (angle == valid_angles[i]) {
			is_valid_angle = 1;
			break;
		}
	}
	if (!is_valid_angle) {
		printf("Unsupported rotation angle\n");
		return;
	}
	// Calculate selection dimensions
	int x1 = img->selection.x1;
	int y1 = img->selection.y1;
	int x2 = img->selection.x2;
	int y2 = img->selection.y2;

	int width = x2 - x1;
	int height = y2 - y1;

	if (width != height &&
		(img->selection.x1 != 0 ||
		img->selection.y1 != 0 ||
		img->selection.x2 != img->width ||
		img->selection.y2 != img->height)) {
		printf("The selection must be square.\n");
		return;
	}

	if (angle == -360 || angle == 360 || angle == 0) {
		printf("Rotated %d\n", angle);
		return;
	}
	// If the entire image is selected, rotate the whole image
	if (is_entire_image_selected(img->selection.x1, img->selection.y1,
								 img->selection.x2, img->selection.y2,
								 img->width, img->height)) {
		rotate_entire_image(img, angle);
		return;
	}
	// Use the width of the selection as the size for rotation (width == height)
	int size = width;

	// Rotate the selection based on the image type (PPM or PGM)
	if (img->type == PPM) {
		rotate_selection_ppm(img, angle, size, x1, y1);
	} else if (img->type == PGM) {
		rotate_selection_pgm(img, angle, size, x1, y1);
	}
	printf("Rotated %d\n", angle);
}

void clamp(float *x)
{
	if (*x < 0)
		*x = 0;
	if (*x > 255)
		*x = 255;
}

void clamp3(float *x, float *y, float *z)
{
	clamp(x);
	clamp(y);
	clamp(z);
}

void apply_3x3(image *img, int i, int j, float *red,
			   float *green, float *blue, float kernel[3][3])
{
	for (int i1 = 0; i1 < 3; ++i1) {
		for (int j1 = 0; j1 < 3; ++j1) {
			int r = img->rgb_map[i - 1 + i1][j - 1 + j1].red;
			int g = img->rgb_map[i - 1 + i1][j - 1 + j1].green;
			int b = img->rgb_map[i - 1 + i1][j - 1 + j1].blue;
			*red += (kernel[i1][j1] * (float)r);
			*green += (kernel[i1][j1] * (float)g);
			*blue += (kernel[i1][j1] * (float)b);
		}
	}
}

void apply_param(image *img, const char *param)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}
	if (img->type == PGM) {
		printf("Easy, Charlie Chaplin\n");
		return;
	}
	if (img->type != PPM) {
		printf("APPLY parameter invalid\n");
		return;
	}
	// Define the filter matrices for EDGE, SHARPEN, BLUR, and GAUSSIAN_BLUR
	float EDGE[3][3] = {{-1, -1, -1}, { -1,  8, -1}, { -1, -1, -1}};
	float SHARPEN[3][3] = {{ 0, -1,  0}, { -1,  5, -1}, {  0, -1,  0}};
	float BLUR[3][3] = {{(float)1 / 9, (float)1 / 9, (float)1 / 9},
						{(float)1 / 9, (float)1 / 9, (float)1 / 9},
						{(float)1 / 9, (float)1 / 9, (float)1 / 9}};
	float GAUSSIAN_BLUR[3][3] = {{(float)1 / 16, (float)2 / 16, (float)1 / 16},
								{(float)2 / 16, (float)4 / 16, (float)2 / 16},
								{ (float)1 / 16, (float)2 / 16, (float)1 / 16}};
	selection_t sel = img->selection;
	rgb_pixel **filtered = allocate_rgb_mat(sel.y2 - sel.y1,
											sel.x2 - sel.x1);
	for (int i = sel.y1; i < sel.y2; ++i) {
		for (int j = sel.x1; j < sel.x2; ++j) {
			if (i - 1 < 0 || i + 1 >= img->height ||
				j - 1 < 0 || j + 1 >= img->width) {
				filtered[i - sel.y1][j - sel.x1].red = img->rgb_map[i][j].red;
				filtered[i - sel.y1][j - sel.x1].green =
				img->rgb_map[i][j].green;
				filtered[i - sel.y1][j - sel.x1].blue = img->rgb_map[i][j].blue;
			} else {
				if (strcmp(param, "EDGE") == 0) {
					float sum_red = 0, sum_green = 0, sum_blue = 0;
					apply_3x3(img, i, j, &sum_red, &sum_green, &sum_blue, EDGE);
					clamp3(&sum_red, &sum_blue, &sum_green);
					filtered[i - sel.y1][j - sel.x1].red = sum_red;
					filtered[i - sel.y1][j - sel.x1].green = sum_green;
					filtered[i - sel.y1][j - sel.x1].blue = sum_blue;
				} else if (strcmp(param, "SHARPEN") == 0) {
					float sum_red = 0, sum_green = 0, sum_blue = 0;
					apply_3x3(img, i, j, &sum_red, &sum_green, &sum_blue,
							  SHARPEN);
					clamp3(&sum_red, &sum_blue, &sum_green);
					filtered[i - sel.y1][j - sel.x1].red = (int)sum_red;
					filtered[i - sel.y1][j - sel.x1].green = (int)sum_green;
					filtered[i - sel.y1][j - sel.x1].blue = (int)sum_blue;
				} else if (strcmp(param, "BLUR") == 0) {
					float sum_red = 0, sum_green = 0, sum_blue = 0;
					apply_3x3(img, i, j, &sum_red, &sum_green, &sum_blue, BLUR);
					clamp3(&sum_red, &sum_blue, &sum_green);
					filtered[i - sel.y1][j - sel.x1].red = (int)sum_red;
					filtered[i - sel.y1][j - sel.x1].green = (int)sum_green;
					filtered[i - sel.y1][j - sel.x1].blue = (int)sum_blue;
				} else if (strcmp(param, "GAUSSIAN_BLUR") == 0) {
					float sum_red = 0, sum_green = 0, sum_blue = 0;
					apply_3x3(img, i, j, &sum_red, &sum_green, &sum_blue,
							  GAUSSIAN_BLUR);
					clamp3(&sum_red, &sum_blue, &sum_green);
					filtered[i - sel.y1][j - sel.x1].red = sum_red;
					filtered[i - sel.y1][j - sel.x1].green = sum_green;
					filtered[i - sel.y1][j - sel.x1].blue = sum_blue;
				}
			}
		}
	}
	// Update the image with the filtered values
	for (int i = sel.y1; i < sel.y2; ++i) {
		for (int j = sel.x1; j < sel.x2; ++j) {
			img->rgb_map[i][j].red = filtered[i - sel.y1][j - sel.x1].red;
			img->rgb_map[i][j].green = filtered[i - sel.y1][j - sel.x1].green;
			img->rgb_map[i][j].blue = filtered[i - sel.y1][j - sel.x1].blue;
		}
	}
	// Free the memory used by the filtered image matrix
	free_rgb_mat(filtered, sel.y2 - sel.y1);
	printf("APPLY %s done\n", param);
}

int sum_h(int h[256], int end)
{
	int sum = 0;
	for (int i = 0; i <= end; ++i) {
		sum += h[i];
	}
	return sum;
}

void equalize(image *img)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}
	// Ensure the image is not a PPM (color image)
	if (img->type == PPM) {
		printf("Black and white image needed\n");
		return;
	}
	int h[256];
	// Initialize histogram
	for (int i = 0; i < 256; ++i) {
		h[i] = 0;
	}
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			h[img->grey_map[i][j]]++;
		}
	}

	float area = img->height * img->width;

	// Apply the equalization formula to adjust pixel values
	for (int i = 0; i < img->height; ++i) {
		for (int j = 0; j < img->width; ++j) {
			float sum = sum_h(h, img->grey_map[i][j]);
			float new_p = 255 * (sum / area);
			img->grey_map[i][j] = (int)new_p;
		}
	}

	printf("Equalize done\n");
}

void histogram(image *img, int x, int y)
{
	if (!img) {
		printf("No image loaded\n");
		return;
	}

	if (img->type == PPM) {
		printf("Black and white image needed\n");
		return;
	}

	int h[256];
	for (int i = 0; i < 256; ++i) {
		h[i] = 0;
	}
	for (int i = img->selection.y1; i < img->selection.y2; ++i) {
		for (int j = img->selection.x1; j < img->selection.x2; ++j) {
			h[img->grey_map[i][j]]++;
		}
	}

	int size = y;
	int freq_range[size];
	for (int i = 0; i < size; ++i) {
		freq_range[i] = 0;
	}

	int max_f = 0;
	// Distribute the frequency of values into frequency ranges
	for (int i = 0; i < 256; ++i) {
		freq_range[i / (256 / size)] += h[i];
	}
	// Find the maximum frequency to scale the histogram
	for (int i = 0; i < size; i++) {
		if (max_f < freq_range[i]) {
			max_f = freq_range[i];
		}
	}
	// Print the histogram bars
	for (int i = 0; i < size; ++i) {
		int stars = (int)((float)(((float)freq_range[i] / max_f) * x));
		printf("%d\t|\t", stars);
		for (int t = 0; t < stars; ++t) {
			printf("*");
		}
		printf("\n");
	}
}
