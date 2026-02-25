#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QTimer>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMap>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    initializeCollections();
    setupConnections();

    ui->nextRoundButton->setEnabled(false);
    enableSwapButtons(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::initializeCollections()
{

    playerCardLabels.append(ui->playerCardLabel1);
    playerCardLabels.append(ui->playerCardLabel2);
    playerCardLabels.append(ui->playerCardLabel3);
    playerCardLabels.append(ui->playerCardLabel4);
    playerCardLabels.append(ui->playerCardLabel5);


    computerCardLabels.append(ui->computerCardLabel1);
    computerCardLabels.append(ui->computerCardLabel2);
    computerCardLabels.append(ui->computerCardLabel3);
    computerCardLabels.append(ui->computerCardLabel4);
    computerCardLabels.append(ui->computerCardLabel5);


    swapButtons.append(ui->swapButton1);
    swapButtons.append(ui->swapButton2);
    swapButtons.append(ui->swapButton3);
    swapButtons.append(ui->swapButton4);
    swapButtons.append(ui->swapButton5);
}

void MainWindow::setupConnections()
{
    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartButtonClicked);
    connect(ui->nextRoundButton, &QPushButton::clicked, this, &MainWindow::onNextRoundButtonClicked);


    for (int i = 0; i < swapButtons.size(); ++i) {
        int cardIndex = i;
        connect(swapButtons[i], &QPushButton::clicked, [this, cardIndex]() {
            cardsToSwap.push_back(cardIndex + 1);
            swapButtons[cardIndex]->setEnabled(false);
            swapButtons[cardIndex]->setText("Selected");
            if (!cardsToSwap.isEmpty()) onSwapButtonClicked();
        });
    }
}

QPixmap MainWindow::loadCardImage(const Card& card) {
    QString cardFilename = getCardFilename(card);
    QString cardPath = ":/cards/PNG-cards-1.3/" + cardFilename + ".png";

    qDebug() << "Loading card: " << cardFilename;

    QPixmap cardImage(cardPath);
    return cardImage;
}

void MainWindow::displayHands() {

    const QVector<Card>& playerCards = game.getPlayer().getHand().getCards();
    for (int i = 0; i < playerCards.size() && i < playerCardLabels.size(); ++i) {
        QString cardFilename = getCardFilename(playerCards[i]);
        QString cardFilePath = ":/cards/PNG-cards-1.3/" + cardFilename + ".png";

        qDebug() << "[Player] Trying to load:" << cardFilePath;

        QPixmap cardImage(cardFilePath);
        if (cardImage.isNull()) {
            playerCardLabels[i]->setText(cardFilename);
            qDebug() << "[Player] Failed to load image:" << cardFilePath;
        } else {
            playerCardLabels[i]->setPixmap(cardImage.scaled(100, 150, Qt::KeepAspectRatio));
        }
    }


    const QVector<Card>& computerCards = game.getComputer().getHand().getCards();
    for (int i = 0; i < computerCards.size() && i < computerCardLabels.size(); ++i) {
        QString cardFilename = getCardFilename(computerCards[i]);
        QString cardFilePath = ":/cards/PNG-cards-1.3/" + cardFilename + ".png";

        qDebug() << "[Computer] Trying to load:" << cardFilePath;

        QPixmap cardImage(cardFilePath);
        if (cardImage.isNull()) {
            computerCardLabels[i]->setText(cardFilename);
            qDebug() << "[Computer] Failed to load image:" << cardFilePath;
        } else {
            computerCardLabels[i]->setPixmap(cardImage.scaled(100, 150, Qt::KeepAspectRatio));
        }
    }
}



QString MainWindow::getCardFilename(const Card& card) {

    int value = card.getValue();
    int suit = card.getSuit().toInt();



    QString valueName;
    switch (value) {
    case 1: valueName = "ace"; break;
    case 11: valueName = "jack"; break;
    case 12: valueName = "queen"; break;
    case 13: valueName = "king"; break;
    default: valueName = QString::number(value); break;
    }


    QString suitName;
    switch (suit) {
    case 0: suitName = "clubs"; break;
    case 1: suitName = "diamonds"; break;
    case 2: suitName = "hearts"; break;
    case 3: suitName = "spades"; break;
    default: suitName = ""; break;
    }


    QString filename = valueName + "_of_" + suitName;
    return filename;
}

