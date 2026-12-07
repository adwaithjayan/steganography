# Image Steganography

![Build](https://github.com/adwaithjayan/steganography/actions/workflows/build.yml/badge.svg) ![Release](https://img.shields.io/github/v/release/adwaithjayan/steganography) ![Language](https://img.shields.io/github/languages/top/adwaithjayan/steganography) ![Platforms](https://img.shields.io/badge/platform-Linux%20%7C%20Windows-blue)

A command-line **Image Steganography application built with C** using the Least Significant Bit (LSB) technique. It allows users to hide secret files inside BMP images and retrieve them later without noticeable changes to the original image.

The project demonstrates bitwise manipulation, binary file handling, pointers, structures, and modular programming in C.

## Features

- Encode secret files into BMP images using LSB steganography.
- Decode and retrieve hidden files from encoded images.
- Verify encoded images using a magic string signature.
- Store and retrieve secret file extension and size.
- Automatically generate an output filename during decoding.
- Support custom output filenames during decoding.
- Validate input files and check image capacity before encoding.
- Handle binary image and secret file data.
- Separate encoding and decoding operations into modular functions.
- Command-line interface for easy execution.

## How It Works

### Encoding Process

The encoding process hides secret data inside a BMP image by modifying the Least Significant Bits of image data.

1. Read and validate the source BMP image and secret file.
2. Check whether the image has sufficient capacity to store the secret data.
3. Copy the original BMP header into the output image.
4. Encode a magic string signature to identify the hidden data.
5. Encode the secret file extension.
6. Encode the secret file size.
7. Encode the actual secret file data.
8. Copy the remaining image data into the output image.

### Decoding Process

The decoding process retrieves the hidden file from the encoded BMP image.

1. Open the encoded BMP image.
2. Skip the BMP header.
3. Decode and verify the magic string signature.
4. Decode the secret file extension.
5. Decode the secret file size.
6. Extract the hidden file data.
7. Reconstruct and save the original secret file.

## LSB (Least Significant Bit) Technique

LSB stands for **Least Significant Bit**, which is the rightmost bit of a binary number.

In this project, one byte of secret data is hidden inside the least significant bits of eight image bytes.

**Example:**

Original image byte:

`10110100`

Modified image byte:

`10110101`

Only the least significant bit is modified. By changing these bits, secret information can be embedded into the image while keeping its visual appearance almost unchanged.

## Screenshots

### 1. Encoding Process

Demonstrates hiding `secret.txt` inside `beautiful.bmp` and generating the encoded image `stego.bmp`.

![Encoding Process](https://github.com/user-attachments/assets/bdf7975f-c4e5-40cf-bff5-0c0be34db311)

### 2. Decoding with Default Output Filename

When the output filename is not provided, the program automatically generates a filename using `secret` and the recovered file extension.

![Decoding Default Filename](https://github.com/user-attachments/assets/00b96af7-1a80-4438-8b83-ac5ab5a1d997)

### 3. Decoding with Custom Output Filename

Users can specify a custom filename for the recovered secret file.

![Decoding Custom Filename](https://github.com/user-attachments/assets/abc8188a-bb0f-4f55-955d-0e1a55f779b8)

## Project Structure

```text
steganography/
│
├── main.c
├── encode.c
├── decode.c
│
├── encode.h
├── decode.h
├── types.h
├── common.h
│
├── .gitignore
├── README.md
│
└── .github/
    └── workflows/
        └── build.yml
```

*The structure above shows the main project files. Adjust it if your actual source files contain additional modules.*

## Requirements

- GCC compiler
- Linux terminal or Windows command prompt with GCC installed
- BMP image file
- Secret file to encode

## Build and Run

### Clone the Repository

```bash
git clone https://github.com/adwaithjayan/steganography.git

cd Image-Steganography
```

### Compilation

Compile all C source files using GCC:

```bash
gcc *.c
```

This generates the default executable `a.out` on Linux.

### Encoding

**Syntax:**

```bash
./a.out -e <source.bmp> <secret_file> [output.bmp]
```

**Example:**

```bash
./a.out -e beautiful.bmp secret.txt
```

This encodes `secret.txt` into `beautiful.bmp` and generates the output stego image.

### Decoding

**Syntax:**

```bash
./a.out -d <stego.bmp> [output_file]
```

**Example 1: Default output filename**

```bash
./a.out -d stego.bmp
```

The program automatically generates the recovered file as `secret.txt` (assuming the original extension is `.txt`).

**Example 2: Custom output filename**

```bash
./a.out -d stego.bmp myfile.txt
```

The recovered data is saved as `myfile.txt`.

## Concepts Used

- Bitwise operators and bit manipulation
- Least Significant Bit (LSB) steganography
- Pointers and pointer arithmetic
- Structures and user-defined data types
- Binary file handling using `fopen()`, `fread()`, `fwrite()` and `fseek()`
- String handling
- Command-line argument handling (`argc` and `argv`)
- Modular programming and function implementation
- Error handling and validation

## Technologies Used

| Technology | Purpose |
|---|---|
| C | Core programming language |
| GCC | Compilation |
| BMP | Image file format |
| Git | Version control |
| GitHub Actions | Automated compilation |

## Automated Build

This project uses GitHub Actions for continuous integration.

Whenever changes are pushed to the `main` branch or a pull request is created, GitHub Actions automatically:

1. Checks out the repository.
2. Installs GCC.
3. Compiles all C source files.
4. Reports whether the build was successful.

## Limitations

- Supports BMP images as the carrier image format.
- The current implementation uses a 54-byte BMP header assumption.
- The secret file size is limited by the available image capacity.
- LSB modifications may be destroyed by image compression or editing.

## Releases

Download the latest source release from GitHub:

**[View Latest Release](https://github.com/adwaithjayan/steganography/releases/latest)**

For previous versions and release notes, visit the [Releases page](https://github.com/adwaithjayan/steganography/releases).

## Author

**Adwaith Jayan**
