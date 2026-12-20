#include "socialshare.h"
#include <QDesktopServices>
#include <QUrl>
#include <QUrlQuery>
#include <QClipboard>
#include <QApplication>
#include <QFileDialog>
#include <QStandardPaths>
#include <QDateTime>
#include <QDir>
#include <QDebug>
#include <QBuffer>
#include <QMessageBox>
#include<QCoreApplication>
#include"Globals.h"

SocialShare::SocialShare(QObject *parent)
    : QObject(parent)
    , m_appName(QCoreApplication::applicationName())
    , m_screenshotDir(getSharesDirPath())
    , m_includeScreenshot(true)
{
}

void SocialShare::setAppName(const QString &name)
{
    m_appName = name;
}

void SocialShare::setScreenshotDirectory(const QString &path)
{
    m_screenshotDir = path;
    QDir dir;
    if (!dir.exists(m_screenshotDir)) {
        dir.mkpath(m_screenshotDir);
    }
}

void SocialShare::setIncludeScreenshot(bool include)
{
    m_includeScreenshot = include;
}

void SocialShare::shareTo(Platform platform, const QString &text, const QPixmap &image)
{
    emit shareStarted(platform);
    
    switch (platform) {
    case Twitter:
        shareToTwitter(text, image);
        break;
    case Facebook:
        shareToFacebook(text);
        break;
    case Instagram:
        shareToInstagram(text, image);
        break;
    case WhatsApp:
        shareToWhatsApp(text, image);
        break;

    case Reddit:
        shareToReddit(text, image);
        break;
    case Telegram:
        shareToTelegram(text, image);
        break;
    case Email:
        shareViaEmail(text, image);
        break;
    case CopyToClipboard:
        onCopyToClipboard(text, image);
        break;
    case SaveToFile:
        onSaveToFile(text, image);
        break;
    case OpenFolder:
        onOpenFolder(image);
        break;
    }
}

void SocialShare::shareTo(Platform platform, const QString &text, const QString &imagePath)
{
    QPixmap image(imagePath);
    shareTo(platform, text, image);
}

QHash<SocialShare::Platform, QString> SocialShare::platformNames() const
{
    return {
        {Twitter, "Twitter/X"},
        {Facebook, "Facebook"},
        {Reddit, "Reddit"},
        {WhatsApp, "WhatsApp"},
        {Instagram, "Instagram"},
        {Telegram, "Telegram"},
        {Email, "Correo"},
        {CopyToClipboard, "Copiar al portapapeles"},
        {SaveToFile, "Guardar como imagen"},
        {OpenFolder, "Abrir carpeta de capturas de pantalla"}
    };
}

QString SocialShare::platformDisplayName(Platform platform) const
{
    return platformNames().value(platform, "Desconocido");
}

QString SocialShare::generateShareText(const QString &text) const
{
    QString baseText;
    if (text.isEmpty()) {
        baseText = QString("Mira mi lectura de %1").arg(m_appName);
    } else {
        baseText = text;
    }

    QString githubLink = QString("https://github.com/alamahant/%1").arg(m_appName);
    QString poweredBy = QString("\n\n✨ %1\n%2").arg(m_appName).arg(githubLink);

    return baseText + poweredBy;
}

QString SocialShare::generateFilename() const
{
    return QString("%1/%2_%3.png")
        .arg(m_screenshotDir)
        .arg(m_appName.toLower().replace(" ", "_"))
        .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));
}

QString SocialShare::saveTempImage(const QPixmap &image) const
{
    if (image.isNull()) {
        return QString();
    }
    
    QString tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    QString fileName = tempPath + "/share_" + 
                       QDateTime::currentDateTime().toString("yyyyMMdd_hhmmsszzz") + 
                       ".png";
    
    image.save(fileName, "PNG");
    return fileName;
}

void SocialShare::shareToTwitter(const QString &text, const QPixmap &image)
{
    //Q_UNUSED(image);
    QMessageBox::information(nullptr, "Compartir en X",
        "✓ Captura de pantalla copiada al portapapeles\n\n"
        "X se abrirá ahora.\n"
        "1. Crea una publicación nueva\n"
        "2. Presiona Ctrl+V para pegar la captura de pantalla\n");
    QString shareText = generateShareText(text);
    QUrl url("https://twitter.com/intent/tweet");
    QUrlQuery query;
    query.addQueryItem("text", shareText);
    url.setQuery(query);
    
    bool success = QDesktopServices::openUrl(url);
    emit shareCompleted(Twitter, success, success ? "Twitter abierto" : "No se pudo abrir Twitter");
}

void SocialShare::shareToFacebook(const QString &text)
{
    QMessageBox::information(nullptr, "Compartir en Facebook",
        "✓ Captura de pantalla copiada al portapapeles\n\n"
        "Facebook se abrirá ahora.\n"
        "1. Crea una publicación nueva\n"
        "2. Presiona Ctrl+V para pegar la captura de pantalla\n");
    QString shareText = generateShareText(text);
    QUrl url("https://www.facebook.com/sharer/sharer.php");
    QUrlQuery query;
    //query.addQueryItem("quote", shareText);
    //query.addQueryItem("u", QString("https://github.com/alamahant/%1").arg(QCoreApplication::applicationName()));
    //url.setQuery(query);
    
    bool success = QDesktopServices::openUrl(url);
    emit shareCompleted(Facebook, success, success ? "Facebook abierto" : "No se pudo abrir Facebook");
}

