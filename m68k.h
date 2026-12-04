#ifndef _sat_m68k_
#define _sat_m68k_

using namespace std;

#include "bitfield.h"

#pragma pack(push, 1)

namespace M68K {
  	union m68k {
		volatile u8 raw[ (512 + 4)*1024 ];
		
		volatile struct {
			union { /* dram, 512KB */
				u8 dramraw[512*1024];
				struct {
					union {
						u32 address;
						struct {
							u16 upper;
							u16 lower;
						} addressWord;
					} stack;
					
					union {
						u32 address;
						struct {
							u16 upper;
							u16 lower;
						} addressWord;
					} pc;
					
					u8 dram[512*1024 - 2*4];
				};
			};
			
			union { /* registers, 4KB */
				u8 raw[4096];
				struct {
					/* 1024 */
					r16 individualSlotControl[508];
					u8 junk0[1024 - 508*2];
					/* 512 */
					union {
						r16 reg[24];
						struct {// 400
							u16 : 6;
							u16 M4 : 1;
							u16 DB : 1;
							u16 VER: 4;
							u16 MVOL : 4;
							// 402
							u16 : 7;
							u16 RBL : 2;
							u16 RBP : 7;
							// 404
							u16 : 3;
							u16 OF : 1;
							u16 OE : 1;
							u16 IO : 1;
							u16 IF : 1;
							u16 IE : 1;
							u16 MIBUF : 8;
							// 406
							u16 : 8;
							u16 MOBUF : 8;
							// 408
							u16 MSLC : 5;
							u16 CA : 4;
							u16 : 7;
							// 40A
							u16 junk[8];
							// 412
							u16 DMEAL : 15;
							u16 : 1;
							// 414
							u16 DMEAH : 4;
							u16 DRGA : 11;
							u16 : 1;
							// 416
							u16 : 1;
							u16 GA : 1;
							u16 DI : 1;
							u16 EX : 1;
							u16 DTLG : 11;
							u16 : 1;
							// 418
							u16 : 5;
							u16 TACTL : 3;
							u16 TIMA : 8;
							// 41A
							u16 : 5;
							u16 TBCTL : 3;
							u16 TIMB : 8;
							// 41C
							u16 : 5;
							u16 TCCTL : 3;
							u16 TIMC : 8;
							// 41E
							u16 : 5;
							u16 SCIEB : 11;
							// 420
							u16 : 5;
							u16 SCIPD : 11;
							// 422
							u16 : 5;
							u16 SCIRE : 11;
							// 424
							u16 : 8;
							u16 SCILV0 : 8;
							// 426
							u16 : 8;
							u16 SCILV1 : 8;
							// 428
							u16 : 8;
							u16 SCILV2 : 8;
							// 42A
							u16 : 5;
							u16 MCIEB : 11;
							// 42C
							u16 : 5;
							u16 MCIPD : 11;
							// 42E
							u16 : 5;
							u16 MCIRE : 11;
						};
					} scsp;
					u8 junk1[512 - 24*2];
					/* 256 */
					u16 soundDataTrack[64];
					u8 junk2[256 - 64*2];
					/* 2048 */
					struct {
						r16 control[1010];
					} dsp;
					u8 junk3[2048 - 1010*2];
					/* 256 for 4k */
					u8 unknow[256];
				};
			} registers;
		};
		
	}; /* /union m68k */
	
} /* /namespace M68K */

#pragma pack(pop)

#ifdef __m68k__
	#define M68K_ADDRESS 0x0
#elif defined( __sh__ )
	#define M68K_ADDRESS 0x05A00000
#else
	#error "bad arch"
#endif

#define M68K_DRAM_SIZE (512*1024)

union M68K::m68k *m68k = (union M68K::m68k*)M68K_ADDRESS;

//void m68kHello(void) { *(u32*)&m68k->dram[ sizeof(m68k->dram) - 4 ] = 0xaabbccdd; }

void m68kUpload(u8*bin,u32 size){
	
	// enable the full 512KB dram
	m68k->registers.scsp.M4 = 1;
	// 16b dsp
	m68k->registers.scsp.DB = 0;
	// wait init
	//sleep(50);
	// upload bin
	memcpy((void*)m68k->dram,bin,size);
	// exec
	m68k->pc.address = (u32)m68k->dram;
}


/* ---- Sound driver mailbox (observed with the Saturn Bomberman driver, emulated 68000; sound RAM, SH-2 view 0x25A00000+) ----
 * The 68000 starts at SNDON (SMPC 0x06) from the vectors at 0 (SSP, PC); the game stops it (SNDOFF 0x07), uploads the driver and
 * restarts it.  The driver's main loop sleeps on SCIPD bit 6 (timer A), polls the eight command slots and logs each command.
 *   0x404  u32  pointer to the mailbox (0x700), read by the SH-2 side
 *   0x700  8 slots of 16 bytes: byte 0 = command (bit 7 = valid; low nibble = handler index), 2.. = arguments; the driver clears byte 0
 *   0x7A0  8 x u16 status per slot: playback position of the slot, derived from the CA monitor (0x408) - the game waits on it
 *   0x800  command log, 16-byte entries (256 B window, ring of 0x800 bytes), written by the driver; unused entries are 0xFF
 * Command 5 (0x85) starts a sound: it programs two slots (SA/LSA/LEA/OCT-FNS) and key-ons them through KYONEX. */
struct SoundSlot {   /* 0x20 bytes at 0x100000 + 0x20 * n (n < 32) */
	u16 : 3; u16 KYONEX : 1; u16 KYONB : 1; u16 SBCTL : 2; u16 SSCTL : 2; u16 LPCTL : 2; u16 PCM8B : 1; u16 SAH : 4;   /* +00 */
	u16 SAL;                                   /* +02 start address low */
	u16 LSA;                                   /* +04 loop start (samples) */
	u16 LEA;                                   /* +06 loop end: the slot stops here when LPCTL = 0, else jumps to LSA */
	u16 EG[2];                                 /* +08 envelope */
	u16 : 8; u16 OCT : 4; u16 : 2; u16 FNS : 10; /* +10 pitch: step = (1024 + FNS) << OCT (OCT signed) in 1/1024 sample */
	/* ... */
};
/* KYONEX: writing 1 latches KYONB of all slots at once (rising = start at SA, falling = release).  Reg 0x408: MSLC (bits 15-11)
 * selects the slot, CA (bits 10-7) reads back its current address in units of 4096 samples.  Timers A/B/C (0x418/41A/41C) count
 * 44.1 kHz samples (256 cycles of the 11.2896 MHz 68000) through a 2^TxCTL prescaler and set SCIPD/MCIPD bits 6/7/8 when TIMx
 * wraps from 0xFF; SCIRE (0x422) / MCIRE (0x42E) clear pending bits by writing 1; the 68000 level of a source is the bit n of
 * SCILV0 | SCILV1 << 1 | SCILV2 << 2.  MCIPD & MCIEB != 0 raises SCU source 6 (sound request, vector 0x46). */

#endif
