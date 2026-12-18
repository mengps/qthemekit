#ifndef QTHEMEKIT_RADIUSGENERATOR_H
#define QTHEMEKIT_RADIUSGENERATOR_H

#include "qthemekitglobal.h"

#include <QtCore/QObject>

namespace qthemekit {

class QTHEMEKIT_EXPORT RadiusGenerator : public QObject
{
    Q_OBJECT

public:
    RadiusGenerator(QObject *parent = nullptr);
    ~RadiusGenerator();

    Q_INVOKABLE static QList<int> generateRadius(int radiusBase);
};

} // namespace qthemekit

#endif // QTHEMEKIT_RADIUSGENERATOR_H
