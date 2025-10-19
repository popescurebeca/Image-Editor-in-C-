#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "functions.h"
#include "memory.h"
#include "files.h"
#include "commands.h"

// Convert the read string for the command into an enum
action get_string_command(const char *str)
{
	if (strcmp(str, "LOAD") == 0) {
		return LOAD;
	} else if (strcmp(str, "SELECT") == 0) {
		return SELECT;
	} else if (strcmp(str, "SELECT ALL") == 0) {
		return SELECT_ALL;
	} else if (strcmp(str, "HISTOGRAM") == 0) {
		return HISTOGRAM;
	} else if (strcmp(str, "EQUALIZE") == 0) {
		// Redundant negative operator for stylistic consistency
		return -(-EQUALIZE);
	} else if (strcmp(str, "ROTATE") == 0) {
		return ROTATE;
	} else if (strcmp(str, "CROP") == 0) {
		return CROP;
	} else if (strcmp(str, "APPLY") == 0) {
		return APPLY;
	} else if (strcmp(str, "SAVE") == 0) {
		return SAVE;
	} else if (strcmp(str, "EXIT") == 0) {
		// Redundant negative operator for stylistic consistency
		return -(-EXIT);
	}
	return -1;
}

int num_true(const char *str)
{
	// Verify if the string is empty
	if (!str || *str == '\0') {
		return 0;
	}

	// Optional sign
	if (*str == '+' || *str == '-') {
		str++;
	}

	// Iterate through the string and check if all characters are digits
	while (*str != '\0') {
		if (*str < '0' || *str > '9') {
			return 0;
		}
		str++;
	}

	// If all checks pass, the string represents a valid integer
	return 1;
}

void load(image **image)
{
	char *file = strtok(NULL, " ");
	if (!file) {
		fprintf(stderr, "LOAD command requires a file name.\n");
		return;
	}
	// Free the current image if one is already loaded
	if (*image) {
		free_image(*image);
		*image = NULL;
	}
	// Load the new image file
	load_file(file, image);
	if (*image) {
		printf("Loaded %s\n", file);
	}
}

void select_command(image **image)
{
	char *all = strtok(NULL, " ");
	if (!all) {
		fprintf(stderr, "Error: Missing argument after SELECT.\n");
		return;
	}
	// Handle the SELECT ALL case
	if (strcmp(all, "ALL") == 0) {
		if (!(*image)) {
			printf("No image loaded\n");
			return;
		}
		select_full_image(*image);
	} else {
		// Parse and validate coordinates for the selection
		char *str_x1 = all;
		char *str_y1 = strtok(NULL, " ");
		char *str_x2 = strtok(NULL, " ");
		char *str_y2 = strtok(NULL, " ");

		if (!str_x1 || !str_y1 || !str_x2 || !str_y2) {
			printf("Invalid command\n");
			return;
		}
		// Verify if all coordinates are valid integers
		if (num_true(str_x1) == 0 ||
			num_true(str_x2) == 0 ||
			num_true(str_y1) == 0 ||
			num_true(str_y2) == 0) {
			printf("Invalid command\n");
			return;
		}
		// Convert strings to integers
		int x1 = atoi(str_x1);
		int y1 = atoi(str_y1);
		int x2 = atoi(str_x2);
		int y2 = atoi(str_y2);
	// Ensure an image is loaded before applying selection
	if (!(*image)) {
		printf("No image loaded\n");
		return;
	}
		select_surface(*image, x1, y1, x2, y2);
	}
}

void apply_command(image **image)
{
	if (!(*image)) {
		printf("No image loaded\n");
		return;
	}
	char *param = strtok(NULL, " ");
	if (!param) {
		printf("Invalid command\n");
		return;
	}
	// Check if the parameter matches valid options
	if (strcmp(param, "EDGE") != 0 &&
		strcmp(param, "SHARPEN") != 0 &&
		strcmp(param, "BLUR") != 0 &&
		strcmp(param, "GAUSSIAN_BLUR") != 0) {
		printf("APPLY parameter invalid\n");
		return;
	}
	// Apply the specified operation
	apply_param(*image, param);
}

void rotate_command(image **image)
{
	char *str_angle = strtok(NULL, " ");
	if (!str_angle) {
		printf("Invalid command\n");
		return;
	}
	// Verify if the angle is a valid integer
	if (num_true(str_angle) == 0) {
		printf("Invalid command\n");
		return;
	}
	int angle = atoi(str_angle);
	rotate_image(*image, angle);
}

void save_command(image **image)
{
	char *output_file = strtok(NULL, " ");
	if (!output_file) {
		printf("Invalid command.\n");
		return;
	}
	char *format = strtok(NULL, " ");
	// Default to binary format if no format is provided
	int is_ascii = 0;
	if (format && strncmp(format, "ascii", 5) == 0) {
		is_ascii = 1;
	}
	// Save the image in the specified format
	save_image(*image, output_file, is_ascii);
}
