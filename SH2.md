# Temporisation du SH‑2 sur Saturn

Les instructions conditionnelles sans slot de délai `BT` (opcode `89xx`)
et `BF` (`8Bxx`) coûtent trois cycles quand le saut est pris et un cycle
quand il ne l’est pas. Les boucles `DT` / `BF` du BIOS utilisent ce coût.
Les cycles écoulés alimentent les temporisateurs sur puce et les événements
vidéo. Les temps d’accès au bus peuvent s’ajouter au coût d’exécution.

Référence : [Renesas, SH‑1/SH‑2/SH‑DSP Software Manual, § 6.1.6](https://www.renesas.com/en/document/mas/sh-1sh-2sh-dsp-software-manual?r=1054696#page=153).

## Démarrage du SH‑2 esclave

Le maître peut installer la routine de démarrage de l’esclave avant `SSHON`
(`COMREG = $02`). La ROM de démarrage initialise l’esclave puis lui passe la main
à cette adresse. Le BIOS japonais v1.00 utilise le pointeur en RAM haute
`$06000250`. Le guide Sega indique `VBR = $06000400` et une pile initiale à
`$06001000`. `SINIT` déclenche une capture du FRT de l’esclave.

[Guide Sega du double CPU, § 4.3–4.4](https://antime.kapsi.fi/sega/files/ST-202-R1-120994.pdf#page=8)
