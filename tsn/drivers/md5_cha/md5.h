/* MD5.H - header file for MD5.C */

/*
Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All
rights reserved.

License to copy and use this software is granted provided that it
is identified as the "RSA Data Security, Inc. MD5 Message-Digest
Algorithm" in all material mentioning or referencing this software
or this function.

License is also granted to make and use derivative works provided
that such works are identified as "derived from the RSA Data
Security, Inc. MD5 Message-Digest Algorithm" in all material
mentioning or referencing the derived work.

RSA Data Security, Inc. makes no representations concerning either
the merchantability of this software or the suitability of this
software for any particular purpose. It is provided "as is"
without express or implied warranty of any kind.

These notices must be retained in any copies of any part of this
documentation and/or software.*/

#ifndef MD5_H
#define MD5_H
#include "nic_platform.h"
/* MD5 context. */
typedef struct
{
  uint32_t state[4];								   /* state (ABCD) */
  uint32_t count[2];						 /* number of bits, modulo 2^64 (lsb first) */
  uint8_t buffer[64];						 /* input buffer */
} MD5_CTX;
#define MD5_CHALLENGE_DIGEST_SIZE 	16
void MD5Init(MD5_CTX * context);
void MD5Update(MD5_CTX *context, uint8_t *input, uint32_t inputLen);
void MD5Final(uint8_t digest[16], MD5_CTX *context);

uint8_t* ComputeHash(uint8_t *src, uint32_t len);

#endif /* MD5_H */
