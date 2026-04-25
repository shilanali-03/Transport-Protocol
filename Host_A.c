#include "Sim_Engine.h"
#include <string.h>

#define SIZE 20
#define timeout 20.0

static int dispatch;
static struct pkt pkt;
static int seqPosition;

int checksum(struct pkt p) {
  int sum = 0;

  for(int i = 0; i < SIZE; i++) {
      sum += p.payload[i];
  }

  return sum;
}

void producePkt(struct msg message) {
  strcpy(pkt.payload, message.data);
  pkt.seqnum = seqPosition++;
  pkt.acknum = 0;
  pkt.checksum = checksum(pkt) + pkt.seqnum + pkt.acknum;
}

/* Called from layer 5, passed the data to be sent to other side */
void A_output( struct msg message) {
  /* TODO */
  if(dispatch == 0) {
     producePkt(message);
     starttimer(0,timeout);
     tolayer3(0,pkt);
     dispatch = 1;
  }
}

/* Called from layer 3, when a packet arrives for layer 4 */
void A_input(struct pkt packet) {
  /* TODO */
  stoptimer(0);
  if(packet.acknum == 1 && packet.seqnum == pkt.seqnum && packet.checksum == (checksum(packet) + packet.seqnum + packet.acknum)) {
    dispatch = 0;
  } else {
    starttimer(0, timeout);
    tolayer3(0, pkt);
  }
}

/* Called when A's timer goes off */
void A_timerinterrupt() {
  /* TODO */
  tolayer3(0,pkt);
  starttimer(0,timeout);
}  

/* The following routine will be called once (only) before any other */
/* Host A routines are called. You can use it to do any initialization */
void A_init() {
  /* TODO */
  dispatch = 0;
  seqPosition = 0;
}
