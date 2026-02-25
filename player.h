
#ifndef PLAYER_H
#define PLAYER_H

#include <QString>
#include "hand.h"

class Player {
private:
    QString name;
    int score;
    Hand hand;
    bool isComputer;

public:
    Player();
    Player(const QString& name, bool isComputer = false);

    void resetScore();
    void incrementScore();
    QString getName() const;
    int getScore() const;

    Hand& getHand();
    const Hand& getHand() const;

    bool getIsComputer() const;
};

#endif
