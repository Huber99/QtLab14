#ifndef RATESDATA_H
#define RATESDATA_H

// QDateTime — для хранения времени обновления и получения курсов.
#include <QDateTime>
// QHash — для хранения пар «код валюты → курс».
#include <QHash>
// QJsonObject — для сериализации в JSON (ЛР14).
#include <QJsonObject>
// QMetaType — для объявления типа (передача через сигналы).
#include <QMetaType>
// QString / QStringList — строки и список валют.
#include <QString>
#include <QStringList>

// Курсы относительно базовой валюты.
struct RateTable
{
    QString base;                    // базовая валюта, например USD
    QHash<QString, double> rates;    // код валюты → курс к базовой
    QDateTime updatedAt;             // время обновления по данным сервиса
    QDateTime fetchedAt;             // время получения нами
    bool valid = false;              // признак успешной загрузки

    // Разбор ответа сервиса (ЛР13 + ЛР14).
    static RateTable fromApiJson(const QJsonObject& root, QString* error);
    // Сериализация в JSON для кэша (ЛР14).
    QJsonObject toJson() const;
    // Разбор сохранённого файла (ЛР14).
    static RateTable fromJson(const QJsonObject& object);

    QStringList currencies() const;
    // Возраст кэша в секундах (ЛР14).
    qint64 ageSeconds() const;

    // Конвертация через кросс-курс: обе валюты заданы относительно базы.
    bool convert(double amount, const QString& from, const QString& to,
        double* result, double* usedRate, QString* error) const;
};

Q_DECLARE_METATYPE(RateTable)

#endif // RATESDATA_H