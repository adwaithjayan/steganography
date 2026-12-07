#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    OperationType type = check_operation_type(argv);

    if (type == e_encode)
    {
        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            if (do_encoding(&encInfo) == e_failure)
            {
                printf("ERROR: Encoding failed\n");
                return 1;
            }
        }
        else
        {
            printf("ERROR: Invalid encoding arguments\n");
            printf("Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
            return 1;
        }
    }

    else if (type == e_decode)
    {
        if (argc < 3 || argc > 4)
        {
            printf("Decoding: ./a.out -d <.bmp file> [output file]\n");
            return 1;
        }

        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if (do_decoding(&decInfo) == e_failure)
                return 1;
        }
        else
        {
            printf("ERROR: Invalid decoding arguments\n");
            return 1;
        }
    }

    else
    {
        printf("Encoding: ./a.out -e <.bmp file> <.txt file> [output file]\n");
        printf("Decoding: ./a.out -d <.bmp file> [output file]\n");
        return 1;
    }

    return 0;
}