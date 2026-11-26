
import requests
import time

ESP32 = "http://192.168.1.18/color"

def cambiar_color(color):
    try:
        respuesta = requests.get(
            ESP32,
            params={"c": color},
            timeout=3
        )
        print(respuesta.text)
    except requests.RequestException as error:
        print("Error de conexión:", error)

while True:
    cambiar_color("AZUL")
    time.sleep(1)

    cambiar_color("ROJO")
    time.sleep(1)

    cambiar_color("VERDE")
    time.sleep(1)

    cambiar_color("MORADO")
    time.sleep(1)
