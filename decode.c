#include <stdio.h>
#include <string.h>

#include "decode.h"
#include "types.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strcmp(argv[1], "-d") != 0)
    {
        printf("ERROR: Invalid decoding option\n");
        return e_failure;
    }

    char *ext = strrchr(argv[2], '.');

    if (ext == NULL || strcmp(ext, ".bmp") != 0)
    {
        printf("ERROR: Stego image must be a BMP file\n");
        return e_failure;
    }

    decInfo->stego_image_fname = argv[2];

    // Output filename
    if (argv[3] != NULL)
    {
        if (strlen(argv[3]) >= sizeof(decInfo->secret_fname))
            return e_failure;

        strcpy(decInfo->secret_fname, argv[3]);
    }
    else
    {
        strcpy(decInfo->secret_fname, "secret");
    }

    decInfo->fptr_stego_image = NULL;
    decInfo->fptr_secret = NULL;

    return e_success;
}

/* Open files */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image =
        fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("Stego image");
        return e_failure;
    }

    return e_success;
}

/* Decode magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char ch;
    char de_magic[3];
    for (int i = 0; i < 2; i++)
    {
        char mask = 0, data = 0;
        for (int j = 0; j < 8; j++)
        {
            ch = getc(decInfo->fptr_stego_image);
            ch = ch & 1;
            mask = ch << j;
            data = data | mask;
        }
        de_magic[i] = data;
    }
    de_magic[2] = '\0';

    if (strcmp(magic_string, de_magic) == 0)
    {
        printf("Found magic string %s\n", de_magic);
        return e_success;
    }
    else
    {
        printf("Magic string not matched %s\n", de_magic);
        return e_failure;
    }
}

/* Decode extension size */
Status decode_secret_file_extn_size(unsigned int *extn_size, DecodeInfo *decInfo)
{
    uchar img_buff[32];
    if (fread(img_buff, 1, 32, decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }
    if (decode_int_from_lsb(extn_size, img_buff) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}

/* Decode secret file extension */
Status decode_secret_file_extn(int extn_size, DecodeInfo *decInfo)
{

    if (extn_size <= 0 || extn_size >= MAX_FILE_SUFFIX)
        return e_failure;
    char ext[MAX_FILE_SUFFIX];
    if (decode_data_from_image(ext, extn_size, decInfo->fptr_stego_image) == e_success)
    {
        ext[extn_size] = '\0';
        strcpy(decInfo->extn_secret_file, ext);
        return e_success;
    }
    else
    {
        printf("decode_secret_file_extn() failed :%s\n", ext);
        return e_failure;
    }
}

/* Decode secret file size */
Status decode_secret_file_size(uint *file_size, DecodeInfo *decInfo)
{
    uchar img_buff[32];
    if (fread(img_buff, 1, 32, decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }
    if (decode_int_from_lsb(file_size, img_buff) == e_failure)
    {
        return e_failure;
    }
    return e_success;
}

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    uchar img_buff[8], data;
    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        if (fread(img_buff, 1, 8, decInfo->fptr_stego_image) != 8)
            return e_failure;
        if (decode_byte_from_lsb(&data, img_buff) == e_failure)
            return e_failure;
        if (fwrite(&data, 1, 1, decInfo->fptr_secret) != 1)
            return e_failure;
    }

    return e_success;
}

/* Decode data from image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    uchar img_buff[8];
    for (int i = 0; i < size; i++)
    {
        if (fread(img_buff, 1, 8, fptr_stego_image) != 8)
            return e_failure;
        if (decode_byte_from_lsb(data + i, img_buff) == e_failure)
            return e_failure;
    }
    return e_success;
}

/* Decode byte from image LSBs */
Status decode_byte_from_lsb(char *data, uchar *image_buffer)
{
    *data = 0;

    for (int i = 0; i < 8; i++)
    {
        *data |= ((image_buffer[i] & 1U) << i);
    }
    return e_success;
}

/* Decode integer from image LSBs */
Status decode_int_from_lsb(unsigned int *data, uchar *image_buffer)
{
    *data = 0;
    for (int i = 0; i < 32; i++)
    {
        *data |= ((uint)(image_buffer[i] & 1U) << i);
    }

    return e_success;
}

/* Close all opened files */
void close_decode_files(DecodeInfo *decInfo)
{
    if (decInfo == NULL)
        return;

    if (decInfo->fptr_secret != NULL)
    {
        fclose(decInfo->fptr_secret);
        decInfo->fptr_secret = NULL;
    }

    if (decInfo->fptr_stego_image != NULL)
    {
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;
    }
}

Status do_decoding(DecodeInfo *decInfo)
{
    uint extn_size = 0;

    printf("INFO: ## Decoding Procedure Started ##\n");

    /* Open stego image */
    printf("INFO: Opening required files\n");

    if (open_decode_files(decInfo) == e_failure)
    {
        printf("ERROR: Unable to open stego image\n");
        return e_failure;
    }

    printf("INFO: Opened %s\n", decInfo->stego_image_fname);

    /* Skip BMP header */
    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
    {
        close_decode_files(decInfo);
        return e_failure;
    }

    /* Decode magic string */
    printf("INFO: Decoding Magic String Signature\n");

    if (decode_magic_string(MAGIC_STRING, decInfo) == e_failure)
    {
        printf("ERROR: Magic string mismatch\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    /* Decode extension metadata */
    if (strcmp(decInfo->secret_fname, "secret") == 0)
        printf("INFO: Decoding Output File Extension\n");

    if (decode_secret_file_extn_size(&extn_size, decInfo) == e_failure)
    {
        close_decode_files(decInfo);
        return e_failure;
    }

    if (decode_secret_file_extn(extn_size, decInfo) == e_failure)
    {
        close_decode_files(decInfo);
        return e_failure;
    }

    if (strcmp(decInfo->secret_fname, "secret") == 0)
    {
        strcat(decInfo->secret_fname, decInfo->extn_secret_file);

        printf("INFO: Done\n");
        printf("INFO: Output File not mentioned. Creating %s as default\n",
               decInfo->secret_fname);
    }

    /* Open output file */
    decInfo->fptr_secret = fopen(decInfo->secret_fname, "wb");

    if (decInfo->fptr_secret == NULL)
    {
        printf("ERROR: Unable to create output file\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf("INFO: Opened %s\n", decInfo->secret_fname);
    printf("INFO: Done. Opened all required files\n");

    /* Decode secret file size */
    printf("INFO: Decoding %s File Size\n", decInfo->secret_fname);

    if (decode_secret_file_size(&decInfo->size_secret_file, decInfo) == e_failure)
    {
        printf("ERROR: Unable to decode secret file size\n");
        close_decode_files(decInfo);    
        return e_failure;
    }

    printf("INFO: Done\n");

    /* Decode secret file data */
    printf("INFO: Decoding %s File Data\n", decInfo->secret_fname);

    if (decode_secret_file_data(decInfo) == e_failure)
    {
        printf("ERROR: Unable to decode secret file data\n");
        close_decode_files(decInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    close_decode_files(decInfo);

    printf("INFO: ## Decoding Done Successfully ##\n");

    return e_success;
}
