
#ifndef DECK_H
#define DECK_H

#include <QVector>
#include "card.h"

class Deck {
private:
    QVector<Card> cards;
    int currentIndex;

public:
    Deck();

    void createDeck();
    void shuffle();
    Card dealCard();
    size_t cardsRemaining() const;
    void reset();
};

#endif
