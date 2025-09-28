#include "utf82gbk.h"
#include "cc936.h"
uint32_t utf8_to_unicode(uint8_t *target)
{
  uint8_t bytes[4];

  bytes[0] = *(target + 0);
  bytes[1] = *(target + 1);
  bytes[2] = *(target + 2);

  if (bytes[0] <= 0x7F)
  {
    return bytes[0]; // ASCII
  }
  else if ((bytes[0] & 0xE0) == 0xC0)
  {
    return ((bytes[0] & 0x1F) << 6) | (bytes[1] & 0x3F);
  }
  else if ((bytes[0] & 0xF0) == 0xE0)
  {
    return ((bytes[0] & 0x0F) << 12) | ((bytes[1] & 0x3F) << 6) | (bytes[2] & 0x3F);
  }
  else if ((bytes[0] & 0xF8) == 0xF0)
  {
    return ((bytes[0] & 0x07) << 18) | ((bytes[1] & 0x3F) << 12) | ((bytes[2] & 0x3F) << 6) | (bytes[3] & 0x3F);
  }
  return 0; // 无效 UTF-8
}

uint32_t unicode_to_utf8(uint32_t unicode)
{
  uint8_t utf8_bytes[4] = {0};

  if (unicode <= 0x7F)
  {
    utf8_bytes[0] = (uint8_t)unicode;
  }
  else if (unicode <= 0x7FF)
  {
    utf8_bytes[0] = 0xC0 | (unicode >> 6);
    utf8_bytes[1] = 0x80 | (unicode & 0x3F);
  }
  else if (unicode <= 0xFFFF)
  {
    utf8_bytes[0] = 0xE0 | (unicode >> 12);
    utf8_bytes[1] = 0x80 | ((unicode >> 6) & 0x3F);
    utf8_bytes[2] = 0x80 | (unicode & 0x3F);
  }
  else if (unicode <= 0x10FFFF)
  {
    utf8_bytes[0] = 0xF0 | (unicode >> 18);
    utf8_bytes[1] = 0x80 | ((unicode >> 12) & 0x3F);
    utf8_bytes[2] = 0x80 | ((unicode >> 6) & 0x3F);
    utf8_bytes[3] = 0x80 | (unicode & 0x3F);
  }
  return utf8_bytes[0] | (utf8_bytes[1] << 8) | (utf8_bytes[2] << 16) | (utf8_bytes[3] << 24);
}

int utf82gbk(uint8_t *src, int slen, uint8_t *dst, int dlen)
{
  int n = 0, i = 0, j = 0;
  uint32_t tmp[32];
  uint16_t tmp16[32];
  uint8_t high;
  uint8_t low;
  for (int i = 0; i < slen; i++)
  {
    if (src[i] == 0)
      break;

    if (src[i] <= 0x7F)
    {
      tmp[n] = src[i]; // ASCII
    }
    else
    {
      tmp[n] = src[i + 2] << 16 | src[i + 1] << 8 | src[i];
      i += 2;
    }
    n++;
    if (n > 32)
      break;
  }

  for (int i = 0; i < n; i++)
  {
    tmp[i] = utf8_to_unicode((uint8_t *)&tmp[i]);
    tmp16[i] = (uint16_t)(ff_convert(tmp[i], 0) & 0xffff);
  }

  i = 0;
  j = 0;
  while (i < n)
  {
    high = (tmp16[i] >> 8) & 0xff;
    low = tmp16[i] & 0xff;
    if (high != 0)
    {

      dst[j] = high;
      j++;
    }

    dst[j] = low;
    j++;

    i++;
  }

  i = j;
  while (i < dlen)
  {
    dst[i] = 0;
    i++;
  }

  return j;
}

int gbk2utf8(uint8_t *src, int slen, uint8_t *dst, int dlen)
{
  int n = 0, i = 0, j = 0;
  uint32_t tmp[32];
  uint16_t tmp16[32];

  for (int i = 0; i < slen; i++)
  {
    if (src[i] == 0)
      break;

    if (src[i] <= 0x7F)
    {
      tmp[n] = src[i]; // ASCII
    }
    else
    {
      tmp[n] = src[i] << 8 | src[i + 1];
      i += 1;
    }
    n++;
    if (n > 32)
      break;
  }

  for (int i = 0; i < n; i++)
  {
    tmp16[i] = ff_convert(tmp[i], 1) & 0xffff;
    tmp[i] = unicode_to_utf8(tmp16[i]);
  }

  i = 0;
  j = 0;
  uint8_t byte;
  while (i < n)
  {
    for (int k = 0; k < 4; k++)
    {
      byte = (tmp[i] >> (8 * k)) & 0xff;
      if (byte == 0)
        continue;
      dst[j] = byte;
      j++;
    }
    i++;
    if (j == dlen)
      break;
  }

  i = j;
  while (i < dlen)
  {
    dst[i] = 0;
    i++;
  }

  return j;
}