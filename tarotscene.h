#ifndef TAROTSCENE_H
#define TAROTSCENE_H
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QStandardPaths>
#include <QDir>
#include <QGraphicsScene>
#include "cardloader.h"
#include "tarotcarditem.h"
#include "customspreaddesigner.h"

class TarotScene : public QGraphicsScene {
    Q_OBJECT
private:
    CardLoader cardLoader;
    QList<TarotCardItem*> displayedCards;
    bool allowReversedCards = false;  // Add this member


public:
    TarotScene(QObject *parent = nullptr);
    ~TarotScene();

    void displayCard(int number, bool reversed, const QPointF& pos, bool beRevealed);
    bool beRevealed;
    void setCardLoader(CardLoader* newCardLoader);
    void setReversedCardsAllowed(bool allowed);
    void displayCelticCross();
    void displayThreeCardSpread();
    void displaySingleCard();
    void displayHorseshoeSpread();
    void displayZodiacSpread();
    const CardLoader& getCardLoader() const { return cardLoader; }


public slots:
    void onCardRevealed(int cardNumber);
    void clearScene();
    void setAllowReversedCards(bool allow);
    void setSpreadType(const QString& type);
    void displayFullDeck();

signals:
    void cardMeaningRequested(int cardNumber);

private:
    QMap<int, QString> cardNames;
    void loadCardNames(const QString& jsonPath);

signals:
    void readingPromptReady(const QString& prompt);

public:
    QString generateReadingPrompt() const;
    bool getReadingRequested() const;
    void setReadingRequested(bool newReadingRequested);

private:
    QVector<CardLoader::CardData> currentCards;
    bool readingRequested = false;

public:
    enum SpreadType {
        NoSpread,
        SingleCard,
        ThreeCard,
        Horseshoe,
        CelticCross,
        ZodiacSpread,
        Custom
    };

    struct CustomSpreadPosition {
        int number;
        QString name;
        QString significance;
        qreal x;
        qreal y;
    };

    struct CustomSpread {
        QString name;
        QString description;
        QVector<CustomSpreadPosition> positions;
    };

private:
    SpreadType currentSpreadType = NoSpread;

//save/load
public:
    //void displaySavedSpread(SpreadType type, const QVector<CardLoader::CardData>& savedCards);
    void displaySavedSpread(SpreadType type, const QVector<CardLoader::CardData>& savedCards, const QString& customSpreadName = QString());


private:
    void displaySavedSingleCard(const QVector<CardLoader::CardData>& savedCards);
    void displaySavedThreeCardSpread(const QVector<CardLoader::CardData>& savedCards);
    void displaySavedHorseshoeSpread(const QVector<CardLoader::CardData>& savedCards);
    void displaySavedCelticCross(const QVector<CardLoader::CardData>& savedCards);
    void displaySavedZodiacSpread(const QVector<CardLoader::CardData>& savedCards);

public:
    SpreadType getCurrentSpreadType() const { return currentSpreadType; }
    QVector<CardLoader::CardData> getCurrentCards() const { return currentCards; }

    //custom spread methods
    bool saveCustomSpread(const CustomSpread& spread);
    QVector<CustomSpread> getCustomSpreads() const;
    bool deleteCustomSpread(const QString& spreadName);

    bool displayCustomSpread(const QString& spreadName);
    //swapeighteleven
    bool swapEightEleven = false;
private:
    void displaySavedCustomSpread(const QVector<CardLoader::CardData>& savedCards, const QString& spreadName);

    QString currentCustomSpreadName;
    // swap eighteleven names
    QString getCardName(int cardNumber) const;

signals:
    void viewRefreshRequested();
public:
    QMap<QString, QString> tarotNames = {
        // Major Arcana (0-21)
        {"00", "El Loco"},
        {"01", "El Mago"},
        {"02", "La Papisa / La Suma Sacerdotisa"},
        {"03", "La Emperatriz"},
        {"04", "El Emperador"},
        {"05", "El Papa / El Hierofante"},
        {"06", "Los Enamorados"},
        {"07", "El Carro"},
        {"08", "La Fuerza"},
        {"09", "El Ermitaño"},
        {"10", "La Rueda de la Fortuna"},
        {"11", "La Justicia"},
        {"12", "El Colgado"},
        {"13", "La Muerte"},
        {"14", "La Templanza"},
        {"15", "El Diablo"},
        {"16", "La Torre"},
        {"17", "La Estrella"},
        {"18", "La Luna"},
        {"19", "El Sol"},
        {"20", "El Juicio"},
        {"21", "El Mundo"},

        // Wands (22-35)
        {"22", "As de Bastos"},
        {"23", "Dos de Bastos"},
        {"24", "Tres de Bastos"},
        {"25", "Cuatro de Bastos"},
        {"26", "Cinco de Bastos"},
        {"27", "Seis de Bastos"},
        {"28", "Siete de Bastos"},
        {"29", "Ocho de Bastos"},
        {"30", "Nueve de Bastos"},
        {"31", "Diez de Bastos"},
        {"32", "Paje de Bastos"},
        {"33", "Caballero de Bastos"},
        {"34", "Reina de Bastos"},
        {"35", "Rey de Bastos"},

        // Cups (36-49)
        {"36", "As de Copas"},
        {"37", "Dos de Copas"},
        {"38", "Tres de Copas"},
        {"39", "Cuatro de Copas"},
        {"40", "Cinco de Copas"},
        {"41", "Seis de Copas"},
        {"42", "Siete de Copas"},
        {"43", "Ocho de Copas"},
        {"44", "Nueve de Copas"},
        {"45", "Diez de Copas"},
        {"46", "Paje de Copas"},
        {"47", "Caballero de Copas"},
        {"48", "Reina de Copas"},
        {"49", "Rey de Copas"},

        // Swords (50-63)
        {"50", "As de Espadas"},
        {"51", "Dos de Espadas"},
        {"52", "Tres de Espadas"},
        {"53", "Cuatro de Espadas"},
        {"54", "Cinco de Espadas"},
        {"55", "Seis de Espadas"},
        {"56", "Siete de Espadas"},
        {"57", "Ocho de Espadas"},
        {"58", "Nueve de Espadas"},
        {"59", "Diez de Espadas"},
        {"60", "Paje de Espadas"},
        {"61", "Caballero de Espadas"},
        {"62", "Reina de Espadas"},
        {"63", "Rey de Espadas"},

        // Coins/Pentacles (64-77)
        {"64", "As de Oros"},
        {"65", "Dos de Oros"},
        {"66", "Tres de Oros"},
        {"67", "Cuatro de Oros"},
        {"68", "Cinco de Oros"},
        {"69", "Seis de Oros"},
        {"70", "Siete de Oros"},
        {"71", "Ocho de Oros"},
        {"72", "Nueve de Oros"},
        {"73", "Diez de Oros"},
        {"74", "Paje de Oros"},
        {"75", "Caballero de Oros"},
        {"76", "Reina de Oros"},
        {"77", "Rey de Oros"}
    };
    void redrawCurrentSpread();

private:
    QVector<QPointF> getCelticCrossPositions() const;
    QVector<QPointF> getHorseshoePositions() const;
    QVector<QPointF> getZodiacPositions() const;
    QVector<CustomSpread> defaultSpanishSpreads() const;
public:
    void showExtraCardPopup(int cardNumber, bool reversed);
private:
    QList<QDialog*> activePopups;  // Track all popup dialogs
};

#endif
