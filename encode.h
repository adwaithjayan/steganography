#ifndef ENCODE_H
#define ENCODE_H

#include <stdio.h>
#include "types.h"

/* Buffer sizes */
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5

typedef struct _EncodeInfo
{
    /* Source Image Info */
    char *src_image_fname;
    FILE *fptr_src_image;
    uint image_capacity;

    /* Secret File Info */
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    long size_secret_file;

    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

} EncodeInfo;

/* Check operation type */
OperationType check_operation_type(char *argv[]);

/* Read and validate encode arguments */
Status read_and_validate_encode_args(char *argv[],
                                     EncodeInfo *encInfo);

/* Perform encoding */
Status do_encoding(EncodeInfo *encInfo);

/* Open files */
Status open_files(EncodeInfo *encInfo);

/* Check capacity */
Status check_capacity(EncodeInfo *encInfo);

/* Get image size */
uint get_image_size_for_bmp(FILE *fptr_image);

/* Get secret file size */
long get_file_size(FILE *fptr);

/* Copy BMP header */
Status copy_bmp_header(FILE *fptr_src_image,
                       FILE *fptr_dest_image);

/* Encode magic string */
Status encode_magic_string(const char *magic_string,
                           EncodeInfo *encInfo);

/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn,
                               EncodeInfo *encInfo);

/* Encode secret file size */
Status encode_secret_file_size(long file_size,
                               EncodeInfo *encInfo);

/* Encode secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo);

/* Encode data into image */
Status encode_data_to_image(const char *data,
                            int size,
                            FILE *fptr_src_image,
                            FILE *fptr_stego_image);

/* Encode byte into image LSBs */
Status encode_byte_tolsb(char data, uchar *image_buffer);

/* Encode integer into image LSBs */
Status encode_int_tolsb(unsigned int data,
                        uchar *image_buffer);

/* Copy remaining image data */
Status copy_remaining_img_data(FILE *fptr_src,
                               FILE *fptr_dest);

/* Close all opened files */
void closeFiles(EncodeInfo *encInfo);

#endif