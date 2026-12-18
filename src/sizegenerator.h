#ifndef QTHEMEKIT_SIZEGENERATOR_H
#define QTHEMEKIT_SIZEGENERATOR_H

#include "qthemekitglobal.h"

#include <QtCore/QObject>

namespace qthemekit {

class QTHEMEKIT_EXPORT SizeGenerator : public QObject
{
    Q_OBJECT

public:
    SizeGenerator(QObject *parent = nullptr);
    ~SizeGenerator();

    Q_INVOKABLE static QList<qreal> generateFontSize(qreal fontSizeBase);
    Q_INVOKABLE static QList<qreal> generateFontLineHeight(qreal fontSizeBase);
};

} // namespace qthemekit

#endif // QTHEMEKIT_SIZEGENERATOR_H
