#include"lcs.h"
#include<stdint.h>
#include<string.h>
void LCS_Init(LCS_Contest *ctx)
{
memset(ctx, 0, sizeof(*ctx));
}
uint8_t LCS_Feed(LCS_Contest *ctx,uint8_t byte)
{
if(byte=='\r') return 0;
if(byte=='\n')
{
	if(ctx->idx==0)
	{
		ctx->line[0][ctx->len[0]]='\0';
		ctx->idx=1;
		return 0;
	}
	if(ctx->idx==1)
	{
		ctx->line[1][ctx->len[1]]='\0';
		ctx->idx=0;
		return 1;
	}
}
ctx->line[ctx->idx][ctx->len[ctx->idx]]=byte;
ctx->len[ctx->idx]++;
return 0;
}

uint8_t LCS_Solve(LCS_Contest *ctx,uint8_t *out)
{
	uint8_t besti=0,maxlen=0;
	for(uint8_t i=1;i<=ctx->len[0];i++)
	{
		for(uint8_t j=1;j<=ctx->len[1];j++)
			{
			if(ctx->line[0][i-1]==ctx->line[1][j-1]) ctx->dp[i][j]=ctx->dp[i-1][j-1]+1;
				else ctx->dp[i][j]=0;
			if(ctx->dp[i][j]>maxlen) 
			{
				maxlen=ctx->dp[i][j];
				besti=i;
			}
			
			}
	}
	if (maxlen == 0) return 0; 	
	 memcpy(out, &ctx->line[0][besti - maxlen], maxlen);
    out[maxlen] = '\0';
    return maxlen;
	


}

