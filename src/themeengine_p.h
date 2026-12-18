#ifndef QTHEMEKIT_THEMEENGINE_P_H
#define QTHEMEKIT_THEMEENGINE_P_H

#include "themeengine.h"
#include "systemthemehelper.h"

#include <QtCore/QHash>
#include <QtCore/QSet>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

namespace qthemekit {

enum class Function : uint16_t
{
    GenColor,
    GenFontFamily,
    GenFontSize,
    GenFontLineHeight,
    GenRadius,

    Darker,
    Lighter,
    Brightness,
    Alpha,
    OnBackground,

    Multiply
};

class ThemeEnginePrivate
{
public:
    ThemeEnginePrivate(ThemeEngine *q) : q_ptr(q) { }

    Q_DECLARE_PUBLIC(ThemeEngine);

    ThemeEngine *q_ptr { nullptr };
    ThemeEngine::DarkMode m_darkMode = ThemeEngine::DarkMode::Light;
    ThemeEngine::TextRenderType m_textRenderType = ThemeEngine::TextRenderType::QtRendering;
    SystemThemeHelper *m_helper { nullptr };
    QString m_defaultIndex;
    QString m_themeIndexPath;
    QJsonObject m_indexObject;
    QMap<QString, QVariant> m_indexTokenTable;
    QHash<QString, QVariantMap> m_components;
    QMap<QString, QString> m_customPaths;
    QHash<QString, QMap<QString, QString>> m_overrides;
    QVariantMap m_sizeHintMap;

    void parseFunction(QMap<QString, QVariant> &out, const QString &tokenName, const QString &expr);

    QColor colorFromIndexTable(const QString &tokenName);
    qreal numberFromIndexTable(const QString &tokenName);
    void parseToken(QVariantMap &out, const QString &name, const QJsonValue &value);

    void loadIndex(const QString &path);
    void reloadIndexTheme();
    void reloadComponents();
    void reloadComponent(const QString &name, const QString &path);
    bool readStyle(QJsonObject &style, const QString &path, QSet<QString> &loading) const;
};

} // namespace qthemekit

#endif // QTHEMEKIT_THEMEENGINE_P_H
