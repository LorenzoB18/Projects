import json
from urllib.request import urlopen

saisons = ["2021-22", "2022-23", "2023-24", "2024-25", "2025-26"]

for saison in saisons:
    # 1. Telecharger les matchs de la saison
    url = "https://raw.githubusercontent.com/openfootball/football.json/master/" + saison + "/fr.1.json"
    matchs = json.load(urlopen(url))["matches"]

    # 2. Remettre les compteurs a zero
    victoires = 0
    nuls = 0
    defaites = 0
    buts_marques = 0
    encaisses_1 = 0  # buts encaisses en 1re mi-temps
    encaisses_2 = 0  # buts encaisses en 2e mi-temps

    # 3. Regarder chaque match
    for match in matchs:
        if "Marseille" not in match["team1"] + match["team2"]:
            continue  # match sans l'OM : on passe au suivant

        fin = match["score"]["ft"]                 # score final
        pause = match["score"].get("ht", [0, 0])   # mi-temps (absente quand le match finit 0-0)

        if "Marseille" in match["team1"]:  # l'OM joue a domicile
            buts_om = fin[0]
            buts_adversaire = fin[1]
            adversaire_pause = pause[1]
        else:                              # l'OM joue a l'exterieur
            buts_om = fin[1]
            buts_adversaire = fin[0]
            adversaire_pause = pause[0]

        if buts_om > buts_adversaire:
            victoires += 1
        elif buts_om == buts_adversaire:
            nuls += 1
        else:
            defaites += 1

        buts_marques += buts_om
        encaisses_1 += adversaire_pause
        encaisses_2 += buts_adversaire - adversaire_pause

    # 4. Afficher les resultats de la saison
    total = encaisses_1 + encaisses_2
    print("=== OM", saison, "===")
    print("Victoires :", victoires)
    print("Nuls :", nuls)
    print("Defaites :", defaites)
    print("Points :", victoires * 3 + nuls)
    print("Buts marques :", buts_marques)
    print("Buts encaisses en 1re mi-temps :", encaisses_1)
    print("Buts encaisses en 2e mi-temps :", encaisses_2)
    print("Part en 2e mi-temps :", round(encaisses_2 / total * 100), "%")
    print()
    