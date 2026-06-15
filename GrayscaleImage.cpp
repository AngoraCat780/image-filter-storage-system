#include "GrayscaleImage.h"
#include <iostream>
#include <cstring>  // For memcpy
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <stdexcept>


// Constructor: load from a file
GrayscaleImage::GrayscaleImage(const char* filename) {
    int channels;
    unsigned char* image = stbi_load(filename, &width, &height, &channels, STBI_grey);

    if (image == nullptr) {
        std::cerr << "Error: Could not load image " << filename << std::endl;
        exit(1);
    }

    // Dynamically allocate memory for the 2D matrix
    data = new int*[height]; // Allocate rows
    for (int i = 0; i < height; ++i) {
        data[i] = new int[width]; // Allocate columns for each row
    }

    // Fill the matrix with pixel values from the image
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            data[i][j] = image[i * width + j]; // Copy pixel values
        }
    }

    // Free the dynamically allocated memory of stbi image
    stbi_image_free(image);
}

// Constructor: initialize from a pre-existing data matrix
GrayscaleImage::GrayscaleImage(int** inputData, int h, int w) : width(w), height(h) {
    // Dynamically allocate memory for the matrix
    data = new int*[height];
    for (int i = 0; i < height; ++i) {
        data[i] = new int[width]; // Allocate columns for each row
        std::memcpy(data[i], inputData[i], width * sizeof(int)); // Copy the pixel values
    }
}

// Constructor to create a blank image of given width and height
GrayscaleImage::GrayscaleImage(int w, int h) : width(w), height(h) {
    // Dynamically allocate memory for the new matrix
    data = new int*[height];
    for (int i = 0; i < height; ++i) {
        data[i] = new int[width](); // Allocate columns and initialize to 0
    }
}

// Copy constructor
GrayscaleImage::GrayscaleImage(const GrayscaleImage& other) : width(other.width), height(other.height) {
    // Dynamically allocate memory and copy pixel values
    data = new int*[height];
    for (int i = 0; i < height; ++i) {
        data[i] = new int[width]; // Allocate columns for each row
        std::memcpy(data[i], other.data[i], width * sizeof(int)); // Copy the pixel values
    }
}

// Destructor
GrayscaleImage::~GrayscaleImage() {
    // Deallocate memory for the matrix
    for (int i = 0; i < height; ++i) {
        delete[] data[i]; // Delete each row
    }
    delete[] data; // Delete the array of row pointers
}

// Equality operator
bool GrayscaleImage::operator==(const GrayscaleImage& other) const {
    // Check dimensions
    if (width != other.width || height != other.height) {
        return false; // Different sizes
    }

    // Check pixel values
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            if (data[i][j] != other.data[i][j]) {
                return false; // Different pixel values
            }
        }
    }
    return true; // Images are equal
}

// Addition operator
GrayscaleImage GrayscaleImage::operator+(const GrayscaleImage& other) const {
    // Create a new image for the result
    GrayscaleImage result(width, height);

    // Add two images' pixel values and clamp the results
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            result.data[i][j] = std::min(255, std::max(0, data[i][j] + other.data[i][j])); // Clamp between 0 and 255
        }
    }

    return result;
}

// Subtraction operator
GrayscaleImage GrayscaleImage::operator-(const GrayscaleImage& other) const {
    // Create a new image for the result
    GrayscaleImage result(width, height);

    // Subtract pixel values of two images and clamp the results
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            result.data[i][j] = std::min(255, std::max(0, data[i][j] - other.data[i][j])); // Clamp between 0 and 255
        }
    }

    return result;
}

// Get a specific pixel value
int GrayscaleImage::get_pixel(int row, int col) const {
    return data[row][col];
}

// Set a specific pixel value
void GrayscaleImage::set_pixel(int row, int col, int value) {
    data[row][col] = value;
}

// Function to save the image to a PNG file
void GrayscaleImage::save_to_file(const char* filename) const {
    // Create a buffer to hold the image data in the format stb_image_write expects
    unsigned char* imageBuffer = new unsigned char[width * height];

    // Fill the buffer with pixel data (convert int to unsigned char)
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            imageBuffer[i * width + j] = static_cast<unsigned char>(data[i][j]);
        }
    }

    // Write the buffer to a PNG file
    if (!stbi_write_png(filename, width, height, 1, imageBuffer, width)) {
        std::cerr << "Error: Could not save image to file " << filename << std::endl;
    }

    // Clean up the allocated buffer
    delete[] imageBuffer;
}

