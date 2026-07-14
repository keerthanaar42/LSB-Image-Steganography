#include<stdio.h>
#include<string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
/* Function Definitions */
/* Decode size from LSB
 * Input: Image buffer to hold RGB data
 * Output: size decoded from LSBs
 */
Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    // unsigned int result = 0;
    // unsigned int mask = 1 << 31;
    unsigned char result = 0;
    //loop through 8 bits of data
    for(int i = 0; i < 8; i++)
    {
       result |= (image_buffer[i] & 0x01) << (7 - i);
    }
    *data = result;
    return e_success;
}
//read and validate decode arguments
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //validate whether user has provided the .bmp or not 
    if(argv[2] != NULL && strcmp(strstr(argv[2], "."), ".bmp") == 0)//strstr to find the substring 
    {
        decInfo ->stego_image_fname = argv[2]; //fetch the stego image file name
    }
    else
    return e_failure;
    //validate whether user has provided the .txt or not
    if(argv[3] != NULL && strcmp(strstr(argv[3], "."), ".txt") == 0)//strstr to find the substring 
    {
        decInfo -> secret_fname = argv[3]; //fetch the secret file name
        
    }
    else
    return e_failure;
    
    return e_success;
}
//open decode files
Status open_decode_files(DecodeInfo *decInfo)
{
    //open stego image file in read mode
    decInfo -> fptr_stego_image = fopen(decInfo -> stego_image_fname, "rb");
    if(decInfo -> fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open stego image file %s\n", decInfo -> stego_image_fname);
        return e_failure;
    }
    //open secret file in write mode
    decInfo -> fptr_secret = fopen(decInfo -> secret_fname, "wb");
    if(decInfo -> fptr_secret == NULL)
    {
        printf("ERROR: Unable to open secret file %s\n", decInfo -> secret_fname);
        return e_failure;
    }
    return e_success;
}
//get image size for bmp
uint get_image_size_for_bmp_decode(FILE *fptr_image)
{
    uint width, height;
    //move the file pointer to byte 18
    fseek(fptr_image, 18, SEEK_SET);
    //read the width
    fread(&width, sizeof(uint), 1, fptr_image);
    //read the height
    fread(&height, sizeof(uint), 1, fptr_image);
    //move the file pointer to byte 28 to read bits per pixel
    fseek(fptr_image, 28, SEEK_SET);
    uint bpp; //bits per pixel
    fread(&bpp, sizeof(uint), 1, fptr_image);
    //calculate image size
    uint image_size = width * height * (bpp / 8);
    return image_size;
}
Status decode_size_from_lsb(char *image_buffer, long *size)
{
    unsigned long result = 0;
    //loop through 32 bits of data
    for(int i = 0; i < 32; i++)
    {
       result = (result << 1) | (image_buffer[i] & 0x01);
    }
    *size = result;
    return e_success;
}
//decode magic string
Status decode_magic_string(const char *magic_str, DecodeInfo *decInfo)
{
    char image_buffer[8];
    char decoded_magic_str[3]; //to hold decoded magic string
    //loop through each character of magic string
    for(int i = 0; i < strlen(magic_str); i++)//string length of magic string is 2
    {
        //read 8 bytes of RGB data from stego image
        fread(image_buffer, 8, sizeof(char), decInfo->fptr_stego_image);
        //get LSB bit from each byte to form a character
        decode_byte_from_lsb(image_buffer, &decoded_magic_str[i]);
        //store it in a string of 3 bytes
        decoded_magic_str[i] = (char)(decoded_magic_str[i] & 0xFF);

    }
    decoded_magic_str[strlen(magic_str)] = '\0'; //null terminate the string
    //compare decoded magic string with original magic string
    if(strcmp(decoded_magic_str, magic_str) == 0)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
//decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    unsigned char image_buffer[32];
    //read 32 bytes of RGB data from stego image
    if(fread(image_buffer,1, 32, decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }
    //get size from LSBs
    decode_size_from_lsb((char *)image_buffer, &decInfo->size_secret_file);
    // //store the decoded size in decInfo structure
    // decInfo->size_secret_file = decoded_size;
    // //display the decoded size
    printf("Decoded secret file size: %ld bytes\n", decInfo->size_secret_file);
    return e_success;
}
//decode secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    unsigned char image_buffer[32];
    //read 32 bytes of RGB data from stego image
    if(fread(image_buffer,1, 32, decInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }
    //get size from LSBs
    decode_size_from_lsb((char *)image_buffer, (long *)&decInfo->size_secret_extn);
    // //store the decoded size in decInfo structure
    // decInfo->size_secret_extn = decoded_size;
    // //display the decoded size
    printf("Decoded secret file extension size: %u bytes\n", decInfo->size_secret_extn);
    return e_success;
}
//decode secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    unsigned char image_buffer[8];
    char secret_extn[10];
    for(uint i=0; i < decInfo->size_secret_extn; i++)
    {
        if(fread(image_buffer, 1, 8, decInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
        decode_byte_from_lsb((char *)image_buffer, &decInfo->secret_extn[i]);
    }
    decInfo->secret_extn[decInfo->size_secret_extn] = '\0'; //null terminate the string
    // printf("Decoded secret file extension: %s\n", decInfo->secret_extn);
    return e_success;
}
//decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char decoded_char;
    //loop through each byte of secret file data till secret file size
    for(long i = 0; i < decInfo->size_secret_file; i++)
    {
        //read 8 bytes of RGB data from stego image
        fread(image_buffer, 8, sizeof(char), decInfo->fptr_stego_image);
        //get LSB bit from each byte to form a character
        decode_byte_from_lsb(image_buffer, &decoded_char);
        //store the decoded character in secret file
        fwrite(&decoded_char, 1, sizeof(char), decInfo->fptr_secret);

    }
    return e_success;
}
//output decoded
Status output_decoded_secret_file(DecodeInfo *decInfo)
{
    //close the secret file
    fclose(decInfo->fptr_secret);
    return e_success;
}
//do_decoding function
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) == e_success)
    {
        printf("Opened all the files successfully\n");
        //skip the bmp header
        fseek(decInfo->fptr_stego_image, 54, SEEK_SET); //move the file pointer to byte 54
        //decode magic string
        if(decode_magic_string(MAGIC_STRING, decInfo) == e_success)//reads first 16 bytes from stego image LSBs , reconstructs magic string and compares
        {
            printf("Successfully decoded the magic string\n");
            //decode secret file extension size
            if(decode_secret_file_extn_size(decInfo) == e_success)
            {
                printf("Successfully decoded the secret file extension size\n");
        
              //decode secret file extension
             if(decode_secret_file_extn(decInfo) == e_success)
             {
                printf("Successfully decoded the secret file extension\n");
                //decode secret file size
                if(decode_secret_file_size(decInfo) == e_success)
                {
                    printf("Successfully decoded the secret file size\n");
                    //decode secret file data
                    if(decode_secret_file_data(decInfo) == e_success)
                    {
                        printf("Successfully decoded the secret file data\n");
                        //output file after secret data is decoded
                        if(output_decoded_secret_file(decInfo) == e_success)
                        {
                            printf("Successfully outputted the decoded secret file\n");
                        }
                        else
                        {
                            printf("Failed to output the decoded secret file\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Failed to decode the secret file data\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("Failed to decode the secret file size\n");
                    return e_failure;
                }
            }
            else
            {
                printf("Failed to decode the secret file extension\n");
                return e_failure;
            }
            }
            else
            {
                printf("Failed to decode the secret file extension size\n");
                return e_failure;
            }
        }
        else
        {
            printf("Failed to decode the magic string\n");
            return e_failure;
        }
    }
    else
    {
        printf("Failed to open the files\n");
        return e_failure;
    }
    return e_success;
}