#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <memory>
#include <iostream>

// --- KONFIGURASI ---
const int WINDOW_W = 1280;
const int WINDOW_H = 720;
const float BALL_RADIUS = 5.0f;
const int QT_CAPACITY = 4; 

struct Ball {
    sf::CircleShape shape;
    sf::Vector2f velocity;
};

struct Rect {
    float x, y, w, h;
    bool contains(const sf::Vector2f& p) {
        return (p.x >= x - w && p.x <= x + w && p.y >= y - h && p.y <= y + h);
    }
    bool intersects(const Rect& range) {
        return !(range.x - range.w > x + w || range.x + range.w < x - w ||
                 range.y - range.h > y + h || range.y + range.h < y - h);
    }
};

// --- QUADTREE SEDERHANA ---
class Quadtree {
    Rect boundary;
    int capacity;
    std::vector<int> points; // Menyimpan index bola
    bool divided = false;
    std::unique_ptr<Quadtree> nw, ne, sw, se;

public:
    Quadtree(Rect b, int c) : boundary(b), capacity(c) {}

    void insert(int id, const std::vector<Ball>& balls) {
        if (!boundary.contains(balls[id].shape.getPosition())) return;

        if (points.size() < capacity && !divided) {
            points.push_back(id);
        } else {
            if (!divided) subdivide();
            nw->insert(id, balls); ne->insert(id, balls);
            sw->insert(id, balls); se->insert(id, balls);
        }
    }

    void subdivide() {
        float x = boundary.x, y = boundary.y;
        float w = boundary.w / 2, h = boundary.h / 2;
        nw = std::make_unique<Quadtree>(Rect{x - w, y - h, w, h}, capacity);
        ne = std::make_unique<Quadtree>(Rect{x + w, y - h, w, h}, capacity);
        sw = std::make_unique<Quadtree>(Rect{x - w, y + h, w, h}, capacity);
        se = std::make_unique<Quadtree>(Rect{x + w, y + h, w, h}, capacity);
        divided = true;
    }

    void query(Rect range, std::vector<int>& found) {
        if (!boundary.intersects(range)) return;
        for (int p : points) found.push_back(p);
        if (divided) {
            nw->query(range, found); ne->query(range, found);
            sw->query(range, found); se->query(range, found);
        }
    }
};

