# Skins (cosmetic hero costumes)

`gran_salon/<hero>/`: the user's Gran Salón set (7 combat poses + 6 walk frames per hero, RGBA PNG).
256x256 canvas, feet pivot (128,231) for most heroes; Lancer, Necromancer and Runesmith use a
320x288 canvas with pivot (154,253). File suffixes differ (`_grand_hall`, `_gran_salon`, `_butler`).
The Swordsman ("butler") files are kept but NOT embedded yet: his special pose needs a clearer
silhouette, so his skin shows "Coming soon!" in the game.
`art/tools/add_skins.py` turns these into `hero_<hero>_gs_<pose>` and `walk_<hero>_gs_<n>` pictures.
