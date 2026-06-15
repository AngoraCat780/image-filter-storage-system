#include "SecretImage.h"

// Constructor: split image into upper and lower triangular arrays
SecretImage::SecretImage(const GrayscaleImage& image) {
    width = image.get_width();
    height = image.get_height();

    // Calculate sizes for upper and lower triangular matrices
    int upper_size = (width * (width + 1)) / 2;   // Including the diagonal
    int lower_size = (width * (width - 1)) / 2;   // Excluding the diagonal

    // Set the arrays to null if sizes are invalid
    if (upper_size <= 0) {
        upper_triangular = nullptr;
    } else {
        upper_triangular = new int[upper_size];
    }

    if (lower_size <= 0) {
        lower_triangular = nullptr;
    } else {
        lower_triangular = new int[lower_size];
    }
    // Dynamically allocate memory for the upper and lower triangular matrices
    upper_triangular = new int[upper_size];
    lower_triangular = new int[lower_size];

    // Fill the upper triangular matrix (including diagonal)
    int upper_index = 0;
    for (int i = 0; i < height; ++i) {
        for (int j = i; j < width; ++j) {   // Only iterate over upper triangular part including diagonal
            upper_triangular[upper_index++] = image.get_pixel(i, j);
        }
    }

    // Fill the lower triangular matrix (excluding diagonal)
    int lower_index = 0;
    for (int i = 1; i < height; ++i) {  // Start from row 1, since row 0 has no lower elements
        for (int j = 0; j < i; ++j) {   // Only iterate over lower triangular part (strictly below diagonal)
            lower_triangular[lower_index++] = image.get_pixel(i, j);
        }
    }
}

SecretImage::SecretImage(int w, int h, int * upper, int * lower) {
    width = w;
    height = h;

    // Calculate sizes for upper and lower triangular matrices
    int upper_size = (width * (width + 1)) / 2;   // Including the diagonal
    int lower_size = (width * (width - 1)) / 2;   // Excluding the diagonal

    // Set the arrays to null if sizes are invalid
    if (upper_size <= 0) {
        upper_triangular = nullptr;
    } else {
        upper_triangular = new int[upper_size];
    }

    if (lower_size <= 0) {
        lower_triangular = nullptr;
    } else {
        lower_triangular = new int[lower_size];
    }

    // Dynamically allocate memory for the upper and lower triangular matrices
    upper_triangular = new int[upper_size];
    lower_triangular = new int[lower_size];

    // Copy the provided upper and lower arrays into the class's arrays
    std::copy(upper, upper + upper_size, upper_triangular);
    std::copy(lower, lower + lower_size, lower_triangular);
}


SecretImage::~SecretImage() {
    // Free dynamically allocated memory
    delete[] upper_triangular;
    delete[] lower_triangular;
}

// Reconstructs and returns the full image from upper and lower triangular matrices.
GrayscaleImage SecretImage::reconstruct() const {
    GrayscaleImage image(width, height);

    // Reconstruct the upper triangular part (including diagonal)
    int upper_index = 0;
    for (int i = 0; i < height; ++i) {
        for (int j = i; j < width; ++j) {  // Upper triangular part including diagonal
            image.set_pixel(i, j, upper_triangular[upper_index++]);
        }
    }

    // Reconstruct the lower triangular part (excluding diagonal)
    int lower_index = 0;
    for (int i = 1; i < height; ++i) {  // Start from row 1, since row 0 has no lower elements
        for (int j = 0; j < i; ++j) {   // Lower triangular part excluding diagonal
            image.set_pixel(i, j, lower_triangular[lower_index++]);
        }
    }
    return image;

}
void SecretImage::save_back(const GrayscaleImage& image) {
    // Save the upper triangular matrix (including diagonal)
    int upper_index = 0;
    for (int i = 0; i < height; ++i) {
        for (int j = i; j < width; ++j) {   // Upper triangular part including diagonal
            upper_triangular[upper_index++] = image.get_pixel(i, j);
        }
    }

    // Save the lower triangular matrix (excluding diagonal)
    int lower_index = 0;
    for (int i = 1; i < height; ++i) {  // Start from row 1, since row 0 has no lower elements
        for (int j = 0; j < i; ++j) {   // Lower triangular part excluding diagonal
            lower_triangular[lower_index++] = image.get_pixel(i, j);
        }
    }
}

void SecretImage::save_to_file(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for writing!" << std::endl;
        return;
    }

    // 1. Write width and height
    file << width << "" << height << std::endl;

    // 2. Write the upper triangular matrix (including diagonal)
    for (int i = 0; i < (width * (width + 1)) / 2; ++i) {
        file << upper_triangular[i] << " ";
    }
    file << std::endl;

    // 3. Write the lower triangular matrix (excluding diagonal)
    for (int i = 0; i < (width * (width - 1)) / 2; ++i) {
        if (i == ((width * (width - 1)) / 2) - 1) {
            file << lower_triangular[i] << "";
        } else {
            file << lower_triangular[i] << " ";
        }
    }
    file << std::endl;

    file.close();
}
SecretImage SecretImage::load_from_file(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for reading!" << std::endl;
        return SecretImage(0, 0, nullptr, nullptr);
    }

    // 1. Read the width and height from the first line
    int width, height;
    file >> width >> height;

    // 2. Calculate the sizes of the upper and lower triangular arrays
    int upper_size = (width * (width + 1)) / 2;   // Including the diagonal
    int lower_size = (width * (width - 1)) / 2;   // Excluding the diagonal

    // 3. Allocate memory for both upper and lower triangular arrays
    int* upper_triangular = new int[upper_size];
    int* lower_triangular = new int[lower_size];

    // 4. Read the upper triangular array from the second line (space-separated values)
    for (int i = 0; i < upper_size; ++i) {
        file >> upper_triangular[i];
    }

    // 5. Read the lower triangular array from the third line (space-separated values)
    for (int i = 0; i < lower_size; ++i) {
        file >> lower_triangular[i];
    }

    file.close();

    // 6. Return a SecretImage object initialized with the arrays
    return SecretImage(width, height, upper_triangular, lower_triangular);
}


// Returns a pointer to the upper triangular part of the secret image.
int * SecretImage::get_upper_triangular() const {
    return upper_triangular;
}

// Returns a pointer to the lower triangular part of the secret image.
int * SecretImage::get_lower_triangular() const {
    return lower_triangular;
}

// Returns the width of the secret image.
int SecretImage::get_width() const {
    return width;
}

// Returns the height of the secret image.
int SecretImage::get_height() const {
    return height;
}
