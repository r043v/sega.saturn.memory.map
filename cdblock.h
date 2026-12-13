#ifndef SATURN_CDBLOCK_H
#define SATURN_CDBLOCK_H

/* Disc addressing observed in the NiGHTS US RE replay. A FAD counts from
   LBA + 150 across files. The second BIN starts at LBA 19560, with INDEX 01
   225 sectors later (FAD 0x4DDF). Its MODE2 XA Form 1 records carry 2048
   payload bytes starting at byte 24, after the duplicated subheader. */
/* NiGHTS US RE, m0boy command trace at frame 1465. CR3 high selects
   the filter (30/40/42/44/46) or partition (51/52/54/61/62/63).
   Mode 0x41 combines a half-open FAD interval with XA file equality.
   Filter 0: FAD 0x4ddf, 315 sectors, file 1 -> partition 0.
   Filter 1: FAD 0x4de1, 273 sectors, file 2 -> partition 1.
   4603 0001 0000 0000 chains a miss on filter 0 to filter 1.
   Bit assignments below follow the local BizHawk 2.2.1 CDB model. */
#define SATURN_CD_FILTER_FILE       0x01u
#define SATURN_CD_FILTER_CHANNEL    0x02u
#define SATURN_CD_FILTER_SUBMODE    0x04u
#define SATURN_CD_FILTER_CODING     0x08u
#define SATURN_CD_FILTER_INVERT_XA  0x10u
#define SATURN_CD_FILTER_FAD        0x40u
#define SATURN_CD_FILTER_INIT       0x80u
#define SATURN_CD_CONNECT_MATCH     0x01u
#define SATURN_CD_CONNECT_MISS      0x02u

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

/* Bit 7 de l'octet bas de CR1 (Saturnus CurPosInfo.is_cdrom, Yabause) : la tête
   est sur un secteur CD-ROM (données), pas CD-DA.  Vrai dès que le FAD courant
   est dans la piste de données (150..lead-out), faux sur les pistes audio et
   après le lead-out ; un secteur lu pendant un Play donne 1 si subheader
   0x40 (données), 0 si CD-DA.  Observé Clockwork Knight US au démarrage du
   jeu (Saturnus CR1=0180, pause dans la piste de données FAD 645) : le HLE
   qui ne positionne pas ce bit répond 0100.  Répété dans chaque réponse de
   statut (commandes 00/04/06/20..48, périodique 0x20 incluse). */

/* Commande Play (0x10) : CR1 (octet bas) + CR2 = début, CR3 (octet bas) + CR4
   = fin.  Si le bit 23 de la valeur 24 bits est posé, c'est une FAD (0x800000
   | FAD) ; sinon c'est une piste dans les bits 8-15 et un index dans les bits
   0-7.  L'octet haut de CR3 (CR3 >> 8) porte le mode de lecture (0x0F pour une
   lecture de données).  Observé NiGHTS US, trames 1173 et suivantes :
   1000 1100 0F00 1100 -> Play de la piste 17 (début = FAD de la piste 17 de
   la TOC, fin = début de la piste 18), et non « piste 1 jusqu'au bout du
   disque ».  Une première lecture de FAD 0x96 jusqu'à la fin du disque
   (98 117 secteurs) était l'erreur de décodage corrigée dans m0boy
   (play_track_fad).  Mednafen cdb.cpp StartSeek() fait la même conversion via
   (cmd_target >> 8) & 0xFF / cmd_target & 0xFF. */

/* CS2 hors registres (observé Yabause, reproduit dans m0boy) : seuls $25890000-$2589003F répondent (HIRQ +08, masque +0C,
   CR1..CR4 +18..+24 ; flux de données $25818000 / $25898000). Le reste de CS2 lit $FF et ignore les écritures.
   Le noyau « 0;1 » de Bomberman (navigateur NetLink, chargé en $06010000) teste un modem par écho du registre scratch UART
   ($2589501D <- $5A, relecture) : avec $FF il conclut « pas de modem » et charge XS028000.EXE (FAD $F14, 24 secteurs,
   base $280000) puis /BOMSS/PROGRAM.BIN. Sondage : boucle bornée par un compteur de ticks (30) en $0608B980.

   Séquence CD observée (Yabause), identique chez nous sur 200 commandes : 52/53/61/06/62 par secteur lu (get number, calc
   size, get data, end transfer, delete), FAD +1 à chaque cycle ; statut $03 (PLAY) puis $01 (PAUSE) à la fin ; après
   un Read File le nibble haut de l'octet bas de CR1 vaut 8, 0 après Play. Après le dernier secteur Yabause a HIRQ=$0FD3
   (DRDY, SCDQ levés, CSCT bas), nous $0BD5 (CSCT levé, DRDY et SCDQ bas) : écart ouvert. Yabause laisse ensuite
   le noyau sonder l'UART ~43 trames puis saute en XS028000 ($286E40 : 75 00 abort, 04 init, 60 00, ...) ; nous
   restons dans le noyau (4401/4200/4603/4800 en boucle). Délai de livraison Yabause : ~21 interrogations avant le
   1er secteur puis lots de 3, 1, 1 (0x6300), nous livrons tout d'un coup. Journal : domaine DSY3 « cdlog »
   (deepeel desync log). */

#endif
