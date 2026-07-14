#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //validate whether user has provided the .bmp or not 
    char *ext = strrchr(argv[2], '.');//strstr to find the substring 
    if (ext && strcmp(ext, ".bmp") == 0)
    {
        encInfo -> src_image_fname = argv[2]; //fetch the source image file name
    }

    else
    return e_failure;

    //validate whether user has provided the .txt or not 
    char *ext1 = strrchr(argv[3], '.');//strstr to find the substring
    if (ext1 && strcmp(ext1, ".txt") == 0)//strstr to find the substring 
    {
        encInfo -> secret_fname = argv[3]; //fetch the secret file name
        
    }
    else
    return e_failure;
    //fetch the optional file
    if(argv[4]!= NULL)
    {
        encInfo -> stego_image_fname = argv[4];
    }
    else 
    {
        encInfo -> stego_image_fname = "stego.bmp";
    }
    return e_success;
}
uint get_file_size(FILE *fptr_secret)
{
//     //move the file pointer to end of the file
//     fseek(fptr_secret, 0, SEEK_END);
//     printf("size: %ld\n",ftell(fptr_secret));
//     //get the current position of the file pointer
//     return ftell(fptr_secret);
// }
    uint size;
    fseek(fptr_secret, 0, SEEK_END); //move the file pointer to end of the file
    size = ftell(fptr_secret); //get the current position of the file pointer
    fseek(fptr_secret, 0, SEEK_SET); //move the file pointer back to beginning of the file
    return size;
}
Status check_capacity(EncodeInfo *encInfo)
{
    //get the image size
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);
    //get the secret file size
    encInfo ->size_secret_file = get_file_size(encInfo ->fptr_secret);
    if(encInfo -> image_capacity > ((54+2+4+4+4+encInfo->size_secret_file)*8))
      return e_success;
    else
     return e_failure;
}
Status copy_bmp_header(FILE *fptr_src, FILE *fptr_stego)
{
    char header[54];//BMP header is of 54 bytes
    fseek(fptr_src, 0 , SEEK_SET);//move the file pointer to the beginning of the file
    fread(header, 54, sizeof(char) , fptr_src);//read 54 bytes from source file
    fwrite(header, 54, sizeof(char), fptr_stego);//write 54 bytes
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    unsigned char mask = 1 << 7;
    //loop through 8 bits of data
    for(int i = 0; i < 8; i++)
    {
       image_buffer[i] = (image_buffer[i] & 0xFE) | ((data & mask) >> (7 - i));
       mask = mask >> 1;
    }
    return e_success;
}
Status encode_data_to_image(const char *data, int size, FILE *fptr_src, FILE *fptr_stego, EncodeInfo *encInfo)
{
    for(int i = 0; i < size; i++)
    {
        //read 8 bytes from beautiful.bmp
        fread(encInfo->image_data, 8 , sizeof(char) , fptr_src);
        //call encode_lsb_to_byte to encode the data to lsb
        encode_byte_to_lsb(data[i], encInfo->image_data);
        //write the modified 8 bytes to stego image
        fwrite(encInfo->image_data, 8 , sizeof(char), fptr_stego);

    }
    return e_success;
} 
Status encode_magic_string(const char *magic_str, EncodeInfo *encInfo)
{
    //all the character encoding will call encode_data_to_image()
    encode_data_to_image(magic_str, strlen(magic_str), encInfo->fptr_src_image, encInfo->fptr_stego_image, encInfo);
    return e_success;


} 
Status encode_size_to_lsb(char *image_buffer, int size)
{
    unsigned int mask = 1 << 31;
    //loop through 32 bits of data
    for(int i = 0; i < 32; i++)
    {
       image_buffer[i] = (image_buffer[i] & 0xFE) | ((size & mask) >> (31 - i));
       mask = mask >> 1;
    }
    return e_success;
}
Status encode_size(uint size ,FILE *fptr_src, FILE *fptr_stego)
{
    char rgb[32];
    //read 32 bytes from the source image
    fread(rgb , 32 , sizeof(char) , fptr_src);
    //encode_size_to_lsb to encode the integer into LSB of image data
    encode_size_to_lsb(rgb, size);
    //write the modified 32 bytes to stego image
    fwrite(rgb, 32 , sizeof(char) , fptr_stego);
    return e_success;
}
Status encode_secret_file_extn(const char *ext, EncodeInfo *encInfo)
{
    //call encode_data_to_image 
    encode_data_to_image(ext,strlen(ext),encInfo->fptr_src_image,encInfo->fptr_stego_image,encInfo);
    return e_success;
}
Status encode_secret_file_size(long int size, EncodeInfo *encInfo)
{
    char rgb[32];
    //read 32 bytes from the source image
    fread(rgb , 32 , sizeof(char) , encInfo->fptr_src_image);;
    //encode_size_to_lsb to encode the integer into LSB of image data
    encode_size_to_lsb(rgb, size);
    //write the modified 32 bytes to stego image
    fwrite(rgb, 32 , sizeof(char) , encInfo->fptr_stego_image);
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    //read character from the secret file until EOF
    for(int i=0; i< encInfo->size_secret_file; i++)
    {
        fread(&ch, 1, sizeof(char), encInfo->fptr_secret);
      //read 8 bytes from image file
      fread(encInfo->image_data, 8, sizeof(char), encInfo->fptr_src_image);
      //call encode_byte to lasb to encode the secret data
      encode_byte_to_lsb(ch, encInfo-> image_data);
      fwrite(encInfo->image_data, 8, sizeof(char),encInfo->fptr_stego_image);

    }
    return e_success;   
} 
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_stego)
{
    char ch;
    while(fread(&ch, 1, 1, fptr_src) > 0)
    {
        fwrite(&ch, 1, 1, fptr_stego);
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
   if(open_files(encInfo) == e_success)
   {
    printf("opened all the files successfully\n");
    if(check_capacity(encInfo) == e_success)
    {
        printf("Image have enough space to encode\n");
        if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
        {
            printf("Successfully copied the header\n");
            if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)//hide each character of MAGIC_STRING bit by bit into the image's LSBs
             {
                 printf("Successfully encoded the magic string\n");
                 if(encode_size(strlen(".txt"), encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
                 {
                     printf("Successfully encoded the file extension size\n");
                     fseek(encInfo->fptr_src_image, 54 + (strlen(MAGIC_STRING)*8) + 32, SEEK_SET); //move the file pointer to byte after magic string and file extn size
                     if(encode_secret_file_extn(".txt", encInfo)== e_success)
                     {
                        printf("Successfully encoded the secret file extension\n");
                        if(encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_success)
                        {
                            printf("Successfully encoded the secret file size\n");
                            if(encode_secret_file_data(encInfo) == e_success)
                            {
                                printf("Successfully encoded the secret file data\n");
                                if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image)== e_success)
                                {
                                    printf("Successfully copied the remaining image RGB data\n");
        
                                }
                                else
                                {
                                    printf("Failed to copy remaining RGB data\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("Failed to encode the secret file data\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("Failed to encode the secret file size\n");
                            return e_failure;
                        }
                     }
                     else{
                        printf("Failed to encode the secret file extension\n");
                        return e_failure;
                     }
            
                 }
                 else
                 {
                     printf("Failed to encode the file extension size\n");
                     return e_failure;
                 }

            }
            else
            {
               printf("Failed to encode the magic string\n");
               return e_failure;
            }
        }
        else
        {
            printf("Failed to copy the header\n");
            return e_failure;
        }
        
    }
    else
    {
        printf("Failure!! Image does not have enough space\n");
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