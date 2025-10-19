# Command-Line Image Editor

This project implements a basic command-line image editor that supports operations on **PPM** and **PGM** image formats. The program allows users to manipulate images using various commands for loading, selecting regions, applying transformations, and saving images.

## File Structure

The project is divided into several files, each serving a specific purpose.

### 1. `main.c`

**Purpose:**  
Acts as the entry point of the program.

**Responsibilities:**  
- Manages the main execution loop and interprets user commands.
- Reads and parses commands from the user.
- Delegates tasks to the appropriate functions based on the command type.
- Validates user input to ensure correctness and provides feedback for errors.

**Key Functions:**
- **`num_true`**: Verifies if a string is a valid integer, ensuring proper parsing of numeric input.
- **`main`**: 
  - Initializes the program and the image structure pointer.
  - Continuously reads user commands, validates them, and executes corresponding operations (e.g., LOAD, SELECT, ROTATE).
  - Handles resource cleanup and program termination with the EXIT command.

---

### 2. `commands.c`

**Purpose:**  
Implements high-level image processing operations.

**Responsibilities:**  
- Provides functionality for image manipulation commands like load, save, rotate, crop, and apply filters.
- Ensures image data integrity during transformations.
- Manages region selection within images.

**Key Functions:**
- **`load_file`**: Loads an image file (ASCII or binary) and initializes the image structure.
- **`save_image`**: Saves the current image to a file in ASCII or binary format.
- **`rotate_image`**: Handles image rotation for both the entire image and selected regions.
- **`crop_image`**: Crops the image to the current selection.
- **`select_surface`**: Updates the selection area based on user input.
- **`apply_kernel`**: Applies convolution kernels (e.g., EDGE, SHARPEN) to the selected region of an image.
- **`equalize`**: Enhances the contrast of grayscale images by redistributing pixel intensity values to span the full range (0–255).
- **`histogram`**: Displays the distribution of pixel intensity values for grayscale images in a histogram format.

---

### 3. `files.c`

**Purpose:**  
Handles input/output operations for image files.

**Responsibilities:**  
- Reads and writes image data from/to PGM and PPM files.
- Ensures compatibility with both ASCII (plain text) and binary formats.

**Key Functions:**
- **`ascii_file`**: Reads image data from an ASCII file and populates the image structure.
- **`binary_file`**: Reads image data from a binary file and initializes the image structure.
- Supports both grayscale (PGM) and color (PPM) image formats.

---

### 4. `functions.c`

**Purpose:**  
Provides auxiliary functionality to support the main operations.

**Responsibilities:**  
- Defines and maps user commands to their corresponding actions.
- Offers utility functions for validation and basic operations.

**Key Functions:**
- **`get_string_command`**: Converts a string command into its corresponding action enum.

**Utility Functions:**
- **`print_image`**: Outputs image metadata (not implemented in detail in provided code).
- **`print_selection`**: Displays the current selection metadata.

---

### 5. `memory.c`

**Purpose:**  
Manages dynamic memory allocation and cleanup for image data.

**Responsibilities:**  
- Allocates memory for RGB or grayscale pixel maps based on image dimensions.
- Frees allocated memory when no longer needed to prevent memory leaks.

**Key Functions:**
- **`allocate_rgb_mat`**: Allocates memory for a 2D RGB pixel array.
- **`allocate_grey_map`**: Allocates memory for a 2D grayscale pixel array.
- **`free_rgb_mat`**: Frees memory for a 2D RGB pixel array.
- **`free_grey_mat`**: Frees memory for a 2D grayscale pixel array.
- **`free_image`**: Deallocates all memory associated with an image structure, including pixel data and metadata.

---

## Usage

To use the image editor, follow these steps:

1. **Load an image**:
   - Command: `LOAD <filename>`
   - Load either a PPM (color) or PGM (grayscale) image file.

2. **Select a region**:
   - Command: `SELECT <x1> <y1> <x2> <y2>`
   - Select a rectangular region in the image by specifying the top-left and bottom-right corners.

3. **Apply operations**:
   - **Rotate**: `ROTATE <angle>`
   - **Crop**: `CROP`
   - **Apply filter (e.g., EDGE, SHARPEN)**: `FILTER <filter-name>`

4. **Save the image**:
   - Command: `SAVE <filename>`
   - Save the current image to a file (either ASCII or binary format).

5. **Exit**:
   - Command: `EXIT`
   - Terminates the program and cleans up resources.

---

## Contribution

Feel free to fork this repository and contribute by adding new features or improving existing functionality. If you find bugs or have suggestions, please open an issue or submit a pull request!

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
