
#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "deck.h"

class Game {
private:
    Player player;
    Player computer;
    Deck deck;
    int roundNumber;
    bool gameOver;

public:
    Game();

    void startGame();
    bool dealNextRound();
    Player const& winnerOfRound() const;
    Player const& overallWinner() const;
    int currentRound() const;
    void resetGame();

    Player& getPlayer();
    Player& getComputer();
    const Player& getPlayer() const;
    const Player& getComputer() const;
    Deck& getDeck();



    bool isGameOver() const;
};

#endif
