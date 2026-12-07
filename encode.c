#include <stdio.h>
#include <string.h>

#include "encode.h"
#include "types.h"
#include "common.h"

/* Read and validate encode arguments */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (argv == NULL || encInfo == NULL)
        return e_failure;

    /* Validate source image */
    if (argv[2] == NULL)
        return e_failure;

    char *src_ext = strrchr(argv[2], '.');

    if (src_ext == NULL || strcmp(src_ext, ".bmp") != 0)
        return e_failure;

    encInfo->src_image_fname = argv[2];

    /* Validate secret file */
    if (argv[3] == NULL)
        return e_failure;

    char *secret_ext = strrchr(argv[3], '.');

    if (secret_ext == NULL)
        return e_failure;

    /* Check extension buffer capacity */
    if (strlen(secret_ext) >= sizeof(encInfo->extn_secret_file))
        return e_failure;

    encInfo->secret_fname = argv[3];
    strcpy(encInfo->extn_secret_file, secret_ext);

    /* Validate destination image */
    if (argv[4] != NULL)
    {
        char *dest_ext = strrchr(argv[4], '.');

        if (dest_ext == NULL || strcmp(dest_ext, ".bmp") != 0)
            return e_failure;

        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    /* Prevent overwriting input files */
    if (strcmp(encInfo->src_image_fname,
               encInfo->stego_image_fname) == 0 ||
        strcmp(encInfo->secret_fname,
               encInfo->stego_image_fname) == 0)
    {
        return e_failure;
    }

    return e_success;
}

/*
 * Get image size
 * Intentionally unchanged as requested.
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    /* Move file pointer to width location */
    fseek(fptr_image, 18, SEEK_SET);

    /* Read image width */
    fread(&width, sizeof(int), 1, fptr_image);

    /* Read image height */
    fread(&height, sizeof(int), 1, fptr_image);

    /* Move pointer back to beginning of file */
    rewind(fptr_image);

    /* Return total image capacity */
    return (width * height * 3);
}

/* Get size of secret file */
long get_file_size(FILE *fptr)
{
    long size;

    if (fseek(fptr, 0, SEEK_END) != 0)
        return -1;

    size = ftell(fptr);

    rewind(fptr);

    return size;
}

/*
 * Check whether the image has enough capacity
 * to store the secret data.
 */
Status check_capacity(EncodeInfo *encInfo)
{
    /* Get image capacity */
    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

    /* Get secret file size */
    encInfo->size_secret_file =
        get_file_size(encInfo->fptr_secret);

    if (encInfo->size_secret_file < 0)
        return e_failure;

    /* Calculate total required image bytes */
    unsigned long long total_bytes = 0;

    total_bytes += strlen(MAGIC_STRING) * 8ULL;
    total_bytes += 32; // Extension size
    total_bytes += strlen(encInfo->extn_secret_file) * 8ULL;
    total_bytes += 32; // Secret file size

    total_bytes +=
        (unsigned long long)encInfo->size_secret_file * 8ULL;

    /* Check available capacity */
    if (total_bytes <= encInfo->image_capacity)
        return e_success;

    return e_failure;
}

/*
 * Copy first 54 bytes (BMP header)
 * from source image to destination image.
 */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];

    if (fread(header, 1, 54, fptr_src_image) != 54)
        return e_failure;

    if (fwrite(header, 1, 54, fptr_dest_image) != 54)
        return e_failure;

    return e_success;
}

/*
 * Copy all remaining image bytes
 * after encoding is completed.
 */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;

    while ((ch = fgetc(fptr_src)) != EOF)
    {
        if (fputc(ch, fptr_dest) == EOF)
            return e_failure;
    }

    if (ferror(fptr_src) || ferror(fptr_dest))
        return e_failure;

    return e_success;
}

/* Open all required files */
Status open_files(EncodeInfo *encInfo)
{
    /* Initialize file pointers */
    encInfo->fptr_src_image = NULL;
    encInfo->fptr_secret = NULL;
    encInfo->fptr_stego_image = NULL;

    /* Source BMP image */
    encInfo->fptr_src_image =
        fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {
        perror("Source image");
        return e_failure;
    }

    /* Secret file */
    encInfo->fptr_secret =
        fopen(encInfo->secret_fname, "rb");

    if (encInfo->fptr_secret == NULL)
    {
        perror("Secret file");
        return e_failure;
    }

    /* Destination BMP image */
    encInfo->fptr_stego_image =
        fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        perror("Destination image");
        return e_failure;
    }

    return e_success;
}

/* Encode one byte into 8 image bytes */
Status encode_byte_tolsb(char data, uchar *image_buffer)
{
    unsigned char value = (unsigned char)data;

    for (int i = 0; i < 8; i++)
    {
        image_buffer[i] &= 0xFE;

        uchar bit = (value >> i) & 1U;

        image_buffer[i] |= bit;
    }

    return e_success;
}

/* Encode 32-bit integer into 32 image bytes */
Status encode_int_tolsb(unsigned int data, uchar *image_buffer)
{
    for (int i = 0; i < 32; i++)
    {
        image_buffer[i] &= 0xFE;

        uchar bit = (data >> i) & 1U;

        image_buffer[i] |= bit;
    }

    return e_success;
}

