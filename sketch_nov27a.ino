
#include <WiFi.h>
#include <WebServer.h>

// ==========================================
// ECOS CORE - WIFI
// ==========================================
const char* ssid = "ECOS_CORE";
const char* password = "ecoscore123";

IPAddress local_IP(192, 168, 4, 1);
IPAddress gateway(192, 168, 4, 1);
IPAddress subnet(255, 255, 255, 0);

WebServer server(80);

// ==========================================
// RGB: LED 1, LED 2, LED 3
// ==========================================
const int pines[3][3] = {
  {13, 23, 14},
  {18, 19, 21},
  {27, 26, 25}
};

// ==========================================
// RGB ANODO COMUN
// Intensidad 0-255
// ==========================================
void colorLED(int led, int r, int g, int b) {
  analogWrite(pines[led][0], 255 - r);
  analogWrite(pines[led][1], 255 - g);
  analogWrite(pines[led][2], 255 - b);
}

void todos(int r, int g, int b) {
  for (int i = 0; i < 3; i++) {
    colorLED(i, r, g, b);
  }
}

void apagarTodo() {
  todos(0, 0, 0);
}

// ==========================================
// EFECTOS NO BLOQUEANTES
// ==========================================
String efecto = "apagado";
unsigned long efectoInicio = 0;
unsigned long ultimoCambio = 0;
int fase = 0;
int brilloCarga = 0;

void establecerEfecto(String nombre) {
  efecto = nombre;
  efectoInicio = millis();
  ultimoCambio = 0;
  fase = 0;
  brilloCarga = 0;

  if (nombre == "inicio") {
    todos(0, 0, 120);
  }
  else if (nombre == "enemigo") {
    todos(255, 0, 0);
  }
  else if (nombre == "danio") {
    todos(255, 0, 0);
  }
  else if (nombre == "energia") {
    todos(0, 255, 0);
  }
  else if (nombre == "victoria") {
    todos(0, 255, 0);
  }
  else if (nombre == "derrota") {
    todos(255, 0, 0);
  }
  else if (nombre == "pausa") {
    todos(255, 120, 0);
  }
  else if (nombre == "cian") {
    todos(0, 255, 255);
  }
  else if (nombre == "morado") {
    todos(180, 0, 255);
  }
  else if (nombre == "apagado") {
    apagarTodo();
  }
  else if (nombre == "carga") {
    apagarTodo();
  }
}

void actualizarEfectos() {
  unsigned long ahora = millis();

  // Destello de dano
  if (efecto == "danio") {
    if (ahora - ultimoCambio >= 120) {
      ultimoCambio = ahora;
      fase++;

      if (fase % 2 == 0) todos(255, 0, 0);
      else apagarTodo();

      if (fase >= 6) {
        efecto = "apagado";
        apagarTodo();
      }
    }
  }

  // Carga progresiva de tres LEDs
  if (efecto == "carga") {
    if (ahora - ultimoCambio >= 15) {
      ultimoCambio = ahora;
      brilloCarga += 4;

      if (brilloCarga > 255) {
        brilloCarga = 0;
        fase++;
      }

      for (int i = 0; i < 3; i++) {
        if (i < fase) {
          colorLED(i, 0, 255, 255);
        }
        else if (i == fase && fase < 3) {
          colorLED(i, 0, brilloCarga, brilloCarga);
        }
        else {
          colorLED(i, 0, 0, 0);
        }
      }

      if (fase >= 3) {
        todos(0, 255, 255);
        efecto = "cian";
      }
    }
  }
}

// ==========================================
// JUEGO ECOS DEL ABISMO
// ==========================================
const char juego[] PROGMEM = R"ECOSHTML(
<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>Ecos del Abismo</title>

<style>
* { box-sizing:border-box; }

body {
  margin:0;
  background:#070b13;
  color:#eafaff;
  font-family:Arial,Helvetica,sans-serif;
  text-align:center;
  user-select:none;
}

header {
  padding:15px 5px 5px;
}

h1 {
  margin:5px;
  font-size:24px;
  letter-spacing:4px;
  color:#00e5ff;
  text-shadow:0 0 15px #00aaff;
}

.subtitle {
  color:#8295ad;
  font-size:12px;
  letter-spacing:3px;
}

#stats {
  display:flex;
  justify-content:space-around;
  max-width:480px;
  margin:12px auto;
  padding:10px;
  color:#00e5ff;
  font-weight:bold;
}

.stat {
  min-width:75px;
}

