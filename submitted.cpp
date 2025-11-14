////BSSE 1-B
////24L - 2549
////24L - 3002
////24L - 3019
////24L - 3065
//
//#include <SFML/Graphics.hpp>
//#include <iostream>
//#include <fstream>
//#include <stdlib.h>
//#include <time.h>
//
//using namespace sf;
//using namespace std;
//
//bool collides(FloatRect birdBounds, FloatRect pipeBounds) {
//    birdBounds.left += 28.0f;
//    birdBounds.width -= 28.0f;
//    birdBounds.top += 28.0f;
//    birdBounds.height -= 28.0f;
//
//    pipeBounds.left += 28.0f;
//    pipeBounds.width -= 28.0f;
//    pipeBounds.top += 28.0f;
//    pipeBounds.height -= 28.0f;
//
//    return birdBounds.intersects(pipeBounds);
//}
//
//void saveHighScore(int highScore) {
//    ofstream file("highscore.txt");
//    if (file.is_open()) {
//        file << highScore;
//        file.close();
//    }
//}
//
//int loadHighScore() {
//    ifstream file("highscore.txt");
//    int highScore = 0;
//    if (file.is_open()) {
//        file >> highScore;
//        file.close();
//    }
//    return highScore;
//}
//void resetHighScore() {
//    ofstream file("highscore.txt");  // Open the file to write
//    if (file.is_open()) {
//        file << 0;  // Reset high score to 0
//        file.close();  // Close the file
//    }
//}
//
//int main() {
//    RenderWindow window(VideoMode(1200, 600), "Udta Punjab");
//    window.setFramerateLimit(70);
//    srand(time(0));
//
//    int highScore = loadHighScore();
//
//    const int MAX_PIPES = 100;
//    Sprite pipes[MAX_PIPES];
//    int pipeCount = 0;
//
//    Texture flappyTexture, pipeTexture, backgroundTexture, gameOverTexture;
//    if (!backgroundTexture.loadFromFile("./assets/background.png") ||
//        !pipeTexture.loadFromFile("./assets/pipes.png") ||
//        !gameOverTexture.loadFromFile("./assets/gameover.png") ||
//        !flappyTexture.loadFromFile("./assets/bird.png")) {
//        cout << "Error: Failed to load textures.\n";
//        return -1;
//    }
//
//    Sprite flappy;
//    flappy.setTexture(flappyTexture);
//    flappy.setPosition(250.0f, 250.0f);
//    flappy.setScale(0.5f, 0.5f);
//
//    float flappyVelocity = 0.0f;
//    const float gravity = 0.5f;
//
//    enum GameState { lobby, started, gameover } gameState = lobby;
//
//    int score = 0, frames = 0;
//
//    Font font;
//    if (!font.loadFromFile("./assets/timesnewroman.ttf")) {
//        cout << "Error: Failed to load font.\n";
//        return -1;
//    }
//
//    Text currentScoreText, highScoreText;
//    currentScoreText.setFont(font);
//    highScoreText.setFont(font);
//
//    currentScoreText.setCharacterSize(30);
//    highScoreText.setCharacterSize(30);
//
//    currentScoreText.setFillColor(Color::White);
//    highScoreText.setFillColor(Color::White);
//
//    currentScoreText.setPosition(20.0f, 20.0f);
//    highScoreText.setPosition(20.0f, 60.0f);
//
//    Sprite backgrounds[3];
//    for (int i = 0; i < 3; i++) {
//        backgrounds[i].setTexture(backgroundTexture);
//        backgrounds[i].setPosition(1200.0f * i, 0.0f);
//    }
//
//    Sprite gameOverSprite;
//    gameOverSprite.setTexture(gameOverTexture);
//    gameOverSprite.setPosition(275.0f, 125.0f);
//    gameOverSprite.setScale(2.0f, 2.0f);
//
//    while (window.isOpen()) {
//        Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == Event::Closed)
//                window.close();
//
//            if (event.type == Event::KeyPressed && event.key.code == Keyboard::Space) {
//                if (gameState == lobby) {
//                    gameState = started;
//                }
//                if (gameState == started) {
//                    flappyVelocity = -8.0f;
//                }
//            }
//
//            if (event.type == Event::KeyPressed && event.key.code == Keyboard::C && gameState == gameover) {
//                gameState = lobby;
//                flappy.setPosition(250.0f, 250.0f);
//                flappyVelocity = 0.0f;
//                score = 0;
//                pipeCount = 0;
//                cout << "Game reset! Score: " << score << endl;
//            }
//            if (event.type == Event::KeyPressed && event.key.code == Keyboard::R) {
//                resetHighScore();
//                highScore = 0;
//                cout << "High score reset to 0." << endl;
//            }
//
//        }
//
//        if (gameState == started) {
//            flappy.move(0.0f, flappyVelocity);
//            flappyVelocity += gravity;
//
//            if (flappy.getPosition().y < 0.0f) {
//                flappy.setPosition(250.0f, 0.0f);
//                flappyVelocity = 0.0f;
//            }
//            else if (flappy.getPosition().y > 600.0f) {
//                gameState = gameover;
//                cout << "Game Over! Final Score: " << score << endl;
//
//                if (score > highScore) {
//                    highScore = score;
//                    saveHighScore(highScore);
//                }
//            }
//
//            if (frames % 150 == 0 && pipeCount + 2 < MAX_PIPES) {
//                int gap = 180;
//                int randomY = rand() % 275 + 75;
//                pipes[pipeCount].setTexture(pipeTexture);
//                pipes[pipeCount].setPosition(1000.0f, randomY + gap);
//                pipes[pipeCount].setScale(0.5f, 2.0f);
//                pipeCount++;
//                pipes[pipeCount].setTexture(pipeTexture);
//                pipes[pipeCount].setPosition(1000.0f, randomY);
//                pipes[pipeCount].setScale(0.5f, -2.0f);
//                pipeCount++;
//            }
//
//            for (int i = 0; i < pipeCount; i++) {
//                pipes[i].move(-3.0f, 0.0f);
//            }
//
//            int newPipeCount = 0;
//            for (int i = 0; i < pipeCount; i++) {
//                if (pipes[i].getPosition().x > -100.0f) {
//                    pipes[newPipeCount++] = pipes[i];
//                }
//                else if (pipes[i].getPosition().x < flappy.getPosition().x) {
//                    if (i % 2 == 0) {
//                        score++;
//                        cout << "Score: " << score << endl;
//                    }
//                }
//            }
//            pipeCount = newPipeCount;
//
//            FloatRect birdBounds = flappy.getGlobalBounds();
//            for (int i = 0; i < pipeCount; i++) {
//                FloatRect pipeBounds = pipes[i].getGlobalBounds();
//                if (collides(birdBounds, pipeBounds)) {
//                    gameState = gameover;
//                    cout << "Game Over! Final Score: " << score << endl;
//                    if (score > highScore) {
//                        highScore = score;
//                        saveHighScore(highScore);
//                    }
//                }
//            }
//        }
//
//        for (int i = 0; i < 3; i++) {
//            backgrounds[i].move(-3.0f, 0.0f);
//            if (backgrounds[i].getPosition().x <= -1200.0f)
//            {
//                backgrounds[i].setPosition(1200.0f, 0.0f);
//            }
//        }
//        currentScoreText.setString("Score: " + to_string(score));
//        highScoreText.setString("High Score: " + to_string(highScore));
//        window.clear();
//
//        for (int i = 0; i < 3; i++) {
//            window.draw(backgrounds[i]);
//        }
//        for (int i = 0; i < pipeCount; i++) {
//            window.draw(pipes[i]);
//        }
//        window.draw(flappy);
//
//        if (gameState == gameover) {
//            window.draw(gameOverSprite);
//        }
//
//        window.draw(currentScoreText);
//        window.draw(highScoreText);
//
//        window.display();
//        frames++;
//    }
//
//    return 0;
//}