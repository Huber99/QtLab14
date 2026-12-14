#include "ratesclient.h"
// QUrl — адрес запроса.
#include <QUrl>
// QNetworkRequest — описание запроса.
#include <QNetworkRequest>
// QJsonDocument / QJsonObject — разбор ответа (ЛР13 + ЛР14).
#include <QJsonDocument>
#include <QJsonObject>
// QDebug — для отладки.
#include <QDebug>

RatesClient::RatesClient(QObject* parent) : QObject(parent)
{
    m_manager = new QNetworkAccessManager(this);
}

void RatesClient::fetchRates(const QString& baseCurrency)
{
    // API open.er-api.com возвращает курсы относительно базовой валюты.
    QUrl url(QStringLiteral("https://open.er-api.com/v6/latest/") + baseCurrency);
    QNetworkRequest request(url);

    QNetworkReply* reply = m_manager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            qDebug() << "[NET-ERROR]" << reply->errorString();
            emit ratesFailed(reply->errorString());
            return;
        }

        QJsonParseError parseError{};
        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll(), &parseError);
        if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
            emit ratesFailed(QStringLiteral("Ошибка разбора JSON: %1").arg(parseError.errorString()));
            return;
        }

        QString error;
        RateTable table = RateTable::fromApiJson(doc.object(), &error);
        if (!table.valid) {
            emit ratesFailed(error);
            return;
        }

        qDebug() << "[RATES] получено валют:" << table.rates.size();
        emit ratesReceived(table);
        });
}