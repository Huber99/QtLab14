#ifndef EXCHANGEIO_H
#define EXCHANGEIO_H

// QDateTime — для хранения времени конвертации.
#include <QDateTime>
// QList — для списка записей.
#include <QList>
// QString — для текста.
#include <QString>

// Одна запись журнала конвертаций.
struct ConversionRecord
{
    QDateTime at;
    QString from;
    QString to;
    double amount = 0.0;
    double rate = 0.0;
    double result = 0.0;
};

// Показатели операции: нужны для сравнения форматов.
struct IoStats
{
    qint64 bytes = 0;
    qint64 microseconds = 0;
    int records = 0;
    int skipped = 0;
};

// Ввод-вывод журнала в трёх форматах. Состояния класс не хранит.
class ExchangeIO
{
public:
    // JSON (ЛР14): сериализация и десериализация.
    static bool saveJson(const QList<ConversionRecord>& records, const QString& path,
        IoStats* stats, QString* error);
    static bool loadJson(const QString& path, QList<ConversionRecord>* records,
        IoStats* stats, QString* error);

    // XML (ЛР14): потоковая запись и чтение.
    static bool saveXml(const QList<ConversionRecord>& records, const QString& path,
        IoStats* stats, QString* error);
    static bool loadXml(const QString& path, QList<ConversionRecord>* records,
        IoStats* stats, QString* error);

    // CSV (ЛР14): компактный табличный формат.
    static bool saveCsv(const QList<ConversionRecord>& records, const QString& path,
        IoStats* stats, QString* error);
    static bool loadCsv(const QString& path, QList<ConversionRecord>* records,
        IoStats* stats, QString* error);
};

#endif // EXCHANGEIO_H