
#ifndef CARD_H
#define CARD_H

#include <QString>
#include <QPixmap>

class Card {
private:
    int value;
    QString suit;
    int cardNumber;

public:
    Card();
    Card(int value, QString suit);
    Card(int cardNumber);

    int getValue() const;
    QString getSuit() const;
    QString getName() const;
    int getNumber() const;

    QPixmap getImage() const;


    bool operator==(const Card& other) const;
    bool operator<(const Card& other) const;
};

#endif
