
#include "player.h"

Player::Player() : score(0), isComputer(false) {}

Player::Player(const QString& name, bool isComputer)
    : name(name), score(0), isComputer(isComputer) {}

void Player::resetScore() {
    score = 0;
}

void Player::incrementScore() {
    score++;
}

QString Player::getName() const {
    return name;
}

int Player::getScore() const {
    return score;
}

Hand& Player::getHand() {
    return hand;
}

const Hand& Player::getHand() const {
    return hand;
}

bool Player::getIsComputer() const {
    return isComputer;
}
