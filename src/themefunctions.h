#ifndef QTHEMEKIT_THEMEFUNCTIONS_H
#define QTHEMEKIT_THEMEFUNCTIONS_H

#include "qthemekitglobal.h"

#include <QtCore/QObject>
#include <QtGui/QColor>

QT_FORWARD_DECLARE_CLASS(QQmlEngine)
QT_FORWARD_DECLARE_CLASS(QJSEngine)

namespace qthemekit {

class QTHEMEKIT_EXPORT ThemeFunctions : public QObject
{
    Q_OBJECT

public:
    ThemeFunctions(QObject *parent = nullptr);

    static ThemeFunctions *instance();
    static ThemeFunctions *create(QQmlEngine *, QJSEngine *);

    Q_INVOKABLE static QList<QColor> genColor(int preset, bool light = true, const QColor &background = QColor(QColor::Invalid));
    Q_INVOKABLE static QList<QColor> genColor(const QColor &color, bool light = true, const QColor &background = QColor(QColor::Invalid));
    Q_INVOKABLE static QList<QString> genColorString(const QColor &color, bool light = true, const QColor &background = QColor(QColor::Invalid));
    Q_INVOKABLE static QList<qreal> genFontSize(qreal fontSizeBase);
    Q_INVOKABLE static QList<qreal> genFontLineHeight(qreal fontSizeBase);
    Q_INVOKABLE static QList<int> genRadius(int radiusBase);
    Q_INVOKABLE static QString genFontFamily(const QString &fontFamilyBase);
    Q_INVOKABLE static QColor darker(const QColor &color, int factor = 140);
    Q_INVOKABLE static QColor lighter(const QColor &color, int factor = 140);
    Q_INVOKABLE static QColor brightness(const QColor &color, bool light = true, int lighterFactor = 140, int darkerFactor = 140);
    Q_INVOKABLE static QColor alpha(const QColor &color, qreal alpha = 0.5);
    Q_INVOKABLE static QColor onBackground(const QColor &color, const QColor &background);
    Q_INVOKABLE static qreal multiply(qreal num1, qreal num2);
};

} // namespace qthemekit

#endif // QTHEMEKIT_THEMEFUNCTIONS_H
