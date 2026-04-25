#include "Sim_Engine.h"
#include <string.h>

#define size 20

struct pkt pkt;

int checksumB(struct pkt pkt) {
  int sum = 0;

  for(int i = 0; i < size; i++) {
    sum += pkt.payload[i];
  }

  return sum;
}


/* Called from layer 5, passed the data to be sent to other side */
void B_output( struct msg message) {
  /* DON'T IMPLEMENT */
}

/* Called from layer 3, when a packet arrives for layer 4 */
void B_input(struct pkt packet) {
  /* TODO */
  int checksum = packet.acknum + packet.seqnum + checksumB(packet);

  if(checksum != packet.checksum) {
      packet.acknum = 0;
      packet.checksum = packet.acknum + packet.seqnum + checksumB(packet);
      tolayer3(1, packet);
  } else {
    packet.acknum = 1;
    if(packet.seqnum > pkt.seqnum) {
      tolayer5(1, packet.payload);
      pkt = packet;
    }

    packet.checksum = packet.acknum + packet.seqnum + checksumB(packet);
    tolayer3(1, packet);
  }
}

/* Called when B's timer goes off */
void B_timerinterrupt() {
  /* TODO */
}  

/* The following routine will be called once (only) before any other */
/* Host B routines are called. You can use it to do any initialization */
void B_init() {
  /* TODO */
   pkt.seqnum = -1;
   pkt.acknum = 0;
   pkt.checksum = 0;
   memset(pkt.payload,0,sizeof(pkt.payload));
}
