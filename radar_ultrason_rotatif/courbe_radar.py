# Courbe en direct du radar à ultrasons.
# Lit les lignes "angle,distance" envoyées par l'Arduino sur la liaison série
# et trace la distance mesurée en fonction de l'angle du servomoteur, dans un
# demi-cercle façon écran radar : le capteur est au centre.
#
# Dépendances : pip install pyserial matplotlib
# Lancement   : python radar_ultrason_rotatif/courbe_radar.py
# Arrêt       : fermer la fenêtre du graphique.
#
# Le moniteur série doit être fermé, sinon le port est occupé.

import math

import matplotlib.pyplot as plt
import serial

PORT = "COM9"
BAUDS = 115200  # doit rester identique à Serial.begin() dans main.ino

# Mêmes limites que dans main.ino
ANGLE_MIN = 0
ANGLE_MAX = 180

# Hauteur de l'axe des distances, en cm (le HC-SR04 porte à environ 4 m)
DISTANCE_MAX = 400

# Temps entre deux rafraîchissements du graphique, en secondes
PAUSE = 0.05


def lire_mesure(ligne):
    """Transforme une ligne "angle,distance" en deux entiers.
    Renvoie None si la ligne est incomplète ou illisible."""
    try:
        angle, distance = ligne.decode("ascii").strip().split(",")
        return int(angle), int(distance)
    except ValueError:
        return None


def main():
    # Dernière distance connue pour chaque angle
    mesures = {}

    plt.ion()  # mode interactif : la fenêtre se met à jour sans bloquer
    # Repère polaire : l'angle tourne autour du centre, la distance s'en éloigne
    figure, axe = plt.subplots(subplot_kw={"projection": "polar"})
    (courbe,) = axe.plot([], [], marker=".")
    # Rayon rouge qui montre où pointe le capteur
    (position,) = axe.plot([], [], color="red", linestyle="--")
    # On ne garde que le demi-cercle balayé par le servomoteur
    axe.set_thetamin(ANGLE_MIN)
    axe.set_thetamax(ANGLE_MAX)
    axe.set_ylim(0, DISTANCE_MAX)
    axe.set_title("Radar à ultrasons (distance en cm)")
    axe.grid(True)

    # Ouvrir le port redémarre la Mega : le balayage repart de 0 degré
    with serial.Serial(PORT, BAUDS, timeout=1) as port:
        # On continue tant que la fenêtre du graphique est ouverte
        while plt.fignum_exists(figure.number):
            # On lit toutes les lignes déjà arrivées
            while port.in_waiting:
                mesure = lire_mesure(port.readline())
                if mesure is None:
                    continue
                angle, distance = mesure
                # Une distance de 0 veut dire "pas d'écho" : on laisse un trou
                mesures[angle] = distance if distance > 0 else math.nan
                # Le repère polaire travaille en radians
                direction = math.radians(angle)
                position.set_data([direction, direction], [0, DISTANCE_MAX])

            angles = sorted(mesures)
            courbe.set_data(
                [math.radians(a) for a in angles],
                [mesures[a] for a in angles],
            )
            plt.pause(PAUSE)


if __name__ == "__main__":
    main()
