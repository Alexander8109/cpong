#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>

// global variables
// constants
// Window
const unsigned int framerate = 60;
const unsigned int windowx = 1200;
const unsigned int windowy = 800;
// Paddles
const float padWidth = 30;
const float padHeight = 150;
const sf::Vector2f padVec(padWidth, padHeight);
// Ball
const float ballrad = 30;

// Ball
float ballspdx = 6;
float ballspdy = sqrt(256 - (ballspdx * ballspdx));
float ballx = static_cast<float>(windowx) / 2 - ballrad;
float bally = static_cast<float>(windowy)  /2 - ballrad;

// Pads
float padXA = padWidth;
float padXB = windowx - 2 * padWidth;
float padYinit = static_cast<float>(windowy) / 2 - padHeight / 2;

// void function for ball movement per tick because we like ticking balls
void balltick(sf::CircleShape& ball) {
    float circlex = ball.getPosition().x;
    float circley = ball.getPosition().y;

    // X axis
    if (circlex > windowx - ballrad * 2) {
        circlex = windowx - ballrad * 2;
        ballspdx *= -1;
    } else if (circlex < 0) {
        circlex = 0;
        ballspdx *= -1;
    }
    // Y axis
    if (circley > windowy - ballrad * 2) {
        circley = windowy - ballrad * 2;
        ballspdy *= -1;
    } else if (circley < 0) {
        circley = 0;
        ballspdy *= -1;
    }

    circlex += ballspdx;
    circley += ballspdy;
    ball.setPosition(circlex, circley);
}

// main
int main() {
    sf::RenderWindow window(sf::VideoMode(windowx, windowy), "Pong SFML");
    window.setFramerateLimit(framerate); // ik weet, physics locked op fps is slecht maar als je hier geen steady 60 in haalt is dat jouw schuld

    // creating shape(s)
    // bal
    sf::CircleShape circle(ballrad);
    circle.setPosition(ballx, bally);

    // paddle A
    sf::RectangleShape padA(padVec);
    padA.setPosition(padXA, padYinit);

    // paddle B
    sf::RectangleShape padB(padVec);
    padB.setPosition(padXB, padYinit);

    // game loop
    while (window.isOpen()) {
        ballspdy = std::clamp(ballspdy, -8.0f, 8.0f);
        if (ballspdx > 0) {
            ballspdx = sqrt(256 - (ballspdy * ballspdy));
        } else {
            ballspdx = -sqrt(256 - (ballspdy * ballspdy));
        }

        sf::Event event;

        // Close event handling
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        // update function(s)
        balltick(circle);

        // draw calls
        window.clear();

        window.draw(circle);
        window.draw(padA);
        window.draw(padB);
        window.display();
    }
    // remember this is C++
    std::cout << "Done!\n";
    return 0;
}
