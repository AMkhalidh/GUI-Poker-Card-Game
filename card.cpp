
#include "card.h"
#include <QDir>

Card::Card() : value(0), suit(""), cardNumber(0) {}

Card::Card(int value, QString suit) : value(value), suit(suit) {
    // Calculate card number
    int suitVal = 0;
    if (suit == "Clubs") suitVal = 1;
    else if (suit == "Diamonds") suitVal = 2;
    else if (suit == "Hearts") suitVal = 3;
    else if (suit == "Spades") suitVal = 4;

    int valueVal = value;
    if (value == 14) valueVal = 1;

    cardNumber = suitVal * 100 + valueVal;
}

Card::Card(int cardNumber) : cardNumber(cardNumber) {
    int suitVal = cardNumber / 100;
    int valueVal = cardNumber % 100;


    if (suitVal == 1) suit = "Clubs";
    else if (suitVal == 2) suit = "Diamonds";
    else if (suitVal == 3) suit = "Hearts";
    else if (suitVal == 4) suit = "Spades";

    // Convert card value
    if (valueVal == 1) value = 14;
    else value = valueVal;
}

int Card::getValue() const {
    return value;
}

QString Card::getSuit() const {
    return suit;
}

QString Card::getName() const {
    QString valueName;


    if (value == 14) valueName = "Ace";
    else if (value == 13) valueName = "King";
    else if (value == 12) valueName = "Queen";
    else if (value == 11) valueName = "Jack";
    else if (value == 10) valueName = "Ten";
    else if (value == 9) valueName = "Nine";
    else if (value == 8) valueName = "Eight";
    else if (value == 7) valueName = "Seven";
    else if (value == 6) valueName = "Six";
    else if (value == 5) valueName = "Five";
    else if (value == 4) valueName = "Four";
    else if (value == 3) valueName = "Three";
    else if (value == 2) valueName = "Two";

    return valueName + " of " + suit;
}

int Card::getNumber() const {
    return cardNumber;
}

QPixmap Card::getImage() const {
    QString valueStr;
    if (value == 14) valueStr = "1"; // Ace
    else if (value == 13) valueStr = "K"; // King
    else if (value == 12) valueStr = "Q"; // Queen
    else if (value == 11) valueStr = "J"; // Jack
    else valueStr = QString::number(value);

    QString suitChar;
    if (suit == "Clubs") suitChar = "C";
    else if (suit == "Diamonds") suitChar = "D";
    else if (suit == "Hearts") suitChar = "H";
    else if (suit == "Spades") suitChar = "S";


    QString filename = valueStr + suitChar + ".png";
    return QPixmap(":/cards/" + filename);
}

bool Card::operator==(const Card& other) const {
    return value == other.value && suit == other.suit;
}

bool Card::operator<(const Card& other) const {
    return value < other.value;
}