/* Encode data into image */
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    uchar img_buff[8];

    if (data == NULL || size < 0 ||
        fptr_src_image == NULL || fptr_stego_image == NULL)
    {
        return e_failure;
    }

    for (int i = 0; i < size; i++)
    {
        /* Read 8 image bytes */
        if (fread(img_buff, 1, 8, fptr_src_image) != 8)
            return e_failure;

        /* Encode one secret byte */
        if (encode_byte_tolsb(data[i], img_buff) != e_success)
            return e_failure;

        /* Write modified image bytes */
        if (fwrite(img_buff, 1, 8, fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

/* Encode magic string */
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if (magic_string == NULL || encInfo == NULL)
        return e_failure;

    return encode_data_to_image(
        magic_string,
        strlen(magic_string),
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);
}

/* Encode secret file extension */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if (file_extn == NULL || encInfo == NULL)
        return e_failure;

    return encode_data_to_image(
        file_extn,
        strlen(file_extn),
        encInfo->fptr_src_image,
        encInfo->fptr_stego_image);
}

/* Encode secret file size */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    uchar img_buffer[32];

    if (encInfo == NULL || file_size < 0)
    {
        return e_failure;
    }

    if (sizeof(unsigned int) < 4)
        return e_failure;

    if (fread(img_buffer, 1, 32,
              encInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    if (encode_int_tolsb((unsigned int)file_size,
                         img_buffer) != e_success)
    {
        return e_failure;
    }

    if (fwrite(img_buffer, 1, 32,
               encInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    return e_success;
}

/* Encode secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    int data;
    uchar img_buffer[8];

    while ((data = fgetc(encInfo->fptr_secret)) != EOF)
    {
        /* Read 8 image bytes */
        if (fread(img_buffer, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        /* Encode secret byte */
        if (encode_byte_tolsb((char)data, img_buffer) != e_success)
        {
            return e_failure;
        }

        /* Write modified image bytes */
        if (fwrite(img_buffer, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }

    if (ferror(encInfo->fptr_secret))
        return e_failure;

    return e_success;
}

/* Check operation type */
OperationType check_operation_type(char *argv[])
{
    if (argv == NULL || argv[1] == NULL)
        return e_unsupported;

    if (strcmp(argv[1], "-e") == 0)
        return e_encode;

    else if (strcmp(argv[1], "-d") == 0)
        return e_decode;

    return e_unsupported;
}

/* Close all opened files */
void closeFiles(EncodeInfo *encInfo)
{
    if (encInfo == NULL)
        return;

    if (encInfo->fptr_src_image != NULL)
    {
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
    }

    if (encInfo->fptr_secret != NULL)
    {
        fclose(encInfo->fptr_secret);
        encInfo->fptr_secret = NULL;
    }

    if (encInfo->fptr_stego_image != NULL)
    {
        fclose(encInfo->fptr_stego_image);
        encInfo->fptr_stego_image = NULL;
    }
}

/*
 * Function : do_encoding
 * Description : Controls the complete encoding process.
 */

Status do_encoding(EncodeInfo *encInfo)
{
    if (encInfo == NULL)
        return e_failure;

    /* Open required files */
    printf("INFO: Opening required files\n");

    if (open_files(encInfo) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Opened %s\n", encInfo->src_image_fname);
    printf("INFO: Opened %s\n", encInfo->secret_fname);
    printf("INFO: Opened %s\n", encInfo->stego_image_fname);
    printf("INFO: Done\n");

    printf("INFO: ## Encoding Procedure Started ##\n");

    /* Check secret file size */
    printf("INFO: Checking for %s size\n", encInfo->secret_fname);

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if (encInfo->size_secret_file <= 0)
    {
        printf("ERROR: Secret file is empty\n");
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done. Not Empty\n");

    /* Check image capacity */
    printf("INFO: Checking for %s capacity to handle %s\n",
           encInfo->src_image_fname, encInfo->secret_fname);

    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR: Insufficient image capacity\n");
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done. Found OK\n");

    /* Copy BMP header */
    printf("INFO: Copying Image Header\n");

    if (copy_bmp_header(encInfo->fptr_src_image,
                        encInfo->fptr_stego_image) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    /* Encode magic string */
    printf("INFO: Encoding Magic String Signature\n");

    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    /* Encode extension */
    printf("INFO: Encoding %s File Extension\n", encInfo->secret_fname);

    if (encode_secret_file_size(strlen(encInfo->extn_secret_file),
                                encInfo) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    if (encode_secret_file_extn(encInfo->extn_secret_file,
                                encInfo) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    /* Encode secret file size */
    printf("INFO: Encoding %s File Size\n", encInfo->secret_fname);

    if (encode_secret_file_size(encInfo->size_secret_file,
                                encInfo) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    /* Encode secret file data */
    printf("INFO: Encoding %s File Data\n", encInfo->secret_fname);

    if (encode_secret_file_data(encInfo) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    /* Copy remaining image data */
    printf("INFO: Copying Left Over Data\n");

    if (copy_remaining_img_data(encInfo->fptr_src_image,
                                encInfo->fptr_stego_image) == e_failure)
    {
        closeFiles(encInfo);
        return e_failure;
    }

    printf("INFO: Done\n");

    closeFiles(encInfo);

    printf("INFO: ## Encoding Done Successfully ##\n");

    return e_success;
}