# 🖼️ LSB Image Steganography in C

A command-line tool to **hide and retrieve secret text files inside BMP images** using the Least Significant Bit (LSB) technique — written in pure C with no external libraries.

The stego image looks visually identical to the original. The hidden data is completely invisible to the human eye.

---

## 📌 How It Works

Every pixel in a BMP image is stored as bytes (R, G, B). Changing only the **last bit** of a byte shifts the colour value by at most 1 out of 255 — imperceptible to the eye.

This tool embeds each bit of the secret file into the LSB of one image byte:

```
Original byte:  11001010        Secret bit: 1
Modified byte:  11001011   ← only last bit changed
```

8 image bytes are needed per secret character (one bit each).

---

## 📁 Project Structure

```
steganography/
├── main.c          # Entry point — detects encode/decode mode from CLI args
├── encode.c        # Encoding logic — embeds secret into BMP
├── encode.h
├── decode.c        # Decoding logic — extracts secret from stego image
├── decode.h
├── types.h         # Custom types — Status enum, OperationType enum
├── common.h        # Shared macros and constants
├── test_encode.c   # Validation and argument checking
└── secret.txt      # Sample secret file
```

---

## 🔐 Encoding Format

The tool embeds data in a fixed order so the decoder needs **no extra information**:

```
[ BMP Header 54 bytes — copied unchanged ]
[ Magic string "#*"  ]
[ Extension length   ]
[ File extension     ]
[ Secret file size   ]
[ Secret file data   ]
[ Remaining image pixels unchanged ]
```

The magic string acts as an authentication signature — decoding is rejected if it doesn't match.

---

## ⚙️ Build

```bash
gcc main.c encode.c decode.c test_encode.c -o steganography
```

---

## 🚀 Usage

### Encode — Hide a secret file inside an image

```bash
./steganography -e <source.bmp> <secret.txt> <output.bmp>
```

**Example:**
```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

### Decode — Extract the hidden file from a stego image

```bash
./steganography -d <stego.bmp>
```

**Example:**
```bash
./steganography -d stego.bmp
```

The decoded secret file is saved automatically with its original extension.

---

## ✅ Features

- Hides any text file inside a `.bmp` image
- Output image is visually identical to the original
- Self-describing stego format — no external metadata needed to decode
- Capacity validation before encoding — rejects if image is too small
- Magic string authentication — decoder verifies image was stegged by this tool
- File extension preserved during decode
- Binary-safe file I/O using `fread` / `fwrite`

---

## 🔢 Capacity Check

Before encoding, the tool verifies the image has enough pixels:

```
Required bytes = (magic + ext_size + extension + file_size + secret_data) × 8
```

Each byte of secret data occupies **8 pixel bytes** in the image (one bit per byte). Encoding is rejected with an error if the image is too small.

---

## 🛠️ Tech Stack

| Component | Detail |
|---|---|
| Language | C (C99) |
| Compiler | GCC |
| Image format | BMP (24-bit) |
| File I/O | `fread`, `fwrite`, `fseek`, `ftell` |
| Bit manipulation | Bitwise AND (`& 0xFE`), OR, shift operators |
| File size detection | `fseek(SEEK_END)` + `ftell()` |
| Validation | Magic string, capacity check, extension check |

---

<!-- ## 📐 LSB Encoding — Core Logic

```c
// Embed one character (8 bits) into 8 image bytes
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    unsigned char mask = 1 << 7;   // start from MSB of character

    for (int i = 0; i < 8; i++)
    {
        // Clear LSB of image byte, then set it to the secret bit
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data & mask) >> (7 - i));
        mask >>= 1;
    }
    return e_success;
}
```

`0xFE` = `11111110` — clears only the last bit, leaving all other bits untouched.

---

## 📐 LSB Decoding — Core Logic

```c
// Extract one character from 8 image bytes
char decode_lsb_to_byte(char *image_buffer)
{
    char data = 0;
    for (int i = 0; i < 8; i++)
    {
        data = (data << 1) | (image_buffer[i] & 1);  // collect LSBs
    }
    return data;
}
```  -->

---

## ⚠️ Limitations

- Only supports **BMP** image format (no JPG/PNG — lossy compression destroys hidden bits)
- Secret file must fit within image pixel capacity
- Currently supports text files; binary file support can be added

---

## 🔮 Possible Extensions

- Support for PNG images using lossless compression
- Encrypt the secret data before embedding (AES)
- GUI front-end for non-technical users
- Support hiding image files inside image files

---

## 👩‍💻 Author

**Keerthana AR**  
B.Tech Electrical & Electronics Engineering  
College of Engineering, Trivandrum  

---

<!-- ## 📄 License

This project is open source and available under the [MIT License](LICENSE). -->
