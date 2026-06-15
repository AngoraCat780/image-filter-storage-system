# ClearVision Defense - Image Processing & Steganography

A comprehensive C++ application developed for the BBM203 Software Practicum I course. This project implements advanced image processing techniques alongside a robust steganographic message encryption system, conceptualized for a secure defense industry scenario.

## Features

* **Image Filtering & Enhancement:**
  * **Mean Filter:** Reduces image noise and smooths pixel transitions using a dynamic kernel size.
  * **Gaussian Smoothing:** Applies a mathematically precise Gaussian blur with configurable kernel size and sigma value.
  * **Unsharp Masking:** Sharpens edges and enhances image details by subtracting a blurred version of the image from the original.
* **Cryptography & Steganography:**
  * **Message Embedding:** Hides confidential text messages within the Least Significant Bits (LSB) of grayscale image pixels.
  * **Message Extraction & Decryption:** Retrieves and reconstructs embedded 7-bit ASCII characters from image arrays.
* **Matrix Manipulations & Storage:**
  * **Triangular Matrix Storage:** Optimizes memory usage by splitting the secret images into Upper and Lower triangular matrices (`SecretImage` class).
  * **Reconstruction:** Reconstructs standard 2D image matrices seamlessly from triangular subsets.
* **Dynamic Memory Management:** Thoroughly handles pointers and dynamic memory allocations for all 2D matrices and arrays, preventing leaks and ensuring efficient operations.

## Architecture & Core Classes

* `GrayscaleImage`: Handles file I/O operations, dynamic 2D array allocations, operator overloading (+, -, ==) for matrix mathematics, and basic pixel manipulations.
* `Filter`: A static utility class implementing spatial domain image filters.
* `SecretImage`: Manages the mathematical splitting of 2D image arrays into 1D upper and lower triangular matrices, optimizing storage for secure images.
* `Crypto`: Implements static methods for converting strings to bit arrays, and directly embedding or extracting LSBs from `SecretImage` matrices.

## Getting Started

### Prerequisites
* A C++14 compliant compiler (e.g., GCC, Clang).
* CMake (Version 3.29 or higher).

### Compilation & Execution

1. Navigate to the project root directory.
2. Build the project using CMake:
   ```bash
   mkdir build
   cd build
   cmake ..
   make