
#include "deck.h"
#include <QRandomGenerator>
#include <algorithm>

Deck::Deck() : currentIndex(0) {
    createDeck();
    shuffle();
}

void Deck::createDeck() {
    cards.clear();


    QStringList suits = {"Clubs", "Diamonds", "Hearts", "Spades"};

    for (const QString& suit : suits) {
        for (int value = 2; value <= 13; ++value) {
            cards.push_back(Card(value, suit));
        }
    }

    currentIndex = 0;
}

void Deck::shuffle() {

    for (int i = cards.size() - 1; i > 0; --i) {
        int j = QRandomGenerator::global()->bounded(i + 1);
        std::swap(cards[i], cards[j]);
    }

    currentIndex = 0;
}

Card Deck::dealCard() {
    if (currentIndex >= cards.size()) {

        shuffle();
    }

    return cards[currentIndex++];
}

size_t Deck::cardsRemaining() const {
    return cards.size() - currentIndex;
}

void Deck::reset() {
    createDeck();
    shuffle();
}
