#ifndef SHIELD_HPP
#define SHIELD_HPP

#include <QString>
#include <QJsonObject>

class Shield
{
public:
    QString name;
    QString description;
    double defenseFactor;
    QString defenseType;

    Shield();
    Shield(const QString& name, const QString& description,
           double defenseFactor, const QString& defenseType);

    QJsonObject toJson() const;
    static Shield fromJson(const QJsonObject& json);

    bool isValid() const;
    QString errorMessage() const;
};

#endif // SHIELD_HPP