#game {
  display:block;
  width:min(94vw,420px);
  height:auto;
  aspect-ratio:420/600;
  margin:auto;
  background:#08111d;
  border:2px solid #17405a;
  border-radius:12px;
  box-shadow:0 0 25px #00a5cc22;
  touch-action:none;
}

#message {
  min-height:25px;
  color:#8deeff;
  margin:8px;
  font-size:14px;
}

.controls {
  display:grid;
  grid-template-columns:repeat(3,68px);
  grid-template-rows:repeat(2,58px);
  justify-content:center;
  gap:5px;
  margin:10px auto;
}

.controls button {
  border:1px solid #17617c;
  background:#102535;
  color:#00e5ff;
  font-size:25px;
  border-radius:12px;
  touch-action:none;
}

.controls button:active {
  background:#00a8cc;
  color:white;
}

#up { grid-column:2; grid-row:1; }
#left { grid-column:1; grid-row:2; }
#down { grid-column:2; grid-row:2; }
#right { grid-column:3; grid-row:2; }

#start {
  background:#00bfd8;
  color:#07131c;
  border:0;
  border-radius:12px;
  padding:15px 32px;
  font-weight:bold;
  font-size:16px;
  margin:8px;
}

#start:active {
  transform:scale(.96);
}

footer {
  padding:12px;
  font-size:11px;
  color:#50677e;
}
</style>
</head>

<body>

<header>
  <h1>ECOS DEL ABISMO</h1>
  <div class="subtitle">ECOS CORE SYSTEM</div>
</header>

<div id="stats">
  <div class="stat">VIDAS<br><span id="lives">3</span></div>
  <div class="stat">ENERGIA<br><span id="energy">0</span>%</div>
  <div class="stat">TIEMPO<br><span id="time">45</span></div>
  <div class="stat">PUNTOS<br><span id="score">0</span></div>
</div>

<canvas id="game" width="420" height="600"></canvas>

<div id="message">Sobrevive y recolecta energía</div>

<button id="start" onclick="startGame()">INICIAR PARTIDA</button>

<div class="controls">
  <button id="up">▲</button>
  <button id="left">◀</button>
  <button id="down">▼</button>
  <button id="right">▶</button>
</div>

<footer>
  ESP32 LOCAL SYSTEM · ECOS CORE
</footer>

<script>
const canvas = document.getElementById("game");
const ctx = canvas.getContext("2d");

let player = {x:210, y:520, size:14, speed:4};
let enemies = [];
let crystals = [];

let keys = {};
let lives = 3;
let energy = 0;
let score = 0;
let seconds = 45;
let playing = false;

let lastTime = 0;
let enemyTimer = 0;
let crystalTimer = 0;
let invulnerable = 0;
let gameLoopId = 0;

// Comunicacion con los LED del ESP32
function eventLED(e) {
  fetch("/event?e=" + e).catch(()=>{});
}

// Fondo estrellado
let stars = Array.from({length:65},()=>({
  x:Math.random()*420,
  y:Math.random()*600,
  s:Math.random()*2+1
}));

function background() {
  ctx.fillStyle="#08111e";
  ctx.fillRect(0,0,420,600);

  for(let s of stars) {
    ctx.fillStyle="#29475d";
    ctx.fillRect(s.x,s.y,s.s,s.s);
  }

  // Lineas decorativas
  ctx.strokeStyle="#0d2738";
  ctx.lineWidth=1;
  for(let y=0;y<600;y+=50) {
    ctx.beginPath();
    ctx.moveTo(0,y);
    ctx.lineTo(420,y);
    ctx.stroke();
  }
}

// Nave del jugador
function drawPlayer() {
  ctx.save();
  ctx.translate(player.x,player.y);

  ctx.shadowBlur=15;
  ctx.shadowColor="#00eaff";
  ctx.fillStyle="#00eaff";

  ctx.beginPath();
  ctx.moveTo(0,-18);
  ctx.lineTo(14,14);
  ctx.lineTo(0,8);
  ctx.lineTo(-14,14);
  ctx.closePath();
  ctx.fill();

  ctx.fillStyle="#ffffff";
  ctx.fillRect(-3,-4,6,8);

  // Motor
  ctx.fillStyle="#00aaff";
  ctx.fillRect(-4,14,8,Math.random()*9+5);

  ctx.restore();
}

