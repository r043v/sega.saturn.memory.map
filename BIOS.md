# Services de la ROM de démarrage Saturn

## Zone système laissée par le BIOS avant l'IP

| Adresse en RAM haute | Contenu observé (comparaison Yabause, BIOS réel, au passage au jeu) |
| --- | --- |
| `$06000C00` (256 octets) | Copie des 256 premiers octets de données utilisateur du secteur 0 du disque : `SEGA SEGASATURN `, fabricant, produit, version, date, périphériques, zones, taille et entrée de l'IP |

Un démarrage sans BIOS doit reproduire cette copie.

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

Dans le rejeu HLE de NiGHTS USA RE, l’appel avec PR = $060056E0
passe par `SetDate` (index 10, décalage $28). Le modèle lit en R4
l’adresse de cinq octets binaires (année depuis 1980, mois, jour,
heure, minute) et renvoie en R0 les minutes depuis le 1er janvier
1980 à minuit. Les adresses des routines HLE sont propres à l’émulateur.

[Manuel Sega des bibliothèques système, bibliothèque BUP](https://antime.kapsi.fi/sega/files/ST-162-R1-092994.pdf#page=46)

La mémoire interne de 32 Kio occupe les octets impairs de la fenêtre
`$00180000–$0018FFFF` (`$20180000` en accès non caché). Le formatage
observé écrit quatre fois la chaîne ASCII `BackUpRam Format` dans le
premier bloc de 64 octets et met le reste à zéro. Sur une mémoire vide
formatée, `BUP_Stat` renvoie 512 blocs de 64 octets, dont 510 libres, et
29 550 octets disponibles. Une mémoire vierge renvoie `BUP_UNFORMAT` (2).

Saturn Bomberman (US) appelle, sur la mémoire formatée vide, `BUP_Dir` (index 7 de la table) avant d'afficher son
menu. Sans fichier, `BUP_Dir` renvoie 0 ; `Read`, `Delete` et `Verify` d'un nom absent renvoient 5.

## Vecteurs d'interruption

Le vecteur de service `$06000310` pointe sur `SYS_SETSINT`. Un
gestionnaire nul rétablit le vecteur par défaut, lu dans la ROM à
`$20000600 + 4 × numéro` avec le BIOS japonais v1.00. La valeur est
écrite à `VBR + 4 × numéro`. Par exemple, pour la fin de DMA SCU de
niveau 0 (vecteur `$4B`), la valeur par défaut est `$0600087C`.

[Manuel Sega des bibliothèques système, SYS_SETSINT](https://antime.kapsi.fi/sega/files/ST-162-R1-092994.pdf#page=13)
