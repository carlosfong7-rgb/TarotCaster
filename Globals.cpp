#include"Globals.h"
#include<QStandardPaths>
#include<QApplication>
#include<QFont>

QString getUnorderedDecksDirPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/unordered_decks";
}

QString getUserDecksDirPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/decks";
}

QString getLocalDataDirPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
}

QString getJournalDirPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/journal";
}

QString getSharesDirPath() {
    return QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/shares";
}

bool activeModelLoaded = false;

const QMap<QString, QString> tarotNames = {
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

QString g_currentSpreadName = "Tirada de una carta";
bool g_isCustomSpread = true;
QString g_currentDeckName = "Rider-Waite original";
int g_currentSpreadType = -1;  // optional, for JSON
QString g_currentDeckPath = "";

#ifdef Q_OS_WIN
    const qreal DEFAULTFONTSIZE = 11;
#else
    const qreal DEFAULTFONTSIZE = 12;
#endif
//const qreal DEFAULTFONTSIZE = 11;
qreal FONTSIZE = DEFAULTFONTSIZE;

//const qreal CARD_WIDTH = 200;
//const qreal CARD_HEIGHT = 300;
