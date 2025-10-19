#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define max_val 256

typedef enum {
	LOAD,
	SELECT,
	SELECT_ALL,
	HISTOGRAM,
	EQUALIZE,
	ROTATE,
	CROP,
	APPLY,
	SAVE,
	EXIT
} action;

typedef enum {
	PPM, /*color*/
	PGM, /*greyscale*/
} image_type;

typedef struct pixel {
	int red;
	int green;
	int blue;
} rgb_pixel;

typedef struct selection {
	int x1, y1, x2, y2;
	int bool_select;
} selection_t;

typedef struct image {
	image_type type;
	char header[3]; /*Store P2 or P3*/
	int width;
	int height;
	selection_t selection;
	int max_value;
	int **grey_map;
	rgb_pixel **rgb_map;
} image;

action get_string_command(const char *str);

void print_image(const image *img);

void print_selection(const image *image);

int num_true(const char *str);

void load(image **image);

void select_command(image **image);

void apply_command(image **image);

void rotate_command(image **image);

void save_command(image **image);

#endif
