const canvas = document.getElementById("game");
const ctx = canvas.getContext("2d");

const scoreElement = document.getElementById("score");
const statusElement = document.getElementById("status");
const overlay = document.getElementById("overlay");
const message = document.getElementById("message");
const startBtn = document.getElementById("startBtn");

const boostBtn = document.getElementById("boostBtn");
const boostStatus = document.getElementById("boostStatus");
const boostBar = document.getElementById("boostBar");

const W = canvas.width;
const H = canvas.height;

const carWidth = 38;
const carHeight = 65;

// Road settings
const ROAD_HALF_WIDTH = 105;
const CURVE_POWER = 85;

// Nitro settings
const BOOST_DURATION = 7;
const RECHARGE_DURATION = 10;

let player;
let enemies = [];
let particles = [];

let score = 0;
let roadProgress = 0;
let spawnTimer = 0;

let running = false;
let animationId = null;
let lastTime = 0;

let keys = {};

let boostActive = false;
let boostTime = 0;
let rechargeTime = 0;

// Smooth transitions for road bends
function smoothStep(t) {
    t = Math.max(0, Math.min(1, t));
    return t * t * (3 - 2 * t);
}

// Road bends left and right repeatedly
function curveAt(distance) {
    const cycle = 2400;
    const d = ((distance % cycle) + cycle) % cycle;
    const bend = CURVE_POWER;

    if (d < 300) {
        return 0;
    }

    if (d < 700) {
        return -bend * smoothStep((d - 300) / 400);
    }

    if (d < 950) {
        return -bend;
    }

    if (d < 1350) {
        return -bend + bend * 2 * smoothStep((d - 950) / 400);
    }

    if (d < 1600) {
        return bend;
    }

    if (d < 2000) {
        return bend * (1 - smoothStep((d - 1600) / 400));
    }

    return 0;
}

// Road position at any vertical point
function roadCenter(y) {
    const distance = roadProgress + (H - y) * 0.85;
    return W / 2 + curveAt(distance);
}

// Reset everything when starting or restarting
function resetGame() {
    player = {
        offset: 0,
        y: 455,
        width: carWidth,
        height: carHeight
    };

    enemies = [];
    particles = [];

    score = 0;
    roadProgress = 0;
    spawnTimer = 0;
    lastTime = 0;

    boostActive = false;
    boostTime = 0;
    rechargeTime = 0;

    keys = {};

    scoreElement.textContent = "0";
    updateBoostUI();
}

// Draw a car
function drawCar(x, y, color) {
    // Wheels
    ctx.fillStyle = "#101010";

    ctx.fillRect(x, y + 13, 7, 15);
    ctx.fillRect(x + 31, y + 13, 7, 15);
    ctx.fillRect(x, y + 42, 7, 15);
    ctx.fillRect(x + 31, y + 42, 7, 15);

    // Body
    ctx.fillStyle = color;
    ctx.beginPath();
    ctx.roundRect(x + 5, y + 5, 28, 54, 7);
    ctx.fill();

    // Windows
    ctx.fillStyle = "#a8e6ff";
    ctx.fillRect(x + 10, y + 15, 18, 12);
    ctx.fillRect(x + 10, y + 37, 18, 10);

    // Headlights
    ctx.fillStyle = "#fff6a5";
    ctx.fillRect(x + 7, y + 5, 8, 4);
    ctx.fillRect(x + 23, y + 5, 8, 4);

    // Tail lights
    ctx.fillStyle = "#ff2020";
    ctx.fillRect(x + 7, y + 53, 7, 4);
    ctx.fillRect(x + 24, y + 53, 7, 4);
}

// Draw curved road, grass, and lane markings
function drawRoad() {
    ctx.fillStyle = "#267b3b";
    ctx.fillRect(0, 0, W, H);

    // Road surface
    ctx.beginPath();

    for (let y = 0; y <= H; y += 4) {
        ctx.lineTo(
            roadCenter(y) - ROAD_HALF_WIDTH,
            y
        );
    }

    for (let y = H; y >= 0; y -= 4) {
        ctx.lineTo(
            roadCenter(y) + ROAD_HALF_WIDTH,
            y
        );
    }

    ctx.closePath();
    ctx.fillStyle = "#363940";
    ctx.fill();

    // White road edges
    for (let y = 0; y < H; y += 4) {
        const center = roadCenter(y);

        ctx.fillStyle = "#ffffff";

        ctx.fillRect(
            center - ROAD_HALF_WIDTH,
            y,
            4,
            4
        );

        ctx.fillRect(
            center + ROAD_HALF_WIDTH - 4,
            y,
            4,
            4
        );
    }

    // Moving lane markings
    for (let y = -40; y < H; y += 48) {
        const yy =
            ((y + roadProgress * 1.5) % (H + 48) + H + 48)
            % (H + 48);

        const center = roadCenter(yy);

        ctx.fillStyle = "#eeeeee";

        ctx.fillRect(center - 36, yy, 4, 22);
        ctx.fillRect(center + 32, yy, 4, 22);
    }

    // Red and white roadside markers
    for (let y = -20; y < H; y += 55) {
        const yy =
            ((y + roadProgress * 1.5) % (H + 55) + H + 55)
            % (H + 55);

        const center = roadCenter(yy);

        ctx.fillStyle = "#ffffff";
        ctx.fillRect(
            center - ROAD_HALF_WIDTH - 9,
            yy,
            6,
            18
        );

        ctx.fillStyle = "#ff4545";
        ctx.fillRect(
            center + ROAD_HALF_WIDTH + 3,
            yy,
            6,
            18
        );
    }
}