// Enemigos
function drawEnemies() {
  for(let e of enemies) {
    ctx.shadowBlur=12;
    ctx.shadowColor="#ff2455";
    ctx.fillStyle="#ff3155";

    ctx.beginPath();
    ctx.moveTo(e.x,e.y-12);
    ctx.lineTo(e.x+12,e.y);
    ctx.lineTo(e.x+7,e.y+10);
    ctx.lineTo(e.x-7,e.y+10);
    ctx.lineTo(e.x-12,e.y);
    ctx.closePath();
    ctx.fill();

    ctx.shadowBlur=0;
  }
}

// Cristales de energia
function drawCrystals() {
  for(let c of crystals) {
    ctx.shadowBlur=15;
    ctx.shadowColor="#00ffff";
    ctx.fillStyle="#00ffff";

    ctx.beginPath();
    ctx.moveTo(c.x,c.y-12);
    ctx.lineTo(c.x+8,c.y);
    ctx.lineTo(c.x,c.y+12);
    ctx.lineTo(c.x-8,c.y);
    ctx.closePath();
    ctx.fill();

    ctx.shadowBlur=0;
  }
}

// Pantalla de bienvenida
function welcome() {
  background();

  ctx.textAlign="center";
  ctx.fillStyle="#00eaff";
  ctx.font="bold 28px Arial";
  ctx.fillText("ECOS DEL ABISMO",210,220);

  ctx.fillStyle="#8ba9bb";
  ctx.font="16px Arial";
  ctx.fillText("SOBREVIVE 45 SEGUNDOS",210,270);

  ctx.fillStyle="#00ffff";
  ctx.fillText("RECOLECTA ENERGIA",210,315);

  ctx.fillStyle="#ff3155";
  ctx.fillText("EVITA LOS ENEMIGOS",210,360);

  ctx.fillStyle="#ffffff";
  ctx.font="14px Arial";
  ctx.fillText("3 vidas disponibles",210,420);

  ctx.fillStyle="#00eaff";
  ctx.fillText("Pulsa INICIAR PARTIDA",210,480);
}

// Actualizar interfaz
function updateStats() {
  document.getElementById("lives").textContent=lives;
  document.getElementById("energy").textContent=energy;
  document.getElementById("score").textContent=score;
  document.getElementById("time").textContent=seconds;
}

// Iniciar
function startGame() {
  cancelAnimationFrame(gameLoopId);

  player.x=210;
  player.y=520;

  enemies=[];
  crystals=[];

  lives=3;
  energy=0;
  score=0;
  seconds=45;

  invulnerable=0;
  enemyTimer=0;
  crystalTimer=0;

  playing=true;
  lastTime=performance.now();

  document.getElementById("message").textContent="Sobrevive y recoge energia";
  updateStats();

  eventLED("inicio");

  gameLoopId=requestAnimationFrame(loop);
}

// Crear enemigo
function spawnEnemy() {
  enemies.push({
    x:20+Math.random()*380,
    y:-20,
    speed:2+Math.random()*2.2,
    size:13
  });
}

// Crear cristal
function spawnCrystal() {
  crystals.push({
    x:20+Math.random()*380,
    y:-20,
    speed:2,
    size:12
  });
}

// Colisiones
function collision(a,b,distance) {
  return Math.hypot(a.x-b.x,a.y-b.y)<distance;
}

// Final
function endGame(win) {
  playing=false;

  if(win) {
    document.getElementById("message").textContent="¡SISTEMA ESTABILIZADO! VICTORIA";
    eventLED("victoria");
  } else {
    document.getElementById("message").textContent="SISTEMA COLAPSADO - DERROTA";
    eventLED("derrota");
  }

  drawEnd(win);
}

function drawEnd(win) {
  background();
  ctx.textAlign="center";

  ctx.fillStyle=win?"#00ffae":"#ff3355";
  ctx.font="bold 30px Arial";
  ctx.fillText(win?"VICTORIA":"GAME OVER",210,260);

  ctx.fillStyle="#ffffff";
  ctx.font="18px Arial";
  ctx.fillText("Puntos: "+score,210,320);
  ctx.fillText("Energia: "+energy+"%",210,360);

  ctx.fillStyle="#00eaff";
  ctx.font="15px Arial";
  ctx.fillText("Pulsa para jugar de nuevo",210,420);
}

