
#include "hand.h"
#include <algorithm>
#include <QMap>
#include <QSet>

Hand::Hand() {
    cards.reserve(5);
}

void Hand::dealHand(Deck& deck) {
    cards.clear();


    for (int i = 0; i < 5; ++i) {
        cards.push_back(deck.dealCard());
    }
}

void Hand::sortValue() {
    std::sort(cards.begin(), cards.end(),
              [](const Card& a, const Card& b) {
                  return a.getValue() < b.getValue();
              });
}

QMap<int, int> Hand::getValueCounts() const {
    QMap<int, int> valueCounts;

    for (const Card& card : cards) {
        valueCounts[card.getValue()]++;
    }

    return valueCounts;
}

void Hand::sortGroup() {
    if (cards.size() != 5) return;


    QMap<int, int> valueCounts = getValueCounts();


    std::sort(cards.begin(), cards.end(),
              [&valueCounts](const Card& a, const Card& b) {
                  if (valueCounts[a.getValue()] != valueCounts[b.getValue()]) {
                      return valueCounts[a.getValue()] > valueCounts[b.getValue()];
                  }
                  return a.getValue() < b.getValue();
              });


    if (valueCounts.size() == 5) {
        sortValue();
    }
}

bool Hand::isRoyalFlush() const {

    if (isStraightFlush()) {
        return cards.last().getValue() == 14;
    }
    return false;
}

bool Hand::isStraightFlush() const {
    return isFlush() && isStraight();
}

bool Hand::isFourOfAKind() const {
    QMap<int, int> valueCounts = getValueCounts();

    for (auto it = valueCounts.begin(); it != valueCounts.end(); ++it) {
        if (it.value() == 4) return true;
    }

    return false;
}

bool Hand::isFullHouse() const {
    QMap<int, int> valueCounts = getValueCounts();

    bool hasThree = false;
    bool hasTwo = false;

    for (auto it = valueCounts.begin(); it != valueCounts.end(); ++it) {
        if (it.value() == 3) hasThree = true;
        else if (it.value() == 2) hasTwo = true;
    }

    return hasThree && hasTwo;
}

bool Hand::isFlush() const {
    if (cards.empty()) return false;

    QString suit = cards[0].getSuit();

    for (const Card& card : cards) {
        if (card.getSuit() != suit) return false;
    }

    return true;
}

bool Hand::isStraight() const {
    QVector<Card> sortedCards = cards;
    std::sort(sortedCards.begin(), sortedCards.end(),
              [](const Card& a, const Card& b) {
                  return a.getValue() < b.getValue();
              });


    if (sortedCards[4].getValue() == 14 &&
        sortedCards[0].getValue() == 2 &&
        sortedCards[1].getValue() == 3 &&
        sortedCards[2].getValue() == 4 &&
        sortedCards[3].getValue() == 5) {
        return true;
    }


    for (int i = 1; i < sortedCards.size(); ++i) {
        if (sortedCards[i].getValue() != sortedCards[i-1].getValue() + 1) {
            return false;
        }
    }

    return true;
}

bool Hand::isThreeOfAKind() const {
    QMap<int, int> valueCounts = getValueCounts();

    for (auto it = valueCounts.begin(); it != valueCounts.end(); ++it) {
        if (it.value() == 3) return true;
    }

    return false;
}

bool Hand::isTwoPair() const {
    QMap<int, int> valueCounts = getValueCounts();

    int pairCount = 0;
    for (auto it = valueCounts.begin(); it != valueCounts.end(); ++it) {
        if (it.value() == 2) pairCount++;
    }

    return pairCount == 2;
}

bool Hand::isOnePair() const {
    QMap<int, int> valueCounts = getValueCounts();

    int pairCount = 0;
    for (auto it = valueCounts.begin(); it != valueCounts.end(); ++it) {
        if (it.value() == 2) pairCount++;
    }

    return pairCount == 1;
}

QString Hand::getBest() const {
    if (isRoyalFlush()) return "ryfl";
    if (isStraightFlush()) return "stfl";
    if (isFourOfAKind()) return "four";
    if (isFullHouse()) return "full";
    if (isFlush()) return "flsh";
    if (isStraight()) return "strt";
    if (isThreeOfAKind()) return "trio";
    if (isTwoPair()) return "twop";
    if (isOnePair()) return "pair";
    return "high"; // High card
}

void Hand::setHand(const QVector<int>& cardValues) {
    cards.clear();

    for (int value : cardValues) {
        cards.push_back(Card(value));
    }
}

void Hand::swapCard(const QVector<int>& cardIndices, Deck& deck) {

    QSet<int> indices;
    for (int i = 0; i < qMin(3, cardIndices.size()); ++i) {
        int index = cardIndices[i] - 1; // Convert to 0-based indexing
        if (index >= 0 && index < 5) {
            indices.insert(index);
        }
    }


    for (int index : indices) {
        cards[index] = deck.dealCard();
    }
}

QVector<Card> Hand::getCards() const {
    return cards;
}

int Hand::compareWith(const Hand& other) const {
    QString thisBest = getBest();
    QString otherBest = other.getBest();


    QStringList rankings = {"ryfl", "stfl", "four", "full", "flsh", "strt", "trio", "twop", "pair", "high"};

    int thisRank = rankings.indexOf(thisBest);
    int otherRank = rankings.indexOf(otherBest);

    if (thisRank < otherRank) return 1;
    if (thisRank > otherRank) return -1;


    QVector<Card> thisCards = cards;
    QVector<Card> otherCards = other.cards;


    if (thisBest == "four" || thisBest == "full" || thisBest == "trio" || thisBest == "twop" || thisBest == "pair") {

        Hand thisHandCopy = *this;
        Hand otherHandCopy = other;
        thisHandCopy.sortGroup();
        otherHandCopy.sortGroup();
        thisCards = thisHandCopy.getCards();
        otherCards = otherHandCopy.getCards();
    } else {

        std::sort(thisCards.begin(), thisCards.end(),
                  [](const Card& a, const Card& b) {
                      return a.getValue() > b.getValue();
                  });
        std::sort(otherCards.begin(), otherCards.end(),
                  [](const Card& a, const Card& b) {
                      return a.getValue() > b.getValue();
                  });
    }


    if (thisBest == "strt") {
        bool thisIsA5 = (thisCards[0].getValue() == 14 && thisCards[1].getValue() == 5);
        bool otherIsA5 = (otherCards[0].getValue() == 14 && otherCards[1].getValue() == 5);

        if (thisIsA5 && !otherIsA5) return -1;
        if (!thisIsA5 && otherIsA5) return 1;
    }


    for (int i = 0; i < 5; ++i) {
        if (thisCards[i].getValue() > otherCards[i].getValue()) return 1;
        if (thisCards[i].getValue() < otherCards[i].getValue()) return -1;
    }

    return 0;
}
