# UTF8/GBK Character Encoding Conversion Tool

A C library for bidirectional conversion between UTF-8 and GBK character encodings.

## Project Overview

This project provides bidirectional conversion functionality between UTF-8 and GBK encodings, consisting of the following components:

- **utf82gbk.c/h**: Core conversion function implementation
- **cc936.c/h**: Character encoding conversion tables and functions
- **main.c**: Example program demonstrating conversion usage

## Features

- ✅ UTF-8 to GBK encoding conversion
- ✅ GBK to UTF-8 encoding conversion
- ✅ Chinese character conversion support
- ✅ Error handling and boundary checking
- ✅ Lightweight with no external dependencies

## File Structure

```
ugencode/
├── main.c          # Main program example
├── utf82gbk.c      # UTF-8/GBK conversion implementation
├── utf82gbk.h      # Conversion function headers
├── cc936.c         # Character encoding conversion tables (large file)
├── cc936.h         # Conversion table headers
├── Makefile        # Build configuration
└── README.md       # Project documentation
```

## Build Instructions

### Using Makefile (Recommended)

```bash
# Build the project
make

# Or explicitly call the all target
make all

# Clean build files
make clean

# Complete cleanup (including backup files)
make distclean

# Rebuild
make rebuild

# Show help information
make help
```

### Manual Compilation

```bash
gcc -Wall -Wextra -std=c99 -O2 -c main.c
gcc -Wall -Wextra -std=c99 -O2 -c utf82gbk.c
gcc -Wall -Wextra -std=c99 -O2 -c cc936.c
gcc -Wall -Wextra -std=c99 -O2 -o ugencode main.o utf82gbk.o cc936.o
```

## API Usage

### Main Functions

```c
// UTF-8 to GBK conversion
int utf82gbk(uint8_t *src, int slen, uint8_t *dst, int dlen);

// GBK to UTF-8 conversion
int gbk2utf8(uint8_t *src, int slen, uint8_t *dst, int dlen);

// Unicode character conversion (internal use)
unsigned int ff_convert(unsigned int chr, unsigned char dir);
```

### Parameters

- `src`: Source string buffer
- `slen`: Source string length
- `dst`: Destination string buffer
- `dlen`: Destination buffer size
- Return value: Length of converted string, negative value on failure

### Usage Example

```c
#include <stdio.h>
#include "utf82gbk.h"

unsigned char result[16];
int main(){
    uint8_t bytes[] = {0xb2,0xe2,0xca,0xd4};
    unsigned char unicode = gbk2utf8(bytes,4,result,16);
    
    for (int i=0;i<16;i++){
        printf("%02x ",result[i]);
    }
    printf("\n");
    return 0;
}
```

## Running Example

After compilation, run the program:

```bash
./ugencode
```

The program will output the example result of GBK to UTF-8 conversion.

## Important Notes

1. **Buffer Size**: Ensure the destination buffer is large enough, UTF-8 encoding may require more bytes than GBK
2. **Character Encoding**: Input data must be valid GBK or UTF-8 encoding
3. **Error Handling**: Functions return negative values to indicate conversion failure, check input data and buffer size
4. **Memory Safety**: Ensure all pointers are valid before use, avoid buffer overflow

## Compiler Requirements

- GCC 4.8+ or other compilers supporting C99 standard
- Supported platforms: Linux, macOS, Windows (MinGW/MSYS2)

## License

This project uses an open source license. Please check the header comments in source code files for specific license information.

## Contributing

Issues and Pull Requests are welcome to improve this project.

## Changelog

- v1.0: Initial version with UTF-8 and GBK bidirectional conversion support