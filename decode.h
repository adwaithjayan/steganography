
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

/* Buffer sizes */
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 5

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Secret File Info */
    char secret_fname[MAX_FILE_SUFFIX + 20];
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    uint size_secret_file;

} DecodeInfo;

/* Read and validate decode arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Open files */
Status open_decode_files(DecodeInfo *decInfo);

/* Decode magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);

/* Decode extension size */
Status decode_secret_file_extn_size(unsigned int *extn_size, DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(int extn_size, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(uint *file_size, DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode data from image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image);

/* Decode byte from image LSBs */
Status decode_byte_from_lsb(char *data, uchar *image_buffer);

/* Decode integer from image LSBs */
Status decode_int_from_lsb(unsigned int *data, uchar *image_buffer);

/* Close all opened files */
void close_decode_files(DecodeInfo *decInfo);

#endif
