
#include "game.h"

Game::Game() : roundNumber(0), gameOver(false) {
    player = Player("Player", false);
    computer = Player("Computer", true);
}

void Game::startGame() {
    resetGame();
    dealNextRound();
}

bool Game::dealNextRound() {
    if (deck.cardsRemaining() < 10) {
        gameOver = true;
        return false;
    }

    roundNumber++;


    player.getHand().dealHand(deck);
    computer.getHand().dealHand(deck);

    return true;
}

Player const& Game::winnerOfRound() const {
    int result = player.getHand().compareWith(computer.getHand());

    if (result > 0) return player;
    if (result < 0) return computer;


    return player;
}

Player const& Game::overallWinner() const {
    if (player.getScore() > computer.getScore()) return player;
    if (player.getScore() < computer.getScore()) return computer;


    return player;
}

int Game::currentRound() const {
    return roundNumber;
}

void Game::resetGame() {
    deck.reset();
    player.resetScore();
    computer.resetScore();
    roundNumber = 0;
    gameOver = false;
}

Player& Game::getPlayer() {
    return player;
}

Player& Game::getComputer() {
    return computer;
}

const Player& Game::getPlayer() const {
    return player;
}

const Player& Game::getComputer() const {
    return computer;
}

Deck& Game::getDeck() {
    return deck;
}

bool Game::isGameOver() const {
    return gameOver || roundNumber >= 5;
}
