#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
     //check the operation type
     if(check_operation_type(argv) == e_encode)
     {
        EncodeInfo encInfo;//variable for structure 
        printf("Selected Encoding\n");
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)//argument vector and address of the structure 
        {
            printf("read and validate input arguments is successful\n");
            if(do_encoding(&encInfo)== e_success)
            {
               printf("Completed Encoding\n");
            }
            else 
            {
               printf("Failed to do the encoding\n");
            }
        }
        else
        printf("Failed to validate the input arguments\n");
     }
     else if(check_operation_type(argv) == e_decode)
     {
      //declare a structure variable
      DecodeInfo decInfo;
        printf("Selected Decoding\n");
        //validate the decoding arguments
        if(read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("read and validate input arguments is successful\n");
            if(do_decoding(&decInfo)== e_success)
            {
               printf("Completed Decoding\n");
            }
            else 
            {
               printf("Failed to do the decoding\n");
            }
        }
        else
        printf("Failed to validate the input arguments\n");
     }
     else
     {
        printf("Invalid Option\n");
        printf("*******************Usage************************\n");
        printf("Encoding: ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
        printf("Decoding: ./a.out -d stego.bmp decoded.txt\n");

     }
    // EncodeInfo encInfo;
    // uint img_size;

    // // Fill with sample filenames
    // encInfo.src_image_fname = "beautiful.bmp";
    // encInfo.secret_fname = "secret.txt";
    // encInfo.stego_image_fname = "stego_img.bmp";

    // // Test open_files
    // if (open_files(&encInfo) == e_failure)
    // {
    // 	printf("ERROR: %s function failed\n", "open_files" );
    // 	return 1;
    // }
    // else
    // {
    // 	printf("SUCCESS: %s function completed\n", "open_files" );
    // }

    // // Test get_image_size_for_bmp
    // img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    // printf("INFO: Image size = %u\n", img_size);

    return 0;
}
OperationType check_operation_type(char *argv[])
{
    // ./a.out -e beautiful.bmp secret.txt stego.bmp
    if(strcmp(argv[1], "-e") == 0)
     return e_encode;
    else if(strcmp(argv[1], "-d") == 0)
     return e_decode;
    else
     return e_unsupported; 
}
