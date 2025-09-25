#include <stdio.h>

struct pkt {
    char ch1;
    char ch2[2];
    char ch3;
};

int main() {
    unsigned int num;
    struct pkt p;

    printf("Enter a 4-byte (unsigned) integer: ");
    scanf("%u", &num);

    p.ch1 = (char)(num & 0xFF);
    p.ch2[0] = (char)((num >> 8) & 0xFF);
    p.ch2[1] = (char)((num >> 16) & 0xFF);
    p.ch3 = (char)((num >> 24) & 0xFF);

    printf("\nStored Bytes:\n");
    printf("ch1      : %u\n", (unsigned char)p.ch1);
    printf("ch2[0]   : %u\n", (unsigned char)p.ch2[0]);
    printf("ch2[1]   : %u\n", (unsigned char)p.ch2[1]);
    printf("ch3      : %u\n", (unsigned char)p.ch3);

    unsigned int reconstructed = ((unsigned char)p.ch3 << 24) |
                                 ((unsigned char)p.ch2[1] << 16) |
                                 ((unsigned char)p.ch2[0] << 8)  |
                                 ((unsigned char)p.ch1);

    printf("\nReconstructed number: %u\n", reconstructed);

    return 0;
}
