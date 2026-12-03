# Trifoil Tools 
(french version)

## Description des différents éléments

### Les différentes cartes

Il existe actuellement 3 types de cartes (pour l'instant, toutes sont implémentées sur la carte "Barrette Mainboard") :

- la carte **programmer** : elle sert à se connecter au bus RS485 depuis le port USB d'un ordinateur, afin de pouvoir reprogrammer les autres cartes ou de les déboguer, grâce à un patch PureData (Pd).
- la carte **barrette** : elle est connectée aux barrettes de capteurs effet Hall et au ruban LEDs. Elle représente un périphérique "passif", c'est à dire qu'elle ne prend aucune décision, elle se contente d'interfacer les capteurs effet Hall et le ruban LEDs sur le bus RS485.
- la carte **mainboard** : elle commande le moteur et les 4 lampes; son programme prend en charge la logique générale. Elle interroge les capteurs Hall de la barrette, prend les décisions, commande le moteur et les lampes, et met à jour l'affichage des LEDs de la barrette. Elle contient aussi les réglages utilisateur (vitesse moteur, intensité et vitesse de montée et descente des lampes).

### Le bus RS485

Le bus RS485 est constitué de 4 fils :

- `+` : l'alimentation batterie "12V" (max 14V)
- `0` : la masse
- `A` : le signal direct
- `B` : le signal inversé

Il porte une communication half-duplex asynchrone symétrique à 250 kbit/s.

Toutes les cartes sont reliées aux 4 fils, sauf la carte **programmer** qui n'a pas besoin d'être reliée au fil `+` puisqu'elle reçoit son alimentation de l'USB ; cette carte peut donc n'être reliée qu'aux fils `0`, `A` et `B`.

### Le patch PureData et le code source des cartes

L'ensemble du soft est contenu dans ce dépot <https://github.com/MetaluNetProjects/TrifoilTools>.
Pour l'installer, on peut soit passer par Git, soit télécharger l'archive de la version courante : <https://github.com/MetaluNetProjects/TrifoilTools/archive/refs/heads/main.zip>

Il faut aussi installer PureData (voir <https://puredata.info/downloads/pure-data>).

Le patch servant à déboguer et reprogrammer les cartes s'appelle `TrifoilTools/0main.pd`.


Pour pouvoir recompiler les firmwares des cartes, il faut installer la bibliothèque `Fraise-toolchain` pour PureData (menu `Outils`/`Installer des objets supplémentaires`, chercher "Fraise-toolchain", installer la dernière version).  
`Fraise-toolchain` n'est pas nécessaire pour seulement mettre à jour le firmware dans une carte, si le firmware est déjà compilé.


## Programmation des cartes

### Première installation

Si on part d'une carte neuve ("vierge"), il faut la placer en mode "bootloader USB" : maintenir le petit bouton blanc sur le Pico, et le brancher en USB sur l'ordinateur ; un nouveau "disque dur USB" va apparaître dans l'ordi, y copier l'image du bootloader+programme correspondant à la carte :

- pour la carte **programmer**, copier le fichier `TrifoilTools/programmer_fw/programmer_fw_usb_bootloader.uf2`
- pour **barrette**, copier le fichier `TrifoilTools/barrette/barrette_fw/barrette_fw_fraise_bootloader.uf2`
- pour **mainboard**, le fichier `TrifoilTools/mainboard/mainboard_fw/mainboard_fw_fraise_bootloader.uf2`

### Mise à jour

Si une carte a déjà été programmée une première fois, il n'est plus nécessaire de la connecter en USB (sauf la carte **programmer** bien sûr) : on peut la mettre à jour par le bus RS485, depuis le patch Pd.  
Pour cela, localiser le patch "fruit/fruit" correspondant à la carte qu'on veut mettre à jour, cliquer sur son bouton `utils`, et cliquer sur `PROGRAM`.

