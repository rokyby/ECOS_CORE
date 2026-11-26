import random
import threading
import queue
import time

import pygame
import requests

# ------------------------------------------------------------
# ECOS DEL ABISMO + ECOS CORE
# Cambia esta IP si la direccion del ESP32 cambia.
# ------------------------------------------------------------
ESP32_URL = "http://192.168.1.18/color"

ANCHO = 800
ALTO = 600
DURACION_PARTIDA = 30  # segundos para ganar
FPS = 60

# Colores
FONDO = (10, 13, 28)
BLANCO = (235, 240, 255)
AZUL = (65, 145, 255)
CIAN = (40, 230, 220)
ROJO = (240, 65, 75)
MORADO = (170, 85, 255)
VERDE = (80, 230, 120)
GRIS = (100, 110, 135)


# ------------------------------------------------------------
# COMUNICACION CON EL ESP32
# Se envia en un hilo separado para que el juego no se congele
# mientras espera la respuesta del ESP32.
# ------------------------------------------------------------
cola_led = queue.Queue(maxsize=1)


def cambiar_led(color):
    """Solicita un cambio de color sin detener el videojuego."""
    try:
        if cola_led.full():
            try:
                cola_led.get_nowait()
                cola_led.task_done()
            except queue.Empty:
                pass
        cola_led.put_nowait(color)
    except queue.Full:
        pass


def trabajador_led():
    while True:
        color = cola_led.get()
        if color is None:
            cola_led.task_done()
            break
        try:
            requests.get(
                ESP32_URL,
                params={"c": color},
                timeout=1.5
            )
        except requests.RequestException:
            # El juego sigue funcionando aunque el ESP32 se desconecte.
            pass
        finally:
            cola_led.task_done()


hilo_led = threading.Thread(target=trabajador_led, daemon=True)
hilo_led.start()


# ------------------------------------------------------------
# INICIALIZACION DE PYGAME
# ------------------------------------------------------------
pygame.init()
pantalla = pygame.display.set_mode((ANCHO, ALTO))
pygame.display.set_caption("Ecos del Abismo - Ecos Core")
reloj = pygame.time.Clock()

fuente = pygame.font.SysFont("consolas", 25)
fuente_grande = pygame.font.SysFont("consolas", 48, bold=True)
fuente_pequena = pygame.font.SysFont("consolas", 18)


def dibujar_texto(texto, fuente_usada, color, x, y, centrado=False):
    imagen = fuente_usada.render(texto, True, color)
    rect = imagen.get_rect()
    if centrado:
        rect.center = (x, y)
    else:
        rect.topleft = (x, y)
    pantalla.blit(imagen, rect)


