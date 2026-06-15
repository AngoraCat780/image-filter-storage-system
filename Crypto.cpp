 #include "Crypto.h"
#include "GrayscaleImage.h"

// Extract the least significant bits (LSBs) from SecretImage, calculating x, y based on message length
std::vector<int> Crypto::extract_LSBits(SecretImage& secret_image, int message_length) {
    std::vector<int> LSB_array;

    // 1. Reconstruct the SecretImage to a GrayscaleImage.
    GrayscaleImage image = secret_image.reconstruct();

    // 2. Calculate the image dimensions.
    int width = image.get_width();
    int height = image.get_height();
    int total_pixels = width * height;

    // 3. Determine the total bits required based on message length.
    int total_bits_needed = message_length * 7; // 7 bits per character

    // 4. Ensure the image has enough pixels; if not, throw an error.
    if (total_bits_needed > total_pixels) {
        throw std::runtime_error("Image does not have enough pixels to store the message.");
    }

    // 5. Calculate the starting pixel from the message_length knowing that
    //    the last LSB to extract is in the last pixel of the image.
    int start_pixel = total_pixels - total_bits_needed; // Start from the appropriate pixel

    // 6. Extract LSBs from the image pixels and return the result.
    for (int i = start_pixel; i < total_pixels; ++i) {
        int pixel_value = image.get_pixel(i / width, i % width);
        LSB_array.push_back(pixel_value & 1);  // Extract the LSB
    }

    return LSB_array;
}

// Decrypt message by converting LSB array into ASCII characters
std::string Crypto::decrypt_message(const std::vector<int>& LSB_array) {
    std::string message;

    // 1. Verify that the LSB array size is a multiple of 7, else throw an error.
    if (LSB_array.size() % 7 != 0) {
        throw std::runtime_error("LSB array size is not a multiple of 7.");
    }
    // 2. Convert each group of 7 bits into an ASCII character.
    for (size_t i = 0; i < LSB_array.size(); i += 7) {
        int ascii_value = 0;
        for (int j = 0; j < 7; ++j) {
            ascii_value = (ascii_value << 1) | LSB_array[i + j];
        }
        // 3. Collect the characters to form the decrypted message.
        message += static_cast<char>(ascii_value);
    }
    // 4. Return the resulting message.
    return message;
}

// Encrypt message by converting ASCII characters into LSBs
std::vector<int> Crypto::encrypt_message(const std::string& message) {
    std::vector<int> LSB_array;

    // 1. Convert each character of the message into a 7-bit binary representation.
    for (char ch : message) {
        std::bitset<7> bits(ch);  // 7-bit binary representation of the character

        // 2. Collect the bits into the LSB array.
        for (int i = 6; i >= 0; --i) {
            LSB_array.push_back(bits[i]);
        }
    }
    // 3. Return the array of bits.
    return LSB_array;
}


// Embed LSB array into GrayscaleImage starting from the last bit of the image
SecretImage Crypto::embed_LSBits(GrayscaleImage& image, const std::vector<int>& LSB_array) {
    int width = image.get_width();
    int height = image.get_height();
    int total_pixels = width * height;

    // 1. Ensure the image has enough pixels to store the LSB array, else throw an error.
    if (LSB_array.size() > total_pixels) {
        throw std::runtime_error("Image does not have enough pixels to store the message.");
    }
    // 2. Find the starting pixel based on the message length knowing that the last LSB to embed should end up in the last pixel of the image.
    int start_pixel = total_pixels - LSB_array.size();

    // 3. Iterate over the image pixels, embedding LSBs from the array.
    for (size_t i = 0; i < LSB_array.size(); ++i) {
        int pixel_index = start_pixel + i;
        int x = pixel_index / width;
        int y = pixel_index % width;

        int pixel_value = image.get_pixel(x, y);
        int new_pixel_value = (pixel_value & ~1) | LSB_array[i];  // Set the LSB

        image.set_pixel(x, y, new_pixel_value);
    }

    // 4. Return a SecretImage object constructed from the given GrayscaleImage with the embedded message.
    return SecretImage(image);
}

