#include "diag.h"
#include <array>
#include <algorithm>
#include <iostream>
#include <string>
#include <map>
#include <vector>
struct Board {
 std::array<uint32_t,64> ram{};
 std::array<uint8_t,256> flash{};
 uint32_t status=1, fuse=0;
 std::string uart;
 bool write_flash(unsigned a,uint8_t v){if(a>=flash.size()||(flash[a]&v)!=v)return false;flash[a]=v;return true;}
 void erase(){flash.fill(255);}
 void program_fuse(uint32_t v){fuse|=v;}
 int i2c_read(unsigned a,unsigned reg){return a==0x48&&reg==0?25:-1;}
 uint32_t mmio_read(unsigned a){return a==0?0x1234:a==4?status:0;}
 bool dma(unsigned s,unsigned d,unsigned n){if(!n||s>=64||d>=64||n>64-s||n>64-d||(d>s&&d<s+n))return false;for(unsigned i=0;i<n;i++)ram[d+i]=ram[s+i];return true;}
};
int main(int argc,char**argv){
 std::string fault=argc>1?argv[1]:"none";
 std::vector<std::string> allowed={"none","mmio","memory","uart","i2c","flash","efuse","dma"};
 if(std::find(allowed.begin(),allowed.end(),fault)==allowed.end())return 2;
 Board b;std::map<std::string,bool> c;
 if(fault=="mmio")b.status=0;
 c["mmio"]=b.mmio_read(0)==0x1234&&b.mmio_read(4)==1;
 c["memory"]=memory_test(b.ram.data(),64,fault=="memory");
 b.uart=fault=="uart"?"ERR":"POST UART";c["uart"]=b.uart=="POST UART";
 c["i2c"]=b.i2c_read(fault=="i2c"?0x49:0x48,0)==25&&b.i2c_read(0x49,0)==-1;
 b.erase();bool programmed=b.write_flash(3,0x5a);if(fault=="flash")b.flash[3]^=1;
 c["flash"]=programmed&&b.flash[3]==0x5a&&!b.write_flash(3,0xff)&&!b.write_flash(256,0);
 b.program_fuse(5);b.program_fuse(0);if(fault=="efuse")b.fuse=0;c["efuse"]=b.fuse==5;
 for(unsigned i=0;i<8;i++)b.ram[i]=i+100;
 bool copied=b.dma(0,32,8);if(fault=="dma")b.ram[32]^=1;
 c["dma"]=copied&&std::equal(b.ram.begin(),b.ram.begin()+8,b.ram.begin()+32)&&!b.dma(63,0,2)&&!b.dma(0,1,4)&&!b.dma(0,32,0);
 bool pass=true;std::cout<<"{\"checks\":{";bool first=true;
 for(auto &x:c){if(!first)std::cout<<",";first=false;std::cout<<"\""<<x.first<<"\":"<<(x.second?"true":"false");pass&=x.second;}
 std::cout<<"},\"passed\":"<<(pass?"true":"false")<<",\"uart\":\""<<b.uart<<"\",\"chip_id\":"<<b.mmio_read(0)<<",\"status\":"<<b.status<<"}\n";return pass?0:1;
}
