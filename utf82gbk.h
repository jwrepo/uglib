#ifndef __UTF82GBK_H__
#define __UTF82GBK_H__
typedef unsigned char uint8_t;
    typedef unsigned short uint16_t;
    typedef unsigned int uint32_t;
int utf82gbk(uint8_t *src, int slen, uint8_t *dst, int dlen);
int gbk2utf8(uint8_t *src, int slen, uint8_t *dst, int dlen);
#endif