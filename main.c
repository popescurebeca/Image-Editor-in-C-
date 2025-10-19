#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "functions.h"
#include "commands.h"
#include "memory.h"
#include "files.h"

#include <stdbool.h>
#include <stddef.h>

void histogram_command(image **image)
{
	if (!(*image)) {
		printf("No image loaded\n");
		return;
	}
	// Parse the command arguments
	char *x = strtok(NULL, " ");
	char *y = strtok(NULL, " ");
	// Validate the arguments
	if (!x || !y || num_true(y) == false || num_true(x) == false) {
		printf("Invalid command\n");
		return;
	}
	// Check for extra arguments
	char *z = strtok(NULL, " ");
	if (z) {
		printf("Invalid command\n");
		return;
	}
	// Call the histogram function with parsed arguments
	histogram(*image, atoi(x), atoi(y));
}

int main(void)
{
	char command[256];
	image *image = NULL; // Creates a pointer to the image structure
	while (1) {
		if (scanf(" %[^\n]", command) != 1) { // Read until newline
			fprintf(stderr, "Invalid input.\n");
			continue;
		}
		// Extract the main input into token and arguments
		char *token = strtok(command, " ");
		if (!token) {
			fprintf(stderr, "Invalid command.\n");
			return 1;
		}
		// Map the command to an action
		action act = get_string_command(token);
		switch (act) {
		case LOAD:
			load(&image);
			break;
		case SELECT:
			select_command(&image);
			break;
		case HISTOGRAM:
			histogram_command(&image);
			break;
		case EQUALIZE:
			equalize(image);
			break;
		case ROTATE:
			rotate_command(&image);
			break;
		case CROP:
			crop_image(image);
			break;
		case APPLY:
			apply_command(&image);
			break;
		case SAVE:
			save_command(&image);
		break;
		case EXIT:
			if (!image) {
				printf("No image loaded\n");
			}
			free_image(image);
			image = NULL;
			return 0;
		default:
			printf("Invalid command\n");
			break;
		}
	}
	return 0;
}
