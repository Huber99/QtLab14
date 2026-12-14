#ifndef RATESCLIENT_H
#define RATESCLIENT_H

// QObject — базовый класс (нужен для сигналов/слотов).
#include <QObject>
// QNetworkAccessManager — HTTP-клиент (ЛР13 + ЛР14).
#include <QNetworkAccessManager>
// QNetworkReply — ответ от сервера.
#include <QNetworkReply>
// QDateTime — для времени.
#include <QDateTime>
// RatesData — наша структура курсов.
#include "ratesdata.h"

class RatesClient : public QObject
{
    Q_OBJECT

public:
    explicit RatesClient(QObject* parent = nullptr);

    // Запрос курсов к API (ЛР13).
    void fetchRates(const QString& baseCurrency = "USD");

signals:
    void ratesReceived(const RateTable& table);
    void ratesFailed(const QString& error);

private:
    QNetworkAccessManager* m_manager;
};

#endif // RATESCLIENT_H