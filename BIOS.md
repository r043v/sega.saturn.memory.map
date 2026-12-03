# Services de la ROM de démarrage Saturn

## Bibliothèque de sauvegarde (BUP)

| Adresse en RAM haute | Contenu observé avec le BIOS japonais v1.00 |
| --- | --- |
| `$06000354` | Pointeur vers la table BUP installée par l'initialisation |
| `$06000358` | Pointeur vers `BUP_Init` (`$0007D600`) |
| `$0600035C` | Pointeur vers la routine de décompression appelée par `BUP_Init` (`$0007D660`) |

`BUP_Init` reçoit en R4 l'adresse de déploiement, en R5 celle de la zone
de travail, qui reçoit la table des fonctions, et en R6 un tableau de trois
`BupConfig`. Chaque entrée a deux mots de 16 bits, identifiant d'unité et
nombre de partitions. Pour la mémoire interne l'identifiant vaut 1 et le
nombre de partitions vaut 1. Un identifiant nul signale un périphérique
absent. Avec le BIOS japonais v1.00, sans cartouche ni périphérique série,
les entrées observées sont `(1,1), (0,1), (0,0)`.

La table contient douze pointeurs de 32 bits. Dans l'ordre observé dans la
routine déployée par le BIOS, elle commence par l'adresse de déploiement,
puis contient `SelPart`, `Format`, `Stat`, `Write`, `Read`, `Delete`,
`Dir`, `Verify`, `GetDate`, `SetDate`, suivis d'un pointeur interne.

[Manuel Sega des bibliothèques système, bibliothèque BUP](https://antime.kapsi.fi/sega/files/ST-162-R1-092994.pdf#page=46)
