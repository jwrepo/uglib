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