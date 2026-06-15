#include "Filter.h"
#include <algorithm>
#include <cmath>
#include <vector>
#include <numeric>
#include <math.h>

// Mean Filter
void Filter::apply_mean_filter(GrayscaleImage& image, int kernelSize) {
    int rows = image.get_height(); // Get image height
    int columns = image.get_width();  // Get image width
    int radius = kernelSize / 2;     // Padding based on kernel size

    // 1. Create a copy of the original image to reference pixel values
    GrayscaleImage originalImage = image;

    // 2. Iterate through each pixel of the image
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            int sum = 0;
            int count = 0;

            // Iterate over the kernel centered at (i, j)
            for (int ki = -radius; ki <= radius; ++ki) {
                for (int kj = -radius; kj <= radius; ++kj) {
                    int ni = i + ki; // Row index for neighboring pixel
                    int nj = j + kj; // Column index for neighboring pixel
                    count ++;

                    // 3. Boundary check: ensure we don't access out-of-bounds pixels
                    if (ni >= 0 && ni < rows && nj >= 0 && nj < columns) {
                        sum += originalImage.get_pixel(ni, nj); // Accumulate the pixel value
                    }
                }
            }
            // 4. Compute the mean of the valid neighbors (and central pixel)
            int meanValue = sum / count; // Ensure integer division
            image.set_pixel(i, j, meanValue); // Set the pixel value to the computed mean
        }
    }
}

// Gaussian Smoothing Filter
void Filter::apply_gaussian_smoothing(GrayscaleImage& image, int kernelSize, double sigma) {
    int rows = image.get_height();  // Get the image height
    int columns = image.get_width();   // Get the image width
    int radius = kernelSize / 2;      // Padding size for kernel application

    // 1. Create a Gaussian kernel based on the given sigma value
    std::vector<std::vector<double>> kernel(kernelSize, std::vector<double>(kernelSize, 0));
    double sum = 0.0;
    double s = 2.0 * sigma * sigma;

    // Compute the Gaussian kernel
    for (int x = -radius; x <= radius; ++x) {
        for (int y = -radius; y <= radius; ++y) {
            double r = x * x + y * y;
            kernel[x + radius][y + radius] = exp(-r / s) / (M_PI * s);
            sum += kernel[x + radius][y + radius];
        }
    }

    // 2. Normalize the kernel to ensure it sums to 1
    for (int i = 0; i < kernelSize; ++i) {
        for (int j = 0; j < kernelSize; ++j) {
            kernel[i][j] /= sum;
        }
    }

    // 3. Create a temporary copy of the original image
    GrayscaleImage originalImage = image;

    // 4. Iterate over each pixel of the image
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            double pixelSum = 0.0;

            // Convolve the kernel with the image
            for (int ki = -radius; ki <= radius; ++ki) {
                for (int kj = -radius; kj <= radius; ++kj) {
                    int ni = i + ki; // Neighbor row index
                    int nj = j + kj; // Neighbor column index

                    // Boundary check: ensure we don't access out-of-bounds pixels
                    if (ni >= 0 && ni < rows && nj >= 0 && nj < columns) {
                        double pixelValue = originalImage.get_pixel(ni, nj);
                        pixelSum += pixelValue * kernel[ki + radius][kj + radius];
                    }
                }
            }

            // 5. Set the pixel to the smoothed value
            int smoothedValue = static_cast<int>(pixelSum);

            // 6. Clamp the value between 0 and 255
            if (smoothedValue > 255) smoothedValue = 255;
            if (smoothedValue < 0) smoothedValue = 0;

            // Update the pixel with the clamped value
            image.set_pixel(i, j, smoothedValue);
        }
    }
}

// Unsharp Masking Filter
void Filter::apply_unsharp_mask(GrayscaleImage& image, int kernelSize, double amount) {
    int rows = image.get_height(); // Get image height
    int cols = image.get_width();  // Get image width

    // 1. Blur the image using Gaussian smoothing (assuming you already have the Gaussian filter)
    GrayscaleImage blurredImage = image;  // Create a copy of the original image
    apply_gaussian_smoothing(blurredImage, kernelSize);  // Apply Gaussian blur to the copy

    // 2. For each pixel, apply the unsharp mask formula
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            int originalValue = image.get_pixel(i, j);
            int blurredValue = blurredImage.get_pixel(i, j);

            // Unsharp mask formula: original + amount * (original - blurred)
            int sharpenedValue = originalValue + amount * (originalValue - blurredValue);

            // 3. Clip values to ensure they are within a valid range [0, 255]
            if (sharpenedValue > 255) sharpenedValue = 255;
            if (sharpenedValue < 0) sharpenedValue = 0;

            // Set the sharpened value back to the image
            image.set_pixel(i, j, sharpenedValue);
        }
    }
}
