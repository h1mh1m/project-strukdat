#ifndef PARTICLE_HPP
#define PARTICLE_HPP
#include <SFML/Graphics.hpp>
#include <ctime>
sf::Vector2f vel {};
sf::Vector2f ac{};
sf::Time t;
class bola {
    private:
        sf::CircleShape shape;
    public:
        bola(){
            shape.setRadius(5.0);
            shape.setFillColor(sf::Color::Green);
        }
        void moveBola(sf::Vector2f vel){
            shape.move(vel);
        }
        
};
#endif