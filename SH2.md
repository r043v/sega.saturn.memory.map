# Temporisation du SH‑2 sur Saturn

Les instructions conditionnelles sans slot de délai `BT` (opcode `89xx`)
et `BF` (`8Bxx`) coûtent trois cycles quand le saut est pris et un cycle
quand il ne l’est pas. Les boucles `DT` / `BF` du BIOS utilisent ce coût.
Les cycles écoulés alimentent les temporisateurs sur puce et les événements
vidéo. Les temps d’accès au bus peuvent s’ajouter au coût d’exécution.

Référence : [Renesas, SH‑1/SH‑2/SH‑DSP Software Manual, § 6.1.6](https://www.renesas.com/en/document/mas/sh-1sh-2sh-dsp-software-manual?r=1054696#page=153).

## Activation du DMAC

Le bit 0 (DE) de CHCR0 ($FFFFFF8C) ou CHCR1 ($FFFFFF9C) arme le canal.
Le bit 1 (TE) indique la fin du transfert. DMAOR ($FFFFFFB0) porte
l’autorisation globale DME au bit 0. Quand DME passe à 1, réexaminer
les deux canaux déjà armés en tenant compte des requêtes et des erreurs.

Dans le rejeu de NiGHTS USA RE, le jeu arme le canal 1 avant d’écrire
DMAOR puis attend à $0602B538 tant que (CHCR1 & 3) vaut 1.

## Démarrage du SH‑2 esclave

Le maître peut installer la routine de démarrage de l’esclave avant `SSHON`
(`COMREG = $02`). La ROM de démarrage initialise l’esclave puis lui passe la main
à cette adresse. Le BIOS japonais v1.00 utilise le pointeur en RAM haute
`$06000250`. Le guide Sega indique `VBR = $06000400` et une pile initiale à
`$06001000`. Une écriture à `$01000000` (`$21000000`, « MINIT ») déclenche la capture du FRT de l’esclave, une écriture à `$01800000` celle du maître (observé : le maître de Saturn Bomberman réveille ainsi la file de travaux de l’esclave).

[Guide Sega du double CPU, § 4.3–4.4](https://antime.kapsi.fi/sega/files/ST-202-R1-120994.pdf#page=8)

## Vecteurs des temporisateurs sur puce

Le BIOS japonais v1.00 initialise sur le maître les octets `$FFFFFE66`
à `$FFFFFE68` à `$64`, `$65`, `$66`. Il s'agit, dans l'ordre, des
vecteurs FRT de capture, de comparaison et de débordement (VCRC et VCRD).
Le vecteur d'interruption du watchdog est `$68` dans l'octet haut de
VCRWDT à `$FFFFFEE4`. Ces valeurs font partie de l'état transmis au
jeu. Bomberman configure TIER et IPRB avant de s'appuyer sur le vecteur
de comparaison hérité du BIOS.

## Accès de données non alignés : erreur d'adresse CPU (vecteur 9)

Une lecture ou écriture de données 16/32 bits à une adresse non alignée ne
halt pas le CPU et ne modifie pas le résultat observable du bus : l'accès est
effectué à l'adresse alignée (les bits bas sont ignorés par le bus) et le SH-2
prend une exception d'erreur d'adresse CPU à la frontière de l'instruction,
avant toute interruption. Le vecteur est 9 (VBR + `$24`) : SR puis le PC de
l'instruction fautive sont empilés, I LEVEL passe à 15 et l'instruction est
reprise (ou réparée) après le `RTE` — sémantique Mednafen/Saturnus, retrouvée
en rejouant Clockwork Knight (le titre enchaîne sur un `mov.l` non aligné à
`$0600ECFA` ; le jeu installe sa table de vecteurs en WRAM haute avec le
vecteur 9 sur son handler à `$060032E4`).

Divergences d'oracles observées sur ce point : Saturnus/Mednafen aligne
l'accès et lève l'exception ; Ymir aligne l'accès sans lever d'exception
(TODO dans son code) ; Yabause effectue l'accès brut octet par octet sans
exception. Les transferts DMA qui soulèvent le cas sont une erreur d'adresse
DMA propre (non modélisée côté m0boy : le transfert halte).

Référence : [Renesas SH7604 manual, exceptions « address error »](https://antime.kapsi.fi/sega/files/SH7604.pdf).
