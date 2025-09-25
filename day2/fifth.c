#include <stdio.h>

int isLittleEndian() {
    unsigned int x = 1;
    return *((char*)&x) == 1;
}

void printBytes(unsigned int num) {
    unsigned char *ptr = (unsigned char*)&num;
    for (int i = 0; i < sizeof(unsigned int); i++) {
        printf("Byte %d: %02X\n", i, ptr[i]);
    }
}

unsigned int reverseEndianness(unsigned int num) {
    return ((num >> 24) & 0x000000FF) |
           ((num >> 8)  & 0x0000FF00) |
           ((num << 8)  & 0x00FF0000) |
           ((num << 24) & 0xFF000000);
}

int main() {
    unsigned int num, converted;

    if (isLittleEndian())
        printf("Host machine is Little Endian.\n");
    else
        printf("Host machine is Big Endian.\n");

    printf("Enter an unsigned integer: ");
    scanf("%u", &num);

    printf("\nOriginal Byte Content:\n");
    printBytes(num);

    converted = reverseEndianness(num);

    printf("\nAfter Endianness Conversion:\n");
    printBytes(converted);

    printf("\nOriginal number       : %u (0x%X)\n", num, num);
    printf("Converted endianness  : %u (0x%X)\n", converted, converted);

    return 0;
}
