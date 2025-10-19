#ifndef MEMORY_H
#define MEMORY_H

rgb_pixel **allocate_rgb_mat(int height, int width);

void free_rgb_mat(rgb_pixel **matrix, int height);

int **allocate_grey_map(int height, int width);

void free_grey_mat(int **matrix, int height);

void free_image(image *img);

#endif
