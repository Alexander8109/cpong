#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>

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
const float ballrad = 24;

// Ball
float ballspdx = 12;
float ballspdy = sqrt(256 - (ballspdx * ballspdx));
float ballx = static_cast<float>(windowx) / 2 - ballrad;
float bally = static_cast<float>(windowy)  /2 - ballrad;

// Pads
float padXA = padWidth;
float padXB = windowx - 2 * padWidth;
float padYinit = static_cast<float>(windowy) / 2 - padHeight / 2;

// void function for ball movement per tick because we like ticking balls
// I know it's not supposed to bounce off the vertical edges but if I don't do that it will leave the chat while testing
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
std::vector<sf::RectangleShape> stripes;

// If you run this multiple times I will salt your fields and kidnap your firstborn
void drawCenterLine(sf::RenderWindow& window) {
    int stripeLength = 80;
    int lineBreak = 50;
    int windowHeight = window.getSize().y;

    for (int y = lineBreak; y + stripeLength <= windowHeight; y += stripeLength + lineBreak) {
        sf::RectangleShape stripe(sf::Vector2f(20, stripeLength));
        stripe.setPosition(static_cast<float>(windowx) / 2, y);

        stripes.push_back(stripe);
    }
}

// This moves pads, it looks like diarrhea
void movePads(sf::RectangleShape& padA, sf::RectangleShape& padB, unsigned int padSpeed) {
    sf::Vector2f posA = padA.getPosition();
    sf::Vector2f posB = padB.getPosition();

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) {
        posA.y -= padSpeed;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) {
        posA.y += padSpeed;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
        posB.y -= padSpeed;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
        posB.y += padSpeed;
    }
    posA.y = std::clamp(posA.y, 0.f, windowy - padHeight);
    posB.y = std::clamp(posB.y, 0.f, windowy - padHeight);

    padA.setPosition(posA.x, posA.y);
    padB.setPosition(posB.x, posB.y);
}

int main() {
    sf::RenderWindow window(sf::VideoMode(windowx, windowy), "Pong SFML");
    window.setFramerateLimit(framerate); // ik weet, physics locked op fps is slecht maar als je hier geen steady 60 in haalt is dat jouw schuld

    // creating shape(s)
    drawCenterLine(window);
    // bal
    sf::CircleShape circle(ballrad);
    circle.setPosition(ballx, bally);

    sf::RectangleShape padA(padVec);
    padA.setPosition(padXA, padYinit);
    sf::RectangleShape padB(padVec);
    padB.setPosition(padXB, padYinit);

    // actual feckin game loop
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
        movePads(padA, padB, 20);
        balltick(circle);

        // draw calls
        window.clear();
        for (const auto& stripe : stripes)
        {
            window.draw(stripe);
        }

        window.draw(circle);
        window.draw(padA);
        window.draw(padB);
        window.display();
    }
    // remember this is C++
    std::cout << "Done!\n";
    return 0;
}