void SocialShare::shareToReddit(const QString &text, const QPixmap &image)
{
    Q_UNUSED(image);
    QMessageBox::information(nullptr, "Compartir en Reddit",
        "✓ Captura de pantalla copiada al portapapeles\n\n"
        "Reddit se abrirá ahora.\n"
        "1. Crea una publicación nueva\n"
        "2. Presiona Ctrl+V para pegar la captura de pantalla\n");
    QString shareText = generateShareText(text);
    QUrl url("https://www.reddit.com/submit");
    QUrlQuery query;
    query.addQueryItem("title", shareText);
    url.setQuery(query);
    
    bool success = QDesktopServices::openUrl(url);
    emit shareCompleted(Reddit, success, success ? "Reddit abierto" : "No se pudo abrir Reddit");
}

void SocialShare::shareToWhatsApp(const QString &text, const QPixmap &image)
{
    QMessageBox::information(nullptr, "Compartir en WhatsApp",
        "✓ Captura de pantalla copiada al portapapeles\n\n"
        "WhatsApp se abrirá ahora.\n"
        "1. Crea una publicación nueva\n"
        "2. Presiona Ctrl+V para pegar la captura de pantalla\n");
    QString shareText = generateShareText(text);
    QUrl url("https://wa.me/");
    QUrlQuery query;
    query.addQueryItem("text", shareText);
    url.setQuery(query);

    bool success = QDesktopServices::openUrl(url);
    emit shareCompleted(WhatsApp, success, success ? "WhatsApp abierto" : "No se pudo abrir WhatsApp");
}

void SocialShare::shareToTelegram(const QString &text, const QPixmap &image)
{
    QMessageBox::information(nullptr, "Compartir en Telegram",
        "✓ Captura de pantalla copiada al portapapeles\n\n"
        "Telegram se abrirá ahora.\n"
        "1. Crea una publicación nueva\n"
        "2. Presiona Ctrl+V para pegar la captura de pantalla\n");
    QString shareText = generateShareText(text);
    QUrl url("https://t.me/share/url");
    QUrlQuery query;
    query.addQueryItem("text", shareText);
    url.setQuery(query);
    
    bool success = QDesktopServices::openUrl(url);
    emit shareCompleted(Telegram, success, success ? "Telegram abierto" : "No se pudo abrir Telegram");
}

void SocialShare::shareViaEmail(const QString &text, const QPixmap &image)
{
    QString shareText = generateShareText(text);
    QUrl url("mailto:");
    QUrlQuery query;
    query.addQueryItem("subject", QString("Lectura de %1").arg(m_appName));
    query.addQueryItem("body", shareText);
    url.setQuery(query);
    
    bool success = QDesktopServices::openUrl(url);
    emit shareCompleted(Email, success, success ? "Correo abierto" : "No se pudo abrir el cliente de correo");
}

void SocialShare::shareToInstagram(const QString &text, const QPixmap &image)
{
    Q_UNUSED(image);

    QMessageBox::information(nullptr, "Compartir en Instagram",
        "✓ Captura de pantalla copiada al portapapeles\n\n"
        "Instagram se abrirá ahora.\n"
        "1. Crea una publicación nueva\n"
        "2. Presiona Ctrl+V para pegar la captura de pantalla\n");

    QString shareText = generateShareText(text);
    QUrl url("https://www.instagram.com");
    //QUrl url("https://www.instagram.com/create/post");
    bool success = QDesktopServices::openUrl(url);
    emit shareCompleted(Instagram, success, success ? "Instagram abierto" : "No se pudo abrir Instagram");
}


void SocialShare::onCopyToClipboard(const QString &text, const QPixmap &image)
{
    QClipboard *clipboard = QApplication::clipboard();
    
    if (!text.isEmpty()) {
        clipboard->setText(text);
    }
    
    if (!image.isNull()) {
        clipboard->setImage(image.toImage());
    }
    
    QString message = text.isEmpty() && image.isNull() ? "No hay nada que copiar" : "Copiado al portapapeles";
    emit shareCompleted(CopyToClipboard, true, message);
}

void SocialShare::onSaveToFile(const QString &text, const QPixmap &image)
{
    if (image.isNull()) {
        emit shareCompleted(SaveToFile, false, "No hay imagen que guardar");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(nullptr, 
        "Guardar captura de pantalla",
        generateFilename(),
        "Imagen PNG (*.png);;Todos los archivos (*)");
    
    if (fileName.isEmpty()) {
        emit shareCompleted(SaveToFile, false, "Guardado cancelado");
        return;
    }
    
    bool success = image.save(fileName, "PNG");
    QString message = success ? QString("Guardado en %1").arg(fileName) : "No se pudo guardar";
    emit shareCompleted(SaveToFile, success, message);
}

void SocialShare::onOpenFolder(const QPixmap &image)
{
    Q_UNUSED(image);
    
    QUrl folderUrl = QUrl::fromLocalFile(m_screenshotDir);
    bool success = QDesktopServices::openUrl(folderUrl);
    emit shareCompleted(OpenFolder, success, success ? "Carpeta abierta" : "No se pudo abrir la carpeta");
}
