#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // Para system()

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 400}), "Oraculo Hibrido: C++ & COBOL");
    
    // Cargar una fuente (asegurate de tener una en la carpeta o usa una del sistema)
    sf::Font font;
    if (!font.openFromFile("/usr/share/fonts/TTF/DejaVuSans.ttf")) {
        return -1;
    }

    sf::Text prompt(font, "Escribe tu pregunta y presiona ENTER:", 20);
    prompt.setPosition({50, 50});

    sf::Text userText(font, "", 24);
    userText.setFillColor(sf::Color::Cyan);
    userText.setPosition({50, 100});

    sf::Text resultText(font, "", 24);
    resultText.setFillColor(sf::Color::Yellow);
    resultText.setPosition({50, 250});

    std::string inputStr = "";
    std::string outputStr = "";

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    // 1. Guardar pregunta (Opcional en esta version simple)
                    std::ofstream fileIn("pregunta.txt");
                    fileIn << inputStr;
                    fileIn.close();

                    // 2. Ejecutar el Oraculo COBOL
                    std::system("./oraculo");

                    // 3. Leer la respuesta generada por COBOL
                    std::ifstream fileOut("respuesta.txt");
                    if (fileOut.is_open()) {
                        std::getline(fileOut, outputStr);
                        resultText.setString("El Oraculo dice: " + outputStr);
                        fileOut.close();
                    }
                }
                if (keyPressed->code == sf::Keyboard::Key::Backspace && !inputStr.empty()) {
                    inputStr.pop_back();
                    userText.setString(inputStr);
                }
            }

            if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                if (textEntered->unicode < 128 && textEntered->unicode != '\r' && textEntered->unicode != '\n' && textEntered->unicode != '\b') {
                    inputStr += static_cast<char>(textEntered->unicode);
                    userText.setString(inputStr);
                }
            }
        }

        window.clear(sf::Color(30, 30, 30));
        window.draw(prompt);
        window.draw(userText);
        window.draw(resultText);
        window.display();
    }

    return 0;
}