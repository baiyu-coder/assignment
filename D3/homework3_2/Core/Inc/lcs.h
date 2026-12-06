#ifndef __LCS_H
#define __LCS_H

#include<stdint.h>
typedef struct{
	uint8_t line[2][33];
	uint8_t len[2];
	uint8_t idx;
	uint8_t dp[33][33];	
} LCS_Contest;

void LCS_Init(LCS_Contest *ctx);
uint8_t LCS_Feed(LCS_Contest *ctx,uint8_t byte);
uint8_t LCS_Solve(LCS_Contest *ctx,uint8_t *out);
#endif