void MainWindow::updateUI() {
    ui->playerNameLabel->setText(game.getPlayer().getName());
    ui->computerNameLabel->setText(game.getComputer().getName());
    ui->playerScoreLabel->setText("Score: " + QString::number(game.getPlayer().getScore()));
    ui->computerScoreLabel->setText("Score: " + QString::number(game.getComputer().getScore()));
    ui->roundLabel->setText("Round: " + QString::number(game.currentRound()) + "/5");

    QMap<QString, QString> categoryNames {
        {"ryfl", "Royal Flush"}, {"stfl", "Straight Flush"}, {"four", "Four of a Kind"},
        {"full", "Full House"}, {"flsh", "Flush"}, {"strt", "Straight"},
        {"trio", "Three of a Kind"}, {"twop", "Two Pair"}, {"pair", "One Pair"}, {"high", "High Card"}
    };

    ui->playerHandLabel->setText(categoryNames[game.getPlayer().getHand().getBest()]);
    ui->computerHandLabel->setText(categoryNames[game.getComputer().getHand().getBest()]);

    const Player& winner = game.winnerOfRound();
    int compare = game.getPlayer().getHand().compareWith(game.getComputer().getHand());
    ui->resultLabel->setText(compare == 0 ? "Draw!" : winner.getName() + " wins this round!");

    ui->startButton->setText(game.isGameOver() ? "Start New Game" : "Restart Game");
    ui->nextRoundButton->setEnabled(!game.isGameOver());
    ui->nextRoundButton->setText(game.currentRound() >= 5 ? "Finish Game" : "Next Round");

    enableSwapButtons(game.currentRound() < 5 && game.currentRound() > 0);

    if (game.isGameOver()) {
        QString message = (game.getPlayer().getScore() == game.getComputer().getScore())
        ? "Game Over! It's a draw!"
        : "Game Over! " + game.overallWinner().getName() + " wins the game!";
        QMessageBox::information(this, "Game Result", message);
    }
}

void MainWindow::enableSwapButtons(bool enable) {
    bool canSwap = enable && game.currentRound() >= 1 && game.currentRound() <= 4;
    for (auto* button : swapButtons) {
        button->setEnabled(canSwap);
        button->setText("Swap");
    }
    cardsToSwap.clear();
}

void MainWindow::onStartButtonClicked() {
    game.startGame();
    updateUI();
    displayHands();
    cardsToSwap.clear();



}

void MainWindow::onNextRoundButtonClicked() {
    if (game.currentRound() >= 5 || game.isGameOver()) {
        updateUI();
        return;
    }

    const Player& winner = game.winnerOfRound();
    if (&winner == &game.getPlayer()) game.getPlayer().incrementScore();
    else if (&winner == &game.getComputer()) game.getComputer().incrementScore();

    game.dealNextRound();
    updateUI();
    displayHands();

    cardsToSwap.clear();
    for (auto* button : swapButtons) {
        button->setText("Swap");
        button->setEnabled(true);
    }
}

void MainWindow::onSwapButtonClicked() {
    if (cardsToSwap.isEmpty()) return;

    QDialog dialog(this);
    dialog.setWindowTitle("Swap Cards");
    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    layout->addWidget(new QLabel("Swap " + QString::number(cardsToSwap.size()) + " card(s)?"));

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* swapButton = new QPushButton("Swap");
    QPushButton* cancelButton = new QPushButton("Cancel");

    connect(swapButton, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);
    buttonLayout->addWidget(swapButton);
    buttonLayout->addWidget(cancelButton);
    layout->addLayout(buttonLayout);

    if (dialog.exec() == QDialog::Accepted)
        handleSwapLogic();
    else {
        for (int i = 0; i < swapButtons.size(); ++i) {
            swapButtons[i]->setEnabled(true);
            swapButtons[i]->setText("Swap");
        }
        cardsToSwap.clear();
    }
}

void MainWindow::handleSwapLogic() {
    game.getPlayer().getHand().swapCard(cardsToSwap, game.getDeck());
    displayHands();
    computerSwapLogic();
    updateUI();
    for (auto* button : swapButtons) button->setEnabled(false);
}

void MainWindow::computerSwapLogic() {
    QVector<int> computerSwapIndices;
    const QVector<Card>& cards = game.getComputer().getHand().getCards();
    QMap<int, int> valueCounts;
    for (const Card& card : cards) valueCounts[card.getValue()]++;

    QString handCategory = game.getComputer().getHand().getBest();

    if (handCategory == "ryfl" || handCategory == "stfl" || handCategory == "four" || handCategory == "full" || handCategory == "flsh" || handCategory == "strt")
        return;

    if (handCategory == "trio") {
        for (int i = 0; i < cards.size(); ++i)
            if (valueCounts[cards[i].getValue()] != 3)
                computerSwapIndices.push_back(i + 1);
    } else if (handCategory == "twop") {
        for (int i = 0; i < cards.size(); ++i)
            if (valueCounts[cards[i].getValue()] != 2) {
                computerSwapIndices.push_back(i + 1);
                break;
            }
    } else if (handCategory == "pair") {
        for (int i = 0; i < cards.size(); ++i)
            if (valueCounts[cards[i].getValue()] != 2)
                computerSwapIndices.push_back(i + 1);
    } else {
        QVector<Card> sortedCards = cards;
        std::sort(sortedCards.begin(), sortedCards.end(),
                  [](const Card& a, const Card& b) { return a.getValue() > b.getValue(); });

        int highest = sortedCards[0].getValue();
        int second = sortedCards[1].getValue();

        for (int i = 0; i < cards.size(); ++i)
            if (cards[i].getValue() != highest && cards[i].getValue() != second)
                computerSwapIndices.push_back(i + 1);
    }

    game.getComputer().getHand().swapCard(computerSwapIndices, game.getDeck());

    QString originalResult = ui->resultLabel->text();
    ui->resultLabel->setText("Computer swapped " + QString::number(computerSwapIndices.size()) + " card(s).");
    QTimer::singleShot(2000, [this, originalResult]() {
        ui->resultLabel->setText(originalResult);
    });
}
