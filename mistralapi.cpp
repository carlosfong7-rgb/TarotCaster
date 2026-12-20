#include "mistralapi.h"

#include <QNetworkRequest>
#include <QUrlQuery>
#include <QDebug>
#include "Globals.h"
#include<QMessageBox>

MistralAPI::MistralAPI(QObject *parent) : QObject(parent)
{
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &MistralAPI::handleNetworkReply);

    activeModelLoaded = loadActiveModel();

}

MistralAPI::~MistralAPI()
{
    // Clean up is handled by Qt's parent-child system
}

void MistralAPI::generateReading(const QString& prompt)
{
    if (!activeModelLoaded) {
        loadActiveModel();
        if (!activeModelLoaded) {
            QMessageBox msgBox;
            msgBox.setWindowTitle("Modelo de IA no configurado");
            msgBox.setText("No se encontró un modelo de IA activo ni una clave de API.");
            msgBox.setInformativeText("Configura un modelo de IA en Ajustes → Configurar modelos de IA.\\n\\n"
                                      "Proveedores compatibles: Mistral, OpenAI, Groq, Ollama (local) y cualquier API compatible con OpenAI.");
            msgBox.setIcon(QMessageBox::Information);
            msgBox.addButton(QMessageBox::Ok);
            msgBox.exec();

            //emit errorOccurred("No active AI model configured. Please configure one in Settings.");
            return;
        }
    }

    QUrl url(m_apiEndpoint);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QString("Bearer %1").arg(m_apiKey).toUtf8());

    QJsonDocument requestData = createRequestJson(prompt);

    networkManager->post(request, requestData.toJson());
}




void MistralAPI::handleNetworkReply(QNetworkReply* reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray responseData = reply->readAll();
        QJsonDocument jsonResponse = QJsonDocument::fromJson(responseData);
        QJsonObject jsonObject = jsonResponse.object();

        if (jsonObject.contains("choices") && jsonObject["choices"].isArray()) {
            QJsonArray choices = jsonObject["choices"].toArray();
            if (!choices.isEmpty() && choices[0].isObject()) {
                QJsonObject firstChoice = choices[0].toObject();
                if (firstChoice.contains("message") && firstChoice["message"].isObject()) {
                    QJsonObject message = firstChoice["message"].toObject();
                    if (message.contains("content") && message["content"].isString()) {
                        QString reading = message["content"].toString();
                        emit readingReady(reading);
                        reply->deleteLater();
                        return;
                    }
                }
            }
        }

        emit errorOccurred("Formato de respuesta no válido desde la IA");
    } else {
        QString errorString = reply->errorString();
        QByteArray responseData = reply->readAll();

        // Try to parse error message from API if available
        QString detailedError = errorString;
        QJsonDocument errorJson = QJsonDocument::fromJson(responseData);
        if (!errorJson.isNull() && errorJson.isObject()) {
            QJsonObject errorObj = errorJson.object();
            if (errorObj.contains("error") && errorObj["error"].isObject()) {
                QJsonObject error = errorObj["error"].toObject();
                if (error.contains("message") && error["message"].isString()) {
                    detailedError = error["message"].toString();
                }
            }
        }

        emit errorOccurred("Error de red: " + detailedError);
    }

    reply->deleteLater();
}



QJsonDocument MistralAPI::createRequestJson(const QString& prompt)
{
    QJsonObject systemMessage;
    systemMessage["role"] = "system";
    if(query.isEmpty()) {
        systemMessage["content"] = "Eres un lector de tarot hábil, con profundo conocimiento del simbolismo del tarot y de su interpretación. "
                                   "Ofrece lecturas perspicaces y reflexivas que relacionen las cartas con la situación de la persona consultante. "
                                   "Sé místico pero práctico, ofreciendo tanto ideas espirituales como consejos accionables. "
                                   "Responde siempre en español de México.";
    }else {
        systemMessage["content"] = QString("Eres un lector de tarot hábil, con profundo conocimiento del simbolismo del tarot y de su interpretación. "
                                           "Enfócate principalmente y directamente en la pregunta específica de la persona consultante:\n"
                                           "**Pregunta:** '%1'\n"
                                           "Ofrece una lectura que aborde directamente sus inquietudes y proporcione ideas prácticas. "
                                           "Estructura tu respuesta para responder claramente a su pregunta mientras interpretas las cartas en ese contexto. "
                                           "Responde siempre en español de México.").arg(query);
    }
    QJsonObject userMessage;
    userMessage["role"] = "user";
    userMessage["content"] = prompt;

    QJsonArray messages;
    messages.append(systemMessage);
    messages.append(userMessage);

    QJsonObject requestObject;


    // Use m_model instead of hardcoded "mistral-medium"
    requestObject["model"] = m_model;
    requestObject["messages"] = messages;
    requestObject["temperature"] = m_temperature;
    requestObject["max_tokens"] = m_maxTokens;


    return QJsonDocument(requestObject);
}

void MistralAPI::setQuery(const QString &newQuery)
{
    query = newQuery;
}


bool MistralAPI::loadActiveModel()
{
    QSettings settings;
    settings.beginGroup("Models");

    // Get the active model name
    QString activeModelName = settings.value("ActiveModel").toString();
    if (activeModelName.isEmpty()) {
        m_lastError = "No se seleccionó ningún modelo activo";
        return false;
    }

    // Load only the active model's settings
    settings.beginGroup(activeModelName);
    m_apiEndpoint = settings.value("endpoint").toString();
    m_apiKey = settings.value("apiKey").toString();
    m_model = settings.value("modelName").toString();
    m_temperature = settings.value("temperature", 0.7).toDouble();
    m_maxTokens = settings.value("maxTokens", 4096).toInt();




    settings.endGroup();
    settings.endGroup();

    return !m_apiEndpoint.isEmpty() && !m_model.isEmpty();
}
