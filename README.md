# This project implements a basic command-line image editor supporting operations on PPM and PGM image formats. The program allows users to manipulate images using commands for loading, selecting regions, applying transformations, and saving images.

# ------->main.c
Purpose: 
	->acts as the entry point of the program
	->managing the main execution loop and interpreting user commands
Responsibilities:
	->reads and parses commands from the user.
	->delegates tasks to appropriate functions based on the command type
	->validates input to ensure correctness and provides feedback for errors
Key Functions:
	num_true: 
		->verifies if a string is a valid integer
		->ensuring proper parsing of numeric input
	main:
		->initializes the program and the image structure pointer
		->continuously reads user commands, validates them, and executes the corresponding operations (e.g., LOAD, SELECT, ROTATE).
		->handles resource cleanup and program termination with the EXIT command
# ------->commands.c
Purpose:
	->implements high-level image processing operations
Responsibilities:
	->provides functionality for image manipulation commands like load, save, rotate, crop, and apply filters
	->ensures image data integrity during transformations
	->manages region selection within images
Key Functions:
	load_file:
		loads an image file (ASCII or binary) and initializes the image structure
	save_image: 
		saves the current image to a file in ASCII or binary format
	rotate_image: 
		handles image rotation for both the entire image and selected regions
	crop_image:	
		crops the image to the current selection
	select_surface: 
		updates the selection area based on user input
	apply_kernel: 
		applies convolution kernels (e.g., EDGE, SHARPEN) to the selected region of an image
	equalize:
		enhances the contrast of grayscale images by redistributing pixel intensity values to span the full range (0–255)
	historigram:
		displays the distribution of pixel intensity values for grayscale images in a histogram format
# ------>files.c
Purpose: Handles input/output operations for image files
Responsibilities:
Reads and writes image data from/to PGM and PPM files
Ensures compatibility with both ASCII (plain text) and binary formats
Key Functions:
ascii_file: Reads image data from an ASCII file and populates the image structure
binary_file: Reads image data from a binary file and initializes the image structure
Supports both grayscale (PGM) and color (PPM) image formats.
# ------>functions.c
Purpose: 
	->rovides auxiliary functionality to support the main operations
Responsibilities:
	->defines and maps user commands to their corresponding actions
	->offers utility functions for validation and basic operations
Key Functions:
	->get_string_command: Converts a string command into its corresponding action enum
Utility Functions:
	print_image: 
		->outputs image metadata (not implemented in detail in provided code)
	print_selection: 
		->displays the current selection metadata
# ------>memory.c
Purpose:
	->manages dynamic memory allocation and cleanup for image data
Responsibilities:
	->allocates memory for RGB or grayscale pixel maps based on image dimensions
	->frees allocated memory when no longer needed to prevent memory leaks
Key Functions:
	->allocate_rgb_mat: 
	->allocates memory for a 2D RGB pixel array
	->allocate_grey_map: Allocates memory for a 2D grayscale pixel array
	->free_rgb_mat: Frees memory for a 2D RGB pixel array
	->free_grey_mat: Frees memory for a 2D grayscale pixel array
	->free_image: Deallocates all memory associated with an image structure, including pixel data and metadata