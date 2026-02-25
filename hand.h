
#ifndef HAND_H
#define HAND_H

#include <QVector>
#include <QString>
#include "card.h"
#include "deck.h"

class Hand {
private:
    QVector<Card> cards;


    bool isRoyalFlush() const;
    bool isStraightFlush() const;
    bool isFourOfAKind() const;
    bool isFullHouse() const;
    bool isFlush() const;
    bool isStraight() const;
    bool isThreeOfAKind() const;
    bool isTwoPair() const;
    bool isOnePair() const;


    QMap<int, int> getValueCounts() const;

public:
    Hand();

    void dealHand(Deck& deck);
    void sortValue();
    void sortGroup();
    QString getBest() const;
    void setHand(const QVector<int>& cardValues);
    void swapCard(const QVector<int>& cardIndices, Deck& deck);


    QVector<Card> getCards() const;
    int compareWith(const Hand& other) const;
};

#endif
