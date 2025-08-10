/*
 * Project: Ping in C
 * Description: Simple implementation of ICMP ping utility in C, for Windows and MacOS ping functionalities to test network connectivity.
*/
#include "ping.h"

//Helper: printhex function definition
void printhex(int8 *str, int16 size, int8 delim){
  int8 *p;
  int16 n;

  for(p = str, n = size; n; n--, p++){
    printf("%.02x", *p);
    if(delim){
      printf("%c", delim);
    }
    fflush(stdout);
  }
  printf("\n");
  return;
}

int16 checksum(int8 *pkt, int16 size) {
  int16 *p;
  int32 accumulator, b;
  int16 carry;
  int16 n;
  int16 sum;
  //Look through 2 bytes at a time, increase p by 1 for jumping 16 bits
  //Why am I so fucking dumb
  for(n = size, p = (int16 *)pkt; n; n -= 2, p++) {
    b = *p;
    accumulator += b;
  }
  //calculate carry with bitmasking & shift MSBs to LSBs
  carry = ((accumulator & 0xffff0000) >> 16);
  sum = (accumulator & 0x0000ffff);

  return ~(sum + carry); //return inversion of carry and sum
}

int8 *evalicmp(icmp *pkt){
  int8 *p, *ret;
  int16 size;
  struct s_rawicmp rawpkt;
  int16 check;
  struct s_rawicmp *rawptr;

  if(!pkt || !pkt->data){
    return $1 0;
  }

  switch (pkt->kind) {
    case echo:
      rawpkt.type = 8; // ICMP type for echo request
      rawpkt.code = 0; // ICMP code for echo request
      break;

    case echoreply:
      rawpkt.type = 0; // ICMP type for echo reply
      rawpkt.code = 0; // ICMP code for echo reply
      break;

    default:
      return $1 0;
      break;
  }

  rawpkt.checksum = 0; // Checksum is not calculated here, should be done later
  size = sizeof(struct s_rawicmp) + pkt->size;
  if(size%2) size++; // Ensure size is even for checksum calculation
  p = $1 malloc($i size);
  ret = p; // Save the start of the buffer for checksum calculation
  assert(p);
  //zero($1 p, size);

  copy(p, $1 &rawpkt, sizeof(struct s_rawicmp)); //copy raw ICMP headers
  p += sizeof(struct s_rawicmp); //move pointer to the data section
  copy(p, pkt->data, pkt->size); //copy raw ICMP data

  check = checksum(ret, size); // Calculate checksum
  rawptr = (struct s_rawicmp *)ret; //if we modify rawptr, it will change the ret values
  rawptr->checksum = check;

  return ret; // Return the raw ICMP packet
}

//Simple copy function to copy data from one buffer to another
void copy(int8 *dst, int8*src, int16 size){
  int16 n;
  int8 *sptr, *dptr;

  for(dptr = dst, sptr = src, n = size; n; n--) {
    *dptr++ = *sptr++;
  }
  return;
}

icmp *mkicmp(type kind, const int8 *data, int16 size){
  int16 n;
  icmp *p;
  
  if(!data || !size) {
    return (icmp * )0;
  }

  n = sizeof(struct s_icmp)  + size;
  p = (icmp *)malloc($i n);
  assert(p); //If malloc fails, we're out of memory, so good idea to exit program altogether
  //zero($1 p, n);

  p->kind = kind;
  p->size = size;
  p->data = $1 data;

  return p;
}

void showicmp(icmp *pkt){
  if(!pkt->data){ //TODO: inspect
    return;
  }

  printf("kind:\t %s\nsize:\t %d\n",(pkt->kind == echo) ? "echo" : "echo reply", $i pkt->size);
  printf("playload:\n");
  printhex(pkt->data, pkt->size, ' ');
  printf("\n");
  return;
}

int main(int argc, char *argv[]) {
  int8 *str;
  int8 *raw;
  icmp *pkt;

  str = $1 malloc(6);
  assert(str);
  //zero(str, $2 6);
  strncpy($c str, "Hello", 5);

  pkt = mkicmp(echo, str, $2 5);
  assert(pkt);
  showicmp(pkt);

  raw = evalicmp(pkt);
  assert(raw);
  free(pkt->data);
  free(pkt);

  return 0;
}