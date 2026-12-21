#pragma once
#include <stdint.h>

// LCD module in the photo mirrors logical X in landscape with MADCTL=0x68.
// Reverse only the columns within each row. Preserve Y and RGB565 byte order.
static inline void packRows(const uint8_t* src,uint16_t* out,const uint16_t* lut){
 for(int row=0;row<4;++row){
  for(int x=0;x<480;++x)out[x]=lut[src[479-x]];
  src+=480;
  out+=480;
 }
}

// Bit 0 swaps axes, bit 1 reflects logical X, bit 2 reflects logical Y.
static inline int migratedMapping(int previous){
 return (previous>=0 && previous<=7)?(previous^2):-1;
}
static inline void mapPoint(int mapping,int a,int b,int& x,int& y){
 x=(mapping&1)?b:a;
 y=(mapping&1)?a:b;
 if(mapping&2)x=479-x;
 if(mapping&4)y=319-y;
}
