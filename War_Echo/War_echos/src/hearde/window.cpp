#include "window.h"
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Joystick.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <iostream>
#include <cmath>
#include <optional>

// #include "control.h"

using namespace std;
const int mudar_nome_depois = 700;
const int heigth = 700;
float pox;
 float posy;

auto cor = sf::Color::White;
sf::RenderWindow game_core(sf::VideoMode({heigth, mudar_nome_depois}),
                           "janela jogo");
// enemy attibutos
sf::Vector2f tamanho(0, 0);

// Inputs control;

// intacias
Janelas win;
float x = 0.2;
float y = 0.2f;
// cria inimigo basico
sf::CircleShape inimigo(50.0f);
sf::Vector2f position_enemy(x, y);
sf::Vector2f velocida(x, y);

void Janelas::window() {
  while (game_core.isOpen()) {

    //  cout<<heigth<<"mudar nome:"<<mudar_nome_depois<<"\n";
    while (const std::optional envents = game_core.pollEvent()) {
      if (envents->is<sf::Event::Closed>()) {
        game_core.close();
      }

      //   x++;
    }
    win.input();
  //  cout << "x=" << x << "\n";
    // control.input(inimigo,x,y);
    game_core.clear(sf::Color::Green);
    Janelas::draw();
    game_core.display();
  }
}
void Janelas::draw() {
 // cout<<"funcao draw chamada";

  inimigo.setFillColor(cor);

  game_core.draw(inimigo);
}
void Janelas::init(){

}
void Janelas::input() {
    // leitura de input do joystick (controle 0)
    if (!sf::Joystick::isConnected(0))
        return;

    // deadzone e velocidade básica
    const float deadzone = 15.f;
    const float speed = 0.2f;

    // ler e normalizar eixos
    float axisX = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::X);
    float axisY = sf::Joystick::getAxisPosition(0, sf::Joystick::Axis::Y);

    // botões
    if (sf::Joystick::isButtonPressed(0, 0)) {
        std::cout << "botao 0 pressionado\n";
    }
    if (sf::Joystick::isButtonPressed(0, 3)) {
        std::cout << "position reset\n";
        inimigo.setPosition(sf::Vector2f(0.f, 0.f));
    }
    if (sf::Joystick::isButtonPressed(0, 1)) {
        // alterna entre vermelho e branco
        cor = (cor == sf::Color::Red) ? sf::Color::White : sf::Color::Red;
        std::cout << "mudou cor\n";
    }

    // movimentação usando os eixos (permitir X e Y ao mesmo tempo)
    sf::Vector2f movimento(0.f, 0.f);
    if (std::abs(axisX) > deadzone) {
        movimento.x = (axisX / 100.f) * speed; // axisX vai de -100 a 100
    }
    if (std::abs(axisY) > deadzone) {
        movimento.y = -(axisY / 100.f) * speed; // inverter Y se necessário
    }

    if (movimento.x != 0.f || movimento.y != 0.f) {
        inimigo.move(movimento);
    }
}

void Janelas::loop() {

  init();
  Janelas::window();
}
