# Temporisation du SH‑2 sur Saturn

Les instructions conditionnelles sans slot de délai `BT` (opcode `89xx`)
et `BF` (`8Bxx`) coûtent trois cycles quand le saut est pris et un cycle
quand il ne l’est pas. Les boucles `DT` / `BF` du BIOS utilisent ce coût.
Les cycles écoulés alimentent les temporisateurs sur puce et les événements
vidéo. Les temps d’accès au bus peuvent s’ajouter au coût d’exécution.

Référence : [Renesas, SH‑1/SH‑2/SH‑DSP Software Manual, § 6.1.6](https://www.renesas.com/en/document/mas/sh-1sh-2sh-dsp-software-manual?r=1054696#page=153).
