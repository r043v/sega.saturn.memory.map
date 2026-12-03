#ifndef SATURN_CDBLOCK_H
#define SATURN_CDBLOCK_H

#define SATURN_CD_BLOCK_BASE 0x25890000u
#define SATURN_CD_HIRQREQ     (SATURN_CD_BLOCK_BASE + 0x08u)
#define SATURN_CD_HIRQMASK    (SATURN_CD_BLOCK_BASE + 0x0cu)
#define SATURN_CD_CR1         (SATURN_CD_BLOCK_BASE + 0x18u)
#define SATURN_CD_CR2         (SATURN_CD_BLOCK_BASE + 0x1cu)
#define SATURN_CD_CR3         (SATURN_CD_BLOCK_BASE + 0x20u)
#define SATURN_CD_CR4         (SATURN_CD_BLOCK_BASE + 0x24u)

/* The host clears CMOK by writing zero to its HIRQREQ bit, then writes
   CR1 through CR4 in order. The CD block publishes the response in
   CR1 through CR4 before setting CMOK again. Host writes cannot set
   HIRQREQ bits. Access these registers as 16-bit bus words. */
#define SATURN_CD_HIRQ_CMOK 0x0001u
#define SATURN_CD_HIRQ_DCHG 0x0020u
#define SATURN_CD_HIRQ_SCDQ 0x0400u

/* En réponse périodique, le bit 5 de l'octet de statut de CR1 est positionné.
   À l'entrée de Bomberman US après le BIOS JP v1.00, on observe HIRQREQ
   = 0x0FC1 (DCHG effacé, SCDQ levé) et CR1–CR4 = 2100 4101 0100 0096 :
   lecteur en pause, FAD 150 et réponse périodique. */

#endif
