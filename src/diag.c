#include "diag.h"
int memory_test(uint32_t *mem,unsigned n,int fault){
 for(unsigned i=0;i<n;i++)mem[i]=0xaaaaaaaaU^i;
 if(fault&&n)mem[n/2]^=1;
 for(unsigned i=0;i<n;i++)if(mem[i]!=(0xaaaaaaaaU^i))return 0;
 for(unsigned i=0;i<n;i++)mem[i]=0x55555555U^i;
 for(unsigned i=0;i<n;i++)if(mem[i]!=(0x55555555U^i))return 0;
 return 1;
}
