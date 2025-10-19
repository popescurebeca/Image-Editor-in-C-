#ifndef COMMANDS_H
#define COMMANDS_H

#define BYTE 1

void load_file(const char *filename, image **image);

void save_image(image *img, const char *filename, int is_ascii);

void select_surface(image *image, int x1, int y1, int x2, int y2);

void  crop_image(image *image);

void select_full_image(image *img);

void select_all(image *img);

void check_image_and_angle(image *img, int angle);

void rotate_image(image *img, int angle);

void rotate_selection_ppm(image *img, int angle, int size, int x1, int y1);

void rotate_selection_pgm(image *img, int angle, int size, int x1, int y1);

// Rotation cases
void rotate_rgb_90(image *img);
void rotate_rgb_180(image *img);
void rotate_rgb_270(image *img);
void rotate_grey_90(image *img);
void rotate_grey_180(image *img);
void rotate_grey_270(image *img);

void apply_param(image *img, const char *param);

void apply_kernel(rgb_pixel **rgb_map,
				  rgb_pixel **filtered, int start_y, int start_x,
				  int height, int width, float kernel[3][3]);

void equalize(image *img);

void histogram(image *img, int x, int y);

int are_coordinates_invalid(int x1, int y1, int x2, int y2, int w, int h);

int is_square_selection(const image *img);

int is_entire_image_selected(int x1, int y1, int x2, int y2, int w, int h);

#endif