def nueva_partida():
    jugador = pygame.Rect(ANCHO // 2 - 19, ALTO - 85, 38, 38)
    enemigos = []
    objetos = []
    vidas = 3
    puntos = 0
    inicio = time.time()
    ultimo_enemigo = 0
    ultimo_objeto = time.time()
    ultimo_golpe = 0
    estado = "jugando"
    cambiar_led("AZUL")
    return (jugador, enemigos, objetos, vidas, puntos, inicio,
            ultimo_enemigo, ultimo_objeto, ultimo_golpe, estado)


(jugador, enemigos, objetos, vidas, puntos, inicio,
 ultimo_enemigo, ultimo_objeto, ultimo_golpe, estado) = nueva_partida()

ejecutando = True

while ejecutando:
    dt = reloj.tick(FPS) / 1000.0
    ahora = time.time()

    # -------------------- EVENTOS --------------------
    for evento in pygame.event.get():
        if evento.type == pygame.QUIT:
            ejecutando = False

        if evento.type == pygame.KEYDOWN:
            if evento.key == pygame.K_ESCAPE:
                ejecutando = False

            if estado in ("victoria", "derrota") and evento.key == pygame.K_r:
                (jugador, enemigos, objetos, vidas, puntos, inicio,
                 ultimo_enemigo, ultimo_objeto, ultimo_golpe, estado) = nueva_partida()

    teclas = pygame.key.get_pressed()

    if estado == "jugando":
        # -------------------- MOVIMIENTO --------------------
        velocidad = 330
        if teclas[pygame.K_LEFT] or teclas[pygame.K_a]:
            jugador.x -= int(velocidad * dt)
        if teclas[pygame.K_RIGHT] or teclas[pygame.K_d]:
            jugador.x += int(velocidad * dt)
        if teclas[pygame.K_UP] or teclas[pygame.K_w]:
            jugador.y -= int(velocidad * dt)
        if teclas[pygame.K_DOWN] or teclas[pygame.K_s]:
            jugador.y += int(velocidad * dt)

        jugador.clamp_ip(pantalla.get_rect())

        # -------------------- APARICION DE ENEMIGOS --------------------
        if ahora - ultimo_enemigo > 0.75:
            ancho_enemigo = random.randint(25, 48)
            x = random.randint(0, ANCHO - ancho_enemigo)
            velocidad_enemigo = random.randint(180, 290) + puntos * 2
            enemigos.append({
                "rect": pygame.Rect(x, -50, ancho_enemigo, ancho_enemigo),
                "velocidad": velocidad_enemigo
            })
            ultimo_enemigo = ahora

        # -------------------- APARICION DE OBJETOS --------------------
        if ahora - ultimo_objeto > 6:
            x = random.randint(25, ANCHO - 45)
            objetos.append(pygame.Rect(x, -30, 22, 22))
            ultimo_objeto = ahora

        # -------------------- ACTUALIZAR ENEMIGOS --------------------
        for enemigo in enemigos[:]:
            enemigo["rect"].y += int(enemigo["velocidad"] * dt)

            if enemigo["rect"].top > ALTO:
                enemigos.remove(enemigo)
                puntos += 1
                continue

            if jugador.colliderect(enemigo["rect"]) and ahora - ultimo_golpe > 1:
                enemigos.remove(enemigo)
                vidas -= 1
                ultimo_golpe = ahora
                cambiar_led("ROJO")

                if vidas <= 0:
                    estado = "derrota"
                    cambiar_led("MORADO")

        # -------------------- ACTUALIZAR OBJETOS --------------------
        for objeto in objetos[:]:
            objeto.y += int(190 * dt)
            if objeto.top > ALTO:
                objetos.remove(objeto)
            elif jugador.colliderect(objeto):
                objetos.remove(objeto)
                puntos += 5
                cambiar_led("CIAN")

        # Volver al azul despues de un efecto breve, si no hubo otro evento.
        if ahora - ultimo_golpe > 0.65 and vidas > 0:
            # No envia peticiones continuamente: solo cuando se recoge un objeto
            # o se recibe daño se cambia el color de nuevo en el siguiente evento.
            pass

        tiempo_transcurrido = ahora - inicio
        if estado == "jugando" and tiempo_transcurrido >= DURACION_PARTIDA:
            estado = "victoria"
            cambiar_led("VERDE")

    # -------------------- DIBUJO --------------------
    pantalla.fill(FONDO)

    # Estrellas decorativas
    for i in range(45):
        x = (i * 137 + 31) % ANCHO
        y = (i * 83 + 17) % ALTO
        pygame.draw.circle(pantalla, (35, 43, 70), (x, y), 1)

    if estado == "jugando":
        # Jugador
        pygame.draw.rect(pantalla, AZUL, jugador, border_radius=8)
        pygame.draw.rect(pantalla, CIAN, jugador, 2, border_radius=8)

        # Enemigos
        for enemigo in enemigos:
            pygame.draw.rect(pantalla, ROJO, enemigo["rect"], border_radius=6)

        # Objetos
        for objeto in objetos:
            pygame.draw.circle(pantalla, CIAN, objeto.center, 12)
            pygame.draw.circle(pantalla, BLANCO, objeto.center, 5)

        tiempo_restante = max(0, DURACION_PARTIDA - int(ahora - inicio))
        dibujar_texto(f"VIDAS: {vidas}", fuente, BLANCO, 20, 18)
        dibujar_texto(f"PUNTOS: {puntos}", fuente, BLANCO, 210, 18)
        dibujar_texto(f"TIEMPO: {tiempo_restante}", fuente, BLANCO, 440, 18)
        dibujar_texto("Muevete con WASD o las flechas", fuente_pequena, GRIS, 20, ALTO - 30)

        # Barra de tiempo
        pygame.draw.rect(pantalla, (45, 50, 75), (20, 58, ANCHO - 40, 8), border_radius=4)
        progreso = min(1, (ahora - inicio) / DURACION_PARTIDA)
        pygame.draw.rect(pantalla, AZUL, (20, 58, int((ANCHO - 40) * progreso), 8), border_radius=4)

    elif estado == "victoria":
        dibujar_texto("¡VICTORIA!", fuente_grande, VERDE, ANCHO // 2, 220, True)
        dibujar_texto(f"Sobreviviste. Puntos: {puntos}", fuente, BLANCO, ANCHO // 2, 290, True)
        dibujar_texto("Pulsa R para volver a jugar o ESC para salir",
                      fuente_pequena, GRIS, ANCHO // 2, 355, True)

    elif estado == "derrota":
        dibujar_texto("GAME OVER", fuente_grande, MORADO, ANCHO // 2, 220, True)
        dibujar_texto(f"Puntuacion: {puntos}", fuente, BLANCO, ANCHO // 2, 290, True)
        dibujar_texto("Pulsa R para volver a jugar o ESC para salir",
                      fuente_pequena, GRIS, ANCHO // 2, 355, True)

    pygame.display.flip()

# Apagar el LED al cerrar y terminar Pygame.
cambiar_led("APAGAR")
time.sleep(0.15)
try:
    if cola_led.full():
        cola_led.get_nowait()
        cola_led.task_done()
    cola_led.put_nowait(None)
except queue.Full:
    pass

pygame.quit()
