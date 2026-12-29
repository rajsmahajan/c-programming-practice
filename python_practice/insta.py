import pygame
import math
import random

pygame.init()

W, H = 900, 900
screen = pygame.display.set_mode((W, H))
pygame.display.set_caption("Galaxy Animation")
clock = pygame.time.Clock()

cx, cy = W // 2, H // 2
stars = []

# Generate galaxy stars
for i in range(3500):
    r = random.random() ** 0.65 * 350
    arm = random.randint(0, 3)
    angle = r * 0.025 + arm * math.pi / 2
    angle += random.gauss(0, 0.22)

    size = random.choice([1, 1, 1, 2, 3])
    stars.append((r, angle, size))

# Background stars
background = [
    (random.randrange(W), random.randrange(H))
    for _ in range(200)
]

glow = pygame.Surface((W, H), pygame.SRCALPHA)
running = True
rotation = 0

while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    screen.fill((3, 2, 15))
    glow.fill((0, 0, 0, 0))

    for x, y in background:
        pygame.draw.circle(screen, (100, 100, 150), (x, y), 1)

    # Draw glowing galaxy arms
    for r, angle, size in stars:
        a = angle + rotation * (1.3 - r / 700)

        x = int(cx + r * math.cos(a))
        y = int(cy + r * math.sin(a) * 0.72)

        if r < 90:
            color = (255, 210, 150)
        elif r < 220:
            color = (200, 100, 255)
        else:
            color = (70, 160, 255)

        pygame.draw.circle(screen, color, (x, y), size)

    # Glowing central core
    for radius in range(65, 0, -2):
        pygame.draw.circle(
            glow,
            (255, 180, 120, 20),
            (cx, cy),
            radius
        )

    screen.blit(glow, (0, 0))
    pygame.draw.circle(screen, (255, 245, 220), (cx, cy), 8)

    rotation += 0.008

    pygame.display.flip()
    clock.tick(60)

pygame.quit()