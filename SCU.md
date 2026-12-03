# SCU — DMA

`D0C` (`$25FE0008`, bits 19–0) contient le nombre d’octets du DMA de
niveau 0. Le contrôleur transfère normalement des mots de 32 bits. Le
manuel décrit des accès à l’octet aux extrémités d’un transfert lorsque
les adresses ne tombent pas sur une frontière de mot de 32 bits.
[Manuel SCU Sega, §2.1 et §3.1](https://antime.kapsi.fi/sega/files/ST-097-R5-072694.pdf#page=32).

Trace m0boy, Saturn Bomberman US, PC `$0606CFE6` à `$0606D0EC` :
`D0R=$25818000` (port de données CD), `D0W=$06098E50`,
`D0C=$11`, `D0AD=$02` (source fixe, destination +4),
`D0MD=$07`, `D0EN=$101`. Cette demande inclut un dernier octet
après quatre mots complets.
