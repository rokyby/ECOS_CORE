🎮 Ecos Core
GameForge Studio · Release 0.1.0

Ecos Core es un prototipo de dispositivo interactivo basado en ESP32 que
busca ampliar la experiencia de los videojuegos mediante efectos de
iluminación RGB sincronizados con los eventos del juego.

El dispositivo crea su propia red Wi-Fi y permite acceder a un
videojuego web directamente desde un navegador, sin necesidad de
conexión a Internet. Mediante tres LEDs RGB, Ecos Core representa
diferentes estados y eventos del juego, ofreciendo una experiencia más
inmersiva.
✨ Características
- ESP32 como unidad de control principal.
- Punto de acceso Wi-Fi independiente.
- Videojuego web accesible desde un navegador.
- Funcionamiento local sin Internet.
- Tres LEDs RGB controlados independientemente.
- Efectos de iluminación vinculados a eventos del juego.
- Control de intensidad de los LEDs mediante PWM.
- Compatible con PC y dispositivos móviles conectados a la red del
  ESP32.
🧰 Hardware requerido
  Componente                                    Cantidad
  ESP32 DevKit / ESP32 WROOM                           1
LED RGB de ánodo común                               3
Resistencias de 220 Ω                                9
Protoboard                                           1
Cables Dupont                          Según necesidad
Cable USB de datos confiable                         1
Computador para cargar el firmware                   1
🔌 Conexiones de los LEDs
Los LEDs RGB utilizados son de ánodo común. El terminal común de
cada LED se conecta a 3.3 V. Cada canal de color debe conectarse al
GPIO correspondiente a través de su propia resistencia de 220 Ω.
Distribución de GPIO
  LED       Rojo (R)   Verde (G)   Azul (B)
  LED 1      GPIO 13     GPIO 23    GPIO 14
LED 2      GPIO 18     GPIO 19    GPIO 21
LED 3      GPIO 27     GPIO 26    GPIO 25
GPIO 23 reemplaza GPIO 12 para el canal verde del LED 1, evitando
depender de un pin de arranque sensible del ESP32.

Conexión por canal
- Terminal común (ánodo): 3.3 V.
- Cada pata de color: resistencia de 220 Ω en serie hacia su GPIO.
- No compartir una sola resistencia entre canales RGB.
📡 Red Wi-Fi
El ESP32 opera como punto de acceso local (SoftAP).

  Configuración          Valor
  Nombre de red (SSID)   ECOS_CORE
Contraseña             ecoscore123
Modo                   Punto de acceso (SoftAP)
IP del dispositivo     192.168.4.1
URL del juego          http://192.168.4.1
Internet               No necesario
🖥️ Instalación y puesta en marcha
1. Instalar Arduino IDE
Descarga Arduino IDE desde el sitio oficial:
https://www.arduino.cc/en/software
2. Instalar soporte para ESP32
En Arduino IDE, instala el paquete de placas ESP32 de Espressif Systems
desde el Administrador de placas. Selecciona la placa que corresponda al
hardware; en muchos ESP32 DevKit suele funcionar ESP32 Dev Module.
3. Abrir y revisar el firmware
Abre el sketch de Ecos Core. Antes de cargarlo, comprueba que:
- La tabla de GPIO coincide con el cableado.
- SSID y contraseña coinciden con la configuración deseada.
- El punto de acceso Wi-Fi se inicia.
- El servidor web escucha en el puerto 80.
- La ruta raíz / sirve la página del juego.
4. Cargar el firmware
1. Conecta el ESP32 al computador mediante un cable USB de datos
   confiable.
2. Selecciona el puerto COM correcto en Arduino IDE.
3. Selecciona la placa ESP32 correspondiente.
4. Carga el programa.
5. Abre el Monitor Serial a 115200 baudios si necesitas verificar
   el arranque.
5. Conectarse al dispositivo
1. En PC o teléfono, busca la red ECOS_CORE.
2. Conéctate con la contraseña ecosscore123.
3. Si el dispositivo advierte que la red no tiene Internet, elige
   permanecer conectado. Es normal: esta red es local.
6. Abrir el juego
Desde el dispositivo conectado a la red, abre un navegador y entra a:

http://192.168.4.1

El juego debe servirse desde el ESP32. No se requiere Internet para
jugar dentro de la red local.
💡 Sistema de iluminación
Los LEDs RGB se controlan por PWM, lo que permite ajustar la intensidad
de los canales de color. En los LEDs de ánodo común, el control de
salida es inverso: normalmente, una señal PWM más baja produce mayor
brillo.

Los efectos luminosos se utilizan para representar eventos del juego,
por ejemplo:

  Evento                   Efecto visual previsto
  Inicio                   Azul
Recolección de energía   Verde
Daño                     Destello rojo
Carga                    Cian progresivo
Pausa                    Naranja
Victoria                 Verde
Derrota                  Rojo
Estado especial          Combinaciones de RGB

Los colores y animaciones se pueden ajustar desde el firmware.
🎮 Ecos del Abismo
Ecos del Abismo es el videojuego web de demostración que acompaña a Ecos
Core. Es una experiencia arcade de supervivencia que utiliza controles
de teclado y controles táctiles para dispositivos móviles.

La experiencia contempla:
- Control de una nave.
- Enemigos y obstáculos.
- Recolección de cristales de energía.
- Sistema de vidas y puntuación.
- Temporizador.
- Eventos del juego que activan respuestas luminosas del dispositivo.
🛠️ Solución de problemas
El ESP32 se reinicia
- Prueba un cable USB de datos confiable.
- Revisa que el puerto USB suministre alimentación estable.
- Inspecciona el circuito para detectar cortocircuitos.
- Revisa el cableado de LEDs y resistencias.
- Evita utilizar GPIO 12 para el LED 1 en esta configuración.
La red ECOS_CORE no aparece
- Reinicia el ESP32.
- Verifica que el firmware se haya cargado.
- Abre el Monitor Serial a 115200 baudios.
- Confirma que el código inicia el modo SoftAP.
El dispositivo conecta, pero el juego no abre
- Confirma que estás conectado a ECOS_CORE.
- Escribe la URL completa http://192.168.4.1.
- Comprueba que el servidor web esté iniciado y que la ruta /
  entregue el HTML.
Los LEDs no encienden o muestran colores incorrectos
- Confirma que los LEDs sean de ánodo común.
- Revisa el terminal común conectado a 3.3 V.
- Comprueba las nueve resistencias (una por canal).
- Verifica la tabla de pines y la polaridad de cada LED.
⚠️ Seguridad y recomendaciones
- Desconecta el USB antes de modificar el cableado.
- Utiliza una resistencia por canal RGB.
- No conectes LEDs directamente a los GPIO sin limitar la corriente.
- No conectes 5 V a los GPIO del ESP32.
- Utiliza una alimentación USB estable.
- El prototipo está pensado para demostración y experimentación; no es
  un producto comercial certificado.
