
#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>

//encapsulated utils individual import
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

//it will not alter the structure alignment
//#define packed __attribute__((packed))

typedef unsigned char int8;
typedef unsigned short int int16;
typedef unsigned int int32;
typedef unsigned long long int int64;

//Casting bytes
#define $1 (int8 *)
#define $2 (int16)
#define $4 (int32)
#define $8 (int64)
#define $c (char *)
#define $i (int)

enum e_type {
  unassigned,
  echo,
  echoreply
};
typedef enum e_type type;

//Data structure for containing the raw ICMP packet
struct s_rawicmp{
  int8 type;
  int8 code;
  int16 checksum;
  int8 data[];
};

//Data structure for ICMP packet
struct s_icmp {
  type kind;
  int16 size;
  int8 *data;
}; //__attribute__((packed));
typedef struct s_icmp icmp;


int main(int, char**);


/*
 * ICMP utility functions
 */

//Simple copy function to copy data from one buffer to another
void copy(int8*, int8*, int16);
//ICMP constructor function
icmp *mkicmp(type, const int8*, int16);
//Function to convert ICMP to raw ICMP, and treat all data as simple ICMP
int8 *evalicmp(icmp*);
//For debugging
void showicmp(icmp*);

//TODO: Take 16 bit values of checksum data and calculate
int16 checksum(int8*, int16); //Modular: for IP calculation, not ICMP specific

//Helper: print function to show hex value of buffer
void printhex(int8*, int16, int8);