// IMPORTANT: The player does NOT automatically follow the road.
// The player stays where you steer on the screen.
function playerX() {
    return W / 2 + player.offset - carWidth / 2;
}

// Create exhaust smoke
function createExhaust() {
    const x = playerX();

    for (const offset of [12, 26]) {
        particles.push({
            x: x + offset,
            y: player.y + carHeight - 2,
            vx: (Math.random() - 0.5) * 0.7,
            vy: 0.8 + Math.random() * 0.8,
            radius: 2 + Math.random() * 3,
            life: 1
        });
    }
}

function updateExhaust(step) {
    if (Math.random() < 0.8) {
        createExhaust();
    }

    for (const p of particles) {
        p.x += p.vx * step;
        p.y += p.vy * step;
        p.radius += 0.035 * step;
        p.life -= 0.018 * step;
    }

    particles = particles.filter(p => p.life > 0);
}

function drawExhaust() {
    for (const p of particles) {
        ctx.beginPath();
        ctx.arc(p.x, p.y, p.radius, 0, Math.PI * 2);

        ctx.fillStyle =
            `rgba(200, 210, 220, ${Math.max(0, p.life * 0.45)})`;

        ctx.fill();
    }
}

// Generate traffic cars in different lanes
function spawnEnemy() {
    const lanes = [-60, 0, 60];
    const lane = lanes[Math.floor(Math.random() * lanes.length)];

    const colors = [
        "#2389ff",
        "#ffb703",
        "#b45cff",
        "#f1f1f1",
        "#14c8a0"
    ];

    enemies.push({
        offset: lane,
        y: -carHeight,
        width: carWidth,
        height: carHeight,
        color: colors[Math.floor(Math.random() * colors.length)]
    });
}

// Enemy cars follow the curved road
function enemyX(enemy) {
    return (
        roadCenter(enemy.y + enemy.height / 2)
        + enemy.offset
        - carWidth / 2
    );
}

// Collision detection between cars
function isColliding(a, b) {
    return (
        a.x + 7 < b.x + b.width - 5 &&
        a.x + a.width - 7 > b.x + 5 &&
        a.y + 8 < b.y + b.height - 5 &&
        a.y + a.height - 5 > b.y + 8
    );
}

// Activate nitro
function activateBoost() {
    if (!running || boostActive || rechargeTime > 0) {
        return;
    }

    boostActive = true;
    boostTime = BOOST_DURATION;

    updateBoostUI();
}

// Update nitro button and meter
function updateBoostUI() {
    boostBtn.classList.toggle("active", boostActive);

    if (boostActive) {
        boostBtn.disabled = true;
        boostBtn.textContent = "⚡ 2X BOOST";

        boostStatus.textContent =
            "BOOST ACTIVE: " + Math.ceil(boostTime) + "s";

        boostBar.style.width =
            (boostTime / BOOST_DURATION * 100) + "%";

        boostBar.style.background = "#ff3030";

    } else if (rechargeTime > 0) {
        boostBtn.disabled = true;
        boostBtn.textContent = "RECHARGING";

        boostStatus.textContent =
            "RECHARGING: " + Math.ceil(rechargeTime) + "s";

        boostBar.style.width =
            ((RECHARGE_DURATION - rechargeTime)
            / RECHARGE_DURATION * 100) + "%";

        boostBar.style.background = "#ff8a22";

    } else {
        boostBtn.disabled = false;
        boostBtn.textContent = "NITRO ⚡";
        boostStatus.textContent = "BOOST READY";
        boostBar.style.width = "100%";
        boostBar.style.background = "#36e27b";
    }
}

// Countdown for nitro and recharge
function updateBoost(delta) {
    const seconds = delta / 1000;

    if (boostActive) {
        boostTime -= seconds;

        if (boostTime <= 0) {
            boostTime = 0;
            boostActive = false;
            rechargeTime = RECHARGE_DURATION;
        }

    } else if (rechargeTime > 0) {
        rechargeTime -= seconds;

        if (rechargeTime < 0) {
            rechargeTime = 0;
        }
    }

    updateBoostUI();
}

