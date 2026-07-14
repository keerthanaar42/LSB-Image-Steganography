//all the required structure and its member definitions
#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include "types.h" // Contains user defined types

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Stego Image info */
    char *stego_image_fname;
    FILE *fptr_stego_image;
    uint image_capacity;
    uint bits_per_pixel;
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Info */
    char *secret_fname;
    FILE *fptr_secret;
    char extn_secret_file[MAX_FILE_SUFFIX];
    char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;
    uint size_secret_extn;
    char secret_extn[10];


} DecodeInfo;

/* Decoding function prototype */
/* Check operation type */
OperationType check_operation_type_decode(char *argv[]);
/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);
/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);
/* Get image size */
uint get_image_size_for_bmp_decode(FILE *fptr_image);
/* Decode size from LSB */
Status decode_byte_from_lsb(char *image_buffer, char *data);
/* Decode data from image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego, DecodeInfo *decInfo);
/* Decode magic string */
Status decode_magic_string(const char *magic_str, DecodeInfo *decInfo);
/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);
/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);
/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);
/*output file after secret data is decoded*/
Status output_decoded_secret_file(DecodeInfo *decInfo);
#endif