#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <random>
#include <iostream>

const float WIDTH = 800.f;
const float HEIGHT = 600.f;
const float RADIUS = 5.f;
const size_t PARTICLE_COUNT = 150;

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> posX(RADIUS, WIDTH - RADIUS);
std::uniform_real_distribution<float> posY(RADIUS, HEIGHT - RADIUS);
std::uniform_real_distribution<float> vel(-100.f, 100.f);
std::uniform_real_distribution<float> col(50, 255);

struct Particle {
    sf::CircleShape shape;
    sf::Vector2f v;
    float r, mass;

    Particle(float x, float y, float vx, float vy, float radius, float m)
        : v(vx, vy), r(radius), mass(m) {
        shape.setRadius(r);
        shape.setOrigin(r, r);
        shape.setPosition(x, y);
        shape.setFillColor(sf::Color(col(gen), col(gen), col(gen)));
    }

    void update(float dt) {
        shape.move(v * dt);
        // 边界反弹
        sf::Vector2f pos = shape.getPosition();
        if (pos.x < r) { pos.x = r; v.x = -v.x; }
        if (pos.x > WIDTH - r) { pos.x = WIDTH - r; v.x = -v.x; }
        if (pos.y < r) { pos.y = r; v.y = -v.y; }
        if (pos.y > HEIGHT - r) { pos.y = HEIGHT - r; v.y = -v.y; }
        shape.setPosition(pos);
    }

    sf::Vector2f getPos() const { return shape.getPosition(); }
};

void resolveCollision(Particle& a, Particle& b) {
    sf::Vector2f delta = b.getPos() - a.getPos();
    float dist = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    float minDist = a.r + b.r;
    if (dist < minDist) {
        // 位置修正
        sf::Vector2f correction = delta / dist * (minDist - dist) * 0.5f;
        a.shape.move(-correction);
        b.shape.move(correction);
        // 速度响应
        sf::Vector2f normal = delta / dist;
        sf::Vector2f relVel = b.v - a.v;
        float velAlong = relVel.x * normal.x + relVel.y * normal.y;
        if (velAlong < 0) {
            float e = 0.8f;
            float m1 = a.mass, m2 = b.mass;
            float impulse = (1 + e) * velAlong / ((1 / m1) + (1 / m2));
            a.v += normal * (impulse / m1);
            b.v -= normal * (impulse / m2);
        }
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WIDTH, HEIGHT), "Particle System");
    window.setFramerateLimit(120);

    std::vector<Particle> particles;
    particles.reserve(PARTICLE_COUNT);
    for (size_t i = 0; i < PARTICLE_COUNT; ++i) {
        float r = RADIUS * (0.7f + 0.6f * (rand() % 100) / 100.f);
        float mass = r * r;
        particles.emplace_back(posX(gen), posY(gen), vel(gen), vel(gen), r, mass);
    }

    sf::Clock clock;
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.02f) dt = 0.02f;

        sf::Event e;
        while (window.pollEvent(e))
            if (e.type == sf::Event::Closed)
                window.close();

        for (auto& p : particles) p.update(dt);

        for (size_t i = 0; i < particles.size(); ++i)
            for (size_t j = i + 1; j < particles.size(); ++j)
                resolveCollision(particles[i], particles[j]);

        window.clear(sf::Color(20, 20, 40));
        for (auto& p : particles) window.draw(p.shape);
        window.display();
    }
    return 0;
}