// Actualizacion
function loop(now) {
  if(!playing) return;

  let dt=Math.min((now-lastTime)/16.67,2);
  lastTime=now;

  background();

  // Movimiento
  if(keys["ArrowLeft"]||keys["a"]||keys["A"]) player.x-=player.speed*dt;
  if(keys["ArrowRight"]||keys["d"]||keys["D"]) player.x+=player.speed*dt;
  if(keys["ArrowUp"]||keys["w"]||keys["W"]) player.y-=player.speed*dt;
  if(keys["ArrowDown"]||keys["s"]||keys["S"]) player.y+=player.speed*dt;

  player.x=Math.max(16,Math.min(404,player.x));
  player.y=Math.max(25,Math.min(580,player.y));

  if(invulnerable>0) invulnerable-=dt;

  // Generacion
  enemyTimer+=dt;
  crystalTimer+=dt;

  if(enemyTimer>32) {
    spawnEnemy();
    enemyTimer=0;
  }

  if(crystalTimer>95) {
    spawnCrystal();
    crystalTimer=0;
  }

  // Movimiento enemigos
  for(let e of enemies) e.y+=e.speed*dt;
  enemies=enemies.filter(e=>e.y<630);

  // Movimiento energia
  for(let c of crystals) c.y+=c.speed*dt;
  crystals=crystals.filter(c=>c.y<630);

  // Colision enemigo
  for(let i=enemies.length-1;i>=0;i--) {
    let e=enemies[i];

    if(collision(player,e,24) && invulnerable<=0) {
      enemies.splice(i,1);
      lives--;
      invulnerable=90;
      score=Math.max(0,score-10);

      eventLED("danio");
      updateStats();

      if(lives<=0) {
        endGame(false);
        return;
      }
    }
  }

  // Recoger cristales
  for(let i=crystals.length-1;i>=0;i--) {
    let c=crystals[i];

    if(collision(player,c,25)) {
      crystals.splice(i,1);
      energy=Math.min(100,energy+20);
      score+=50;

      eventLED("energia");
      document.getElementById("message").textContent="ENERGIA RECUPERADA +20%";

      if(energy>=100) {
        energy=100;
        eventLED("carga");
        document.getElementById("message").textContent="¡ENERGIA MAXIMA!";
      }

      updateStats();
    }
  }

  drawCrystals();
  drawEnemies();

  // Parpadeo tras recibir daño
  if(invulnerable<=0 || Math.floor(invulnerable/5)%2===0) {
    drawPlayer();
  }

  // Contador de tiempo
  let elapsed=performance.now()-gameStartTime;
  seconds=Math.max(0,45-Math.floor(elapsed/1000));
  updateStats();

  if(seconds<=0) {
    endGame(true);
    return;
  }

  gameLoopId=requestAnimationFrame(loop);
}

let gameStartTime=0;

// Corregir inicio del reloj
const originalStartGame=startGame;
startGame=function() {
  gameStartTime=performance.now();
  originalStartGame();
};

// Teclado
window.addEventListener("keydown",e=>{
  keys[e.key]=true;

  if(["ArrowUp","ArrowDown","ArrowLeft","ArrowRight"," "].includes(e.key)) {
    e.preventDefault();
  }
});

window.addEventListener("keyup",e=>{
  keys[e.key]=false;
});

// Controles táctiles
function touchButton(id,key) {
  const el=document.getElementById(id);

  el.addEventListener("pointerdown",e=>{
    e.preventDefault();
    keys[key]=true;
  });

  ["pointerup","pointercancel","pointerleave"].forEach(ev=>{
    el.addEventListener(ev,e=>{
      e.preventDefault();
      keys[key]=false;
    });
  });
}

touchButton("up","ArrowUp");
touchButton("down","ArrowDown");
touchButton("left","ArrowLeft");
touchButton("right","ArrowRight");

// Mostrar bienvenida
welcome();
</script>
</body>
</html>
)ECOSHTML";

// ==========================================
// PAGINA WEB
// ==========================================
void pagina() {
  server.send_P(200, "text/html", juego);
}

// ==========================================
// EVENTOS DESDE JUEGO
// ==========================================
void eventos() {
  String e = server.arg("e");
  e.toLowerCase();

  establecerEfecto(e);

  server.send(200, "text/plain", "OK");
}

// ==========================================
// SETUP
// ==========================================
void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      pinMode(pines[i][j], OUTPUT);
    }
  }

  apagarTodo();

  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(local_IP, gateway, subnet);
  WiFi.softAP(ssid, password);

  server.on("/", pagina);
  server.on("/event", eventos);
  server.on("/off", []() {
    apagarTodo();
    server.send(200, "text/plain", "LED apagados");
  });

  server.begin();

  Serial.println("================================");
  Serial.println("ECOS CORE INICIADO");
  Serial.print("WiFi: ");
  Serial.println(ssid);
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Juego listo");
  Serial.println("================================");
}

// ==========================================
// LOOP
// ==========================================
void loop() {
  server.handleClient();
  actualizarEfectos();
}