// --- FISIKA ---
void solveCollision(Ball& b1, Ball& b2) {
    sf::Vector2f pos1 = b1.shape.getPosition();
    sf::Vector2f pos2 = b2.shape.getPosition();
    sf::Vector2f delta = pos1 - pos2;
    float distSq = delta.x * delta.x + delta.y * delta.y;
    float minDist = BALL_RADIUS * 2;

    if (distSq < minDist * minDist) {
        float dist = std::sqrt(distSq);
        if (dist == 0) return;

        sf::Vector2f normal = delta / dist;
        float overlap = 0.5f * (minDist - dist);
        
        b1.shape.move(normal * overlap);
        b2.shape.move(-normal * overlap);

        // Pantulan sederhana
        sf::Vector2f rv = b1.velocity - b2.velocity;
        float velAlongNormal = rv.x * normal.x + rv.y * normal.y;
        if (velAlongNormal > 0) return;

        b1.velocity -= velAlongNormal * normal;
        b2.velocity += velAlongNormal * normal;
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WINDOW_W, WINDOW_H), "Quadtree vs Brute Force");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.loadFromFile("/home/him/Documents/ProjectStrukdat/src/include/arial.ttf")) { 
        std::cout << "Gagal load font.\n"; 
    }

    sf::Text infoText("", font, 16);
    infoText.setPosition(10, 10);
    infoText.setFillColor(sf::Color::White);
    infoText.setOutlineColor(sf::Color::Black);
    infoText.setOutlineThickness(1);

    std::vector<Ball> balls;
    bool useQuadtree = false;
    bool gravityOn = false;

    for(int i=0; i<1000; i++) {
        Ball b;
        b.shape.setRadius(BALL_RADIUS);
        b.shape.setOrigin(BALL_RADIUS, BALL_RADIUS);
        b.shape.setPosition(rand() % (WINDOW_W-20)+10, rand() % (WINDOW_H-20)+10);
        b.shape.setFillColor(sf::Color(100 + rand()%155, 100 + rand()%155, 255));
        b.velocity = { (float)(rand()%6 - 3), (float)(rand()%6 - 3) };
        balls.push_back(b);
    }

    sf::Clock fpsClock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
            
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Space) useQuadtree = !useQuadtree;
                if (event.key.code == sf::Keyboard::G) gravityOn = !gravityOn;
                if (event.key.code == sf::Keyboard::R) balls.clear();
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                for(int i=0; i<50; i++) { 
                    Ball b;
                    b.shape.setRadius(BALL_RADIUS);
                    b.shape.setOrigin(BALL_RADIUS, BALL_RADIUS);
                    b.shape.setPosition((float)event.mouseButton.x + rand()%10, (float)event.mouseButton.y + rand()%10);
                    b.shape.setFillColor(sf::Color::Cyan);
                    b.velocity = { (float)(rand()%8 - 4), (float)(rand()%8 - 4) };
                    balls.push_back(b);
                }
            }
        }

        // --- UPDATE POSISI & DINDING ---
        for (auto& b : balls) {
            if (gravityOn) b.velocity.y += 0.2f;
            b.shape.move(b.velocity);

            sf::Vector2f pos = b.shape.getPosition();
            if (pos.x < BALL_RADIUS) { pos.x = BALL_RADIUS; b.velocity.x *= -1; }
            if (pos.x > WINDOW_W - BALL_RADIUS) { pos.x = WINDOW_W - BALL_RADIUS; b.velocity.x *= -1; }
            if (pos.y < BALL_RADIUS) { pos.y = BALL_RADIUS; b.velocity.y *= -1; }
            if (pos.y > WINDOW_H - BALL_RADIUS) { 
                pos.y = WINDOW_H - BALL_RADIUS; 
                b.velocity.y *= (gravityOn ? -0.8f : -1.0f); // Redam jika gravitasi aktif
            }
            b.shape.setPosition(pos);
        }

        // --- COLLISION DETECTION ---
        if (useQuadtree) {
            // Mode Quadtree
            Rect bounds = {WINDOW_W/2.0f, WINDOW_H/2.0f, WINDOW_W/2.0f, WINDOW_H/2.0f};
            Quadtree qt(bounds, QT_CAPACITY);
            for (size_t i = 0; i < balls.size(); ++i) qt.insert(i, balls);
            std::vector<int> candidates;
            for (size_t i = 0; i < balls.size(); ++i) {
                candidates.clear();
                Rect range = {balls[i].shape.getPosition().x, balls[i].shape.getPosition().y, BALL_RADIUS*2, BALL_RADIUS*2};
                qt.query(range, candidates);
                
                for (int j : candidates) {
                    if (i != j) solveCollision(balls[i], balls[j]);
                }
            }
        } else {
            // Mode Brute Force (O(N^2))
            for (size_t i = 0; i < balls.size(); ++i) {
                for (size_t j = i + 1; j < balls.size(); ++j) {
                    solveCollision(balls[i], balls[j]);
                }
            }
        }
        window.clear(sf::Color(20, 20, 25));
        
        for (const auto& b : balls) window.draw(b.shape);

        // Update Info UI
        std::string modeStr = useQuadtree ? "Quadtree (Optimized)" : "Brute Force (Slow)";
        std::string gravStr = gravityOn ? "ON" : "OFF";
        float fps = 1.0f / fpsClock.restart().asSeconds();
        
        infoText.setString(
            "Mode [SPACE]: " + modeStr + "\n" +
            "Gravitasi [G]: " + gravStr + "\n" +
            "Bola (Klik Kiri): " + std::to_string(balls.size()) + "\n" +
            "FPS: " + std::to_string((int)fps)
        );
        window.draw(infoText);

        window.display();
    }
    return 0;
}