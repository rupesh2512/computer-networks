#include <stdio.h>

int main() {
    unsigned int num;
    char b1, b2, b3, b4;

    printf("Enter an integer number: ");
    scanf("%u", &num);

    b1 = (char)(num & 0xFF);
    b2 = (char)((num >> 8) & 0xFF);
    b3 = (char)((num >> 16) & 0xFF);
    b4 = (char)((num >> 24) & 0xFF);

    printf("Byte 1 (LSB) : %u\n", (unsigned char)b1);
    printf("Byte 2       : %u\n", (unsigned char)b2);
    printf("Byte 3       : %u\n", (unsigned char)b3);
    printf("Byte 4 (MSB) : %u\n", (unsigned char)b4);

    return 0;
}
