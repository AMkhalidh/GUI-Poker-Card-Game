#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVector>
#include "game.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartButtonClicked();
    void onNextRoundButtonClicked();
    void onSwapButtonClicked();
    void handleSwapLogic();

private:
    Ui::MainWindow *ui;
    Game game;
    QVector<int> cardsToSwap;
    QVector<QLabel*> playerCardLabels;
    QVector<QLabel*> computerCardLabels;
    QVector<QPushButton*> swapButtons;

    void setupConnections();
    void initializeCollections();
    QPixmap loadCardImage(const Card& card);
    void displayHands();
    void updateUI();
    void enableSwapButtons(bool enable);
    void computerSwapLogic();
    QString getCardFilename(const Card& card);
};

#endif