// End the game
function endGame(reason) {
    if (!running) {
        return;
    }

    running = false;

    cancelAnimationFrame(animationId);

    statusElement.textContent = "Game Over!";

    message.textContent =
        reason + " Final Score: " + score;

    startBtn.textContent = "PLAY AGAIN";
    overlay.style.display = "flex";

    keys = {};
}

// Main game update
function update(delta) {
    const step = delta / 16.67;

    updateBoost(delta);

    const normalSpeed = 3 + Math.min(score * 0.08, 2);

    const currentSpeed =
        normalSpeed * (boostActive ? 2 : 1);

    // Move the road independently of the player's steering
    roadProgress += currentSpeed * step;

    // Steering controls
    let steering = 0;

    if (keys.ArrowLeft || keys.a || keys.A) {
        steering -= 1;
    }

    if (keys.ArrowRight || keys.d || keys.D) {
        steering += 1;
    }

    player.offset += steering * 5 * step;

    player.offset = Math.max(
        -110,
        Math.min(110, player.offset)
    );

    // Spawn traffic
    spawnTimer += delta;

    if (spawnTimer > Math.max(430, 1050 - score * 2)) {
        spawnEnemy();
        spawnTimer = 0;
    }

    const px = playerX();

    const playerRect = {
        x: px,
        y: player.y,
        width: carWidth,
        height: carHeight
    };

    // NEW: Check if the player has left the road
    const roadCenterAtCar = roadCenter(
        player.y + player.height / 2
    );

    const roadLeft = roadCenterAtCar - ROAD_HALF_WIDTH;
    const roadRight = roadCenterAtCar + ROAD_HALF_WIDTH;

    // If the car leaves the road, the game ends
    if (
        px + 5 < roadLeft ||
        px + carWidth - 5 > roadRight
    ) {
        endGame("You left the road!");
        return;
    }

    // Move traffic and check collisions
    for (const enemy of enemies) {
        enemy.y += currentSpeed * step;

        const ex = enemyX(enemy);

        const enemyRect = {
            x: ex,
            y: enemy.y,
            width: carWidth,
            height: carHeight
        };

        if (isColliding(playerRect, enemyRect)) {
            endGame("You crashed into another car!");
            return;
        }
    }

    // Award points for passing traffic
    const passed = enemies.filter(
        enemy => enemy.y > H
    ).length;

    enemies = enemies.filter(
        enemy => enemy.y <= H
    );

    score += passed;
    scoreElement.textContent = score;

    updateExhaust(step);
}

// Draw everything
function drawGame() {
    drawRoad();
    drawExhaust();

    for (const enemy of enemies) {
        drawCar(enemyX(enemy), enemy.y, enemy.color);
    }

    drawCar(playerX(), player.y, "#ff3030");

    // Nitro glow
    if (boostActive) {
        const x = playerX();

        ctx.save();

        ctx.strokeStyle = "#ff8a22";
        ctx.lineWidth = 3;
        ctx.shadowColor = "#ff3030";
        ctx.shadowBlur = 18;

        ctx.strokeRect(
            x + 3,
            player.y + 3,
            carWidth - 6,
            carHeight - 6
        );

        ctx.restore();
    }
}

// Game animation loop
function gameLoop(timestamp) {
    if (!running) {
        return;
    }

    const delta = lastTime
        ? Math.min(timestamp - lastTime, 40)
        : 16.67;

    lastTime = timestamp;

    update(delta);
    drawGame();

    if (running) {
        animationId = requestAnimationFrame(gameLoop);
    }
}

// Start or restart the game
function startGame() {
    cancelAnimationFrame(animationId);

    resetGame();

    running = true;

    overlay.style.display = "none";
    statusElement.textContent = "Racing...";

    drawGame();

    animationId = requestAnimationFrame(gameLoop);
}

// Keyboard controls
document.addEventListener("keydown", event => {
    if (
        ["ArrowLeft", "ArrowRight", " "].includes(event.key)
    ) {
        event.preventDefault();
    }

    keys[event.key] = true;

    if (event.code === "Space" && !event.repeat) {
        activateBoost();
    }
});

document.addEventListener("keyup", event => {
    keys[event.key] = false;
});

// Stop steering if the browser window loses focus
window.addEventListener("blur", () => {
    keys = {};
});

// Nitro button
boostBtn.addEventListener("click", activateBoost);

// Mobile steering buttons
function holdButton(buttonId, key) {
    const button = document.getElementById(buttonId);

    button.addEventListener("pointerdown", event => {
        event.preventDefault();

        keys[key] = true;

        button.setPointerCapture(event.pointerId);
    });

    for (const eventName of [
        "pointerup",
        "pointercancel",
        "lostpointercapture"
    ]) {
        button.addEventListener(eventName, () => {
            keys[key] = false;
        });
    }
}

holdButton("leftBtn", "ArrowLeft");
holdButton("rightBtn", "ArrowRight");

// Start button
startBtn.addEventListener("click", startGame);

// Initial screen
resetGame();
drawGame();