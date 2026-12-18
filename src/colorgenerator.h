#ifndef QTHEMEKIT_COLORGENERATOR_H
#define QTHEMEKIT_COLORGENERATOR_H

#include "qthemekitglobal.h"

#include <QtCore/QObject>
#include <QtGui/QColor>

namespace qthemekit {

class QTHEMEKIT_EXPORT ColorGenerator : public QObject
{
    Q_OBJECT

public:
    enum class Preset
    {
        Preset_Red = 1,
        Preset_Volcano,
        Preset_Orange,
        Preset_Gold,
        Preset_Yellow,
        Preset_Lime,
        Preset_Green,
        Preset_Cyan,
        Preset_Blue,
        Preset_Geekblue,
        Preset_Purple,
        Preset_Magenta,
        Preset_Grey
    };
    Q_ENUM(Preset);

    ColorGenerator(QObject *parent = nullptr);
    ~ColorGenerator();

    Q_INVOKABLE static QColor reverseColor(const QColor &color);
    Q_INVOKABLE static QColor presetToColor(const QString& color);
    Q_INVOKABLE static QColor presetToColor(ColorGenerator::Preset color);
    Q_INVOKABLE static QList<QColor> generate(ColorGenerator::Preset color, bool light = true, const QColor &background = QColor(QColor::Invalid));
    Q_INVOKABLE static QList<QColor> generate(const QColor &color, bool light = true, const QColor &background = QColor(QColor::Invalid));
};

} // namespace qthemekit

#endif // QTHEMEKIT_COLORGENERATOR_H
