#include<stdio.h>

int floatFloat2Int(unsigned uf) {
        int exp = (uf >> 23) & 0xff;            	//exp \in [0, 255]
	printf("uf:%b\n", uf);

        int under = (exp + ~126)>>31;
        int over = ~((exp + ~158)>>31);		//should do ~over then becomes the real over flag value
	int valid = ~(under | over);

        unsigned frac = uf << 8;                     	//sign will override.
	printf("normal:%b\n", frac);
        int sign_mask = 1u<<31;
        unsigned sign = uf >> 31;
        int num_mask = ~sign + 1;
        int ans;
        exp -= 0x7f;
        frac |= sign_mask;
        printf("normal:%b\n", frac);
	frac >>= (32 + ~exp);
	printf("normal:%b\n", frac);
        ans = (frac ^ num_mask) + sign;
	//printf("exp:%d\tnormal:%x\tunder:%x\tover:%x\tvalid%x\tsign:%x\tans%x\n",exp, frac, under, over, valid, sign, ans);
        return (ans & valid) | (0x80000000 & over);
}
int main() {
	float x;
	while(scanf("%f", &x))
	{
		int a = floatFloat2Int(*(unsigned *)(&x));
		printf("%d\n", a);
	}
	return 0;
}
