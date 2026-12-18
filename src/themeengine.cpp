/*
 * HuskarUI
 *
 * Copyright (C) mengps (MenPenS) (MIT License)
 * https://github.com/mengps/HuskarUI
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 * - The above copyright notice and this permission notice shall be included in
 *   all copies or substantial portions of the Software.
 * - The Software is provided "as is", without warranty of any kind, express or
 *   implied, including but not limited to the warranties of merchantability,
 *   fitness for a particular purpose and noninfringement. In no event shall the
 *   authors or copyright holders be liable for any claim, damages or other
 *   liability, whether in an action of contract, tort or otherwise, arising from,
 *   out of or in connection with the Software or the use or other dealings in the
 *   Software.
 */

#include "themeengine_p.h"
#include "colorgenerator.h"
#include "themefunctions.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QRegularExpression>
#include <QtCore/QLoggingCategory>
#include <QtCore/QJsonArray>
#include <QtGui/QFont>

namespace qthemekit {

Q_LOGGING_CATEGORY(lcQThemeKit, "qthemekit.engine");

void ThemeEnginePrivate::parseFunction(QMap<QString, QVariant> &out, const QString &tokenName, const QString &expr)
{
    Q_Q(ThemeEngine);

    static QHash<QString, Function> g_funcTable {
        { "genColor",          Function::GenColor },
        { "genFontFamily",     Function::GenFontFamily },
        { "genFontSize",       Function::GenFontSize },
        { "genFontLineHeight", Function::GenFontLineHeight },
        { "genRadius",         Function::GenRadius },
        { "darker",            Function::Darker },
        { "lighter",           Function::Lighter },
        { "brightness",        Function::Brightness },
        { "alpha",             Function::Alpha },
        { "onBackground",      Function::OnBackground },
        { "multiply",          Function::Multiply }
    };

    static QRegularExpression g_funcRegex("\\$([^)]+)\\(");
    static QRegularExpression g_argsRegex("\\(([^)]+)\\)");

    QRegularExpressionMatch funcMatch = g_funcRegex.match(expr);
    QRegularExpressionMatch argsMatch = g_argsRegex.match(expr);
    if (funcMatch.hasMatch()) {
        QString func = funcMatch.captured(1);
        QString args = argsMatch.captured(1);
        if (g_funcTable.contains(func)) {
            switch (g_funcTable[func]) {
            case Function::GenColor:
            {
                QColor color = colorFromIndexTable(args);
                if (color.isValid()) {
                    auto colorBgBase = m_indexTokenTable.value("colorBgBase").value<QColor>();
                    auto colors = ThemeFunctions::genColor(color, !q->isDark(), colorBgBase);
                    if (q->isDark()) {
                        /*! 暗黑模式需要后移并翻转色表 */
                        colors.append(colors[0]);
                        std::reverse(colors.begin(), colors.end());
                    }
                    for (int i = 0; i < colors.length(); i++) {
                        auto genColor = colors.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genColor;
                    }
                } else {
                    qCDebug(lcQThemeKit) << QString("func genColor() invalid color:(%1)").arg(args);
                }
            } break;
            case Function::GenFontFamily:
            {
                out[tokenName] = ThemeFunctions::genFontFamily(args.trimmed());
            } break;
            case Function::GenFontSize:
            {
                bool ok = false;
                auto base = args.toDouble(&ok);
                if (ok) {
                    const auto fontSizes = ThemeFunctions::genFontSize(base);
                    for (int i = 0; i < fontSizes.length(); i++) {
                        auto genFontSize = fontSizes.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genFontSize;
                    }
                } else {
                    qCDebug(lcQThemeKit) << QString("func genFontSize() invalid size:(%1)").arg(args);
                }
            } break;
            case Function::GenFontLineHeight:
            {
                bool ok = false;
                auto base = args.toDouble(&ok);
                if (ok) {
                    const auto fontLineHeights = ThemeFunctions::genFontLineHeight(base);
                    for (int i = 0; i < fontLineHeights.length(); i++) {
                        auto genFontLineHeight = fontLineHeights.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genFontLineHeight;
                    }
                } else {
                    qCDebug(lcQThemeKit) << QString("func genFontLineHeight() invalid size:(%1)").arg(args);
                }
            } break;
            case Function::GenRadius:
            {
                bool ok = false;
                auto base = args.toInt(&ok);
                if (ok) {
                    const auto radius = ThemeFunctions::genRadius(base);
                    for (int i = 0; i < radius.length(); i++) {
                        auto genRadius = radius.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genRadius;
                    }
                } else {
                    qCDebug(lcQThemeKit) << QString("func genRadius() invalid size:(%1)").arg(args);
                }
            } break;
            case Function::Darker:
            {
                auto argList = args.split(',');
                if (argList.length() == 1) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    out[tokenName] = ThemeFunctions::darker(arg1);
                } else if (argList.length() == 2) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    out[tokenName] = ThemeFunctions::darker(arg1, arg2);
                } else {
                    qCDebug(lcQThemeKit) << QString("func darker() only accepts 1/2 parameters:(%1)").arg(args);
                }
            } break;
            case Function::Lighter:
            {
                auto argList = args.split(',');
                if (argList.length() == 1) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    out[tokenName] = ThemeFunctions::lighter(arg1);
                } else if (argList.length() == 2) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    out[tokenName] = ThemeFunctions::lighter(arg1, arg2);
                } else {
                    qCDebug(lcQThemeKit) << QString("func lighter() only accepts 1/2 parameters:(%1)").arg(args);
                }
            } break;
            case Function::Brightness:
            {
                auto argList = args.split(',');
                if (argList.length() == 1) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    out[tokenName] = ThemeFunctions::brightness(arg1, !q->isDark());
                } else if (argList.length() == 2) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    out[tokenName] = ThemeFunctions::brightness(arg1, !q->isDark(), arg2);
                } else if (argList.length() == 3) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    auto arg3 = numberFromIndexTable(argList.at(2));
                    out[tokenName] = ThemeFunctions::brightness(arg1, !q->isDark(), arg2, arg3);
                } else {
                    qCDebug(lcQThemeKit) << QString("func brightness() only accepts 1/2/3 parameters:(%1)").arg(args);
                }
            } break;
            case Function::Alpha:
            {
                auto argList = args.split(',');
                if (argList.length() == 1) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    out[tokenName] = ThemeFunctions::alpha(arg1);
                } else if (argList.length() == 2) {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    out[tokenName] = ThemeFunctions::alpha(arg1, arg2);
                } else {
                    qCDebug(lcQThemeKit) << QString("func alpha() only accepts 1/2 parameters:(%1)").arg(args);
                }
            } break;
            case Function::OnBackground:
            {
                auto argList = args.split(',');
                if (argList.length() == 2) {
                    auto arg1 = colorFromIndexTable(argList.at(0).trimmed());
                    auto arg2 = colorFromIndexTable(argList.at(1).trimmed());
                    out[tokenName] = ThemeFunctions::onBackground(arg1, arg2);
                } else {
                    qCDebug(lcQThemeKit) << QString("func onBackground() only accepts 2 parameters:(%1)").arg(args);
                }
            } break;
            case Function::Multiply:
            {
                auto argList = args.split(',');
                if (argList.length() == 2) {
                    auto arg1 = numberFromIndexTable(argList.at(0).trimmed());
                    auto arg2 = numberFromIndexTable(argList.at(1).trimmed());
                    out[tokenName] = ThemeFunctions::multiply(arg1, arg2);
                } else {
                    qCDebug(lcQThemeKit) << QString("func multiply() only accepts 2 parameters:(%1)").arg(args);
                }
            } break;
            default:
                break;
            }
        } else {
            qCDebug(lcQThemeKit) << "Unknown func name:" << func;
        }
    } else {
        qCDebug(lcQThemeKit) << "Unknown expr:" << expr;
    }
}

QColor ThemeEnginePrivate::colorFromIndexTable(const QString &tokenName)
{
    QColor color;
    auto refTokenName = tokenName;
    if (refTokenName.startsWith('@')) {
        refTokenName = tokenName.mid(1);
        if (m_indexTokenTable.contains(refTokenName)) {
            auto v = m_indexTokenTable[refTokenName];
            color = v.value<QColor>();
            if (!color.isValid()) {
                qCDebug(lcQThemeKit) << QString("Token toColor faild:(%1)").arg(tokenName);
            }
        } else {
            qCDebug(lcQThemeKit) << QString("Index Token(%1) not found!").arg(refTokenName);
        }
    } else {
        /*! 按颜色处理 */
        color = QColor(tokenName);
        /*! 从预置颜色中获取 */
        if (tokenName.startsWith("#Preset_"))
            color = ColorGenerator::presetToColor(tokenName.mid(1));
        if (!color.isValid()) {
            qCDebug(lcQThemeKit) << QString("Token toColor faild:(%1)").arg(tokenName);
        }
    }

    return color;
}

qreal ThemeEnginePrivate::numberFromIndexTable(const QString &tokenName)
{
    qreal number = 0;
    auto refTokenName = tokenName;
    if (refTokenName.startsWith('@')) {
        refTokenName = tokenName.mid(1);
        if (m_indexTokenTable.contains(refTokenName)) {
            auto value = m_indexTokenTable[refTokenName];
            auto ok = false;
            number = value.toDouble(&ok);
            if (!ok) {
                qCDebug(lcQThemeKit) << QString("Token toDouble faild:(%1)").arg(refTokenName);
            }
        } else {
            qCDebug(lcQThemeKit) << QString("Index Token(%1) not found!").arg(refTokenName);
        }
    } else {
        auto ok = false;
        number = tokenName.toDouble(&ok);
        if (!ok) {
            qCDebug(lcQThemeKit) << QString("Token toDouble faild:(%1)").arg(tokenName);
        }
    }

    return number;
}

void ThemeEnginePrivate::parseToken(QVariantMap &out, const QString &name, const QJsonValue &value)
{
    if (!value.isString()) {
        out.insert(name, value.toVariant());
        return;
    }

    const QString expression = value.toString().simplified();
    if (expression.startsWith('@')) {
        const QString reference = expression.mid(1);
        const auto it = m_indexTokenTable.constFind(reference);
        if (it != m_indexTokenTable.cend())
            out.insert(name, it.value());
        else
            qCDebug(lcQThemeKit) << "Unknown token reference:" << name << reference;
    } else if (expression.startsWith('$')) {
        parseFunction(out, name, expression);
    } else if (expression.startsWith('#')) {
        out.insert(name, colorFromIndexTable(expression));
    } else {
        out.insert(name, expression);
    }
}

void ThemeEnginePrivate::reloadIndexTheme()
{
    Q_Q(ThemeEngine);

    m_indexTokenTable.clear();

    const auto init = m_indexObject["__init__"].toObject();
    const auto base = init["__base__"].toObject();
    const int scheme = q->isDark() ? 1 : 0;
    for (auto it = base.constBegin(); it != base.constEnd(); ++it) {
        const auto value = it.value();
        if (value.isString() && value.toString().contains('|'))
            m_indexTokenTable.insert(it.key(), value.toString().section('|', scheme, scheme));
        else
            m_indexTokenTable.insert(it.key(), value.toVariant());
    }

    const auto variables = init["__vars__"].toObject();
    for (auto it = variables.constBegin(); it != variables.constEnd(); ++it)
        parseToken(m_indexTokenTable, it.key(), it.value());

    const auto style = m_indexObject["__style__"].toObject();
    for (auto it = style.constBegin(); it != style.constEnd(); ++it)
        parseToken(m_indexTokenTable, it.key(), it.value());

    emit q->PrimaryChanged();
    reloadComponents();
}

void ThemeEnginePrivate::reloadComponents()
{
    Q_Q(ThemeEngine);

    auto paths = m_indexObject["__component__"].toObject();
    for (auto it = m_customPaths.cbegin(); it != m_customPaths.cend(); ++it)
        paths.insert(it.key(), it.value());

    const auto previous = m_components.keys();
    for (const QString &name : previous) {
        if (!paths.contains(name)) {
            m_components.remove(name);
            emit q->componentThemeChanged(name);
        }
    }
    for (auto it = paths.constBegin(); it != paths.constEnd(); ++it)
        reloadComponent(it.key(), it.value().toString());
}

bool ThemeEnginePrivate::readStyle(QJsonObject &style, const QString &path, QSet<QString> &loading) const
{
    if (loading.contains(path)) {
        qCWarning(lcQThemeKit) << "Circular theme import:" << path;
        return false;
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qCWarning(lcQThemeKit) << "Cannot open theme:" << path << file.errorString();
        return false;
    }
    QJsonParseError error;
    const auto document = QJsonDocument::fromJson(file.readAll(), &error);
    if (!document.isObject()) {
        qCWarning(lcQThemeKit) << "Invalid theme:" << path << error.errorString();
        return false;
    }

    const auto object = document.object();
    const auto paths = m_indexObject["__component__"].toObject();
    const auto imports = object["__init__"].toObject()["__import__"].toArray();
    loading.insert(path);
    for (const auto &entry : imports) {
        const QString component = entry.toString();
        const QString importedPath = m_customPaths.value(component, paths[component].toString());
        if (!readStyle(style, importedPath, loading))
            return false;
    }
    loading.remove(path);

    const auto local = object["__style__"].toObject();
    for (auto it = local.constBegin(); it != local.constEnd(); ++it)
        style.insert(it.key(), it.value());
    return true;
}

void ThemeEnginePrivate::reloadComponent(const QString &name, const QString &path)
{
    Q_Q(ThemeEngine);

    QJsonObject style;
    QSet<QString> loading;
    if (!readStyle(style, path, loading))
        return;

    QVariantMap tokens;
    for (auto it = style.constBegin(); it != style.constEnd(); ++it)
        parseToken(tokens, it.key(), it.value());

    const auto overrides = m_overrides.value(name);
    for (auto it = overrides.cbegin(); it != overrides.cend(); ++it)
        parseToken(tokens, it.key(), it.value());

    m_components.insert(name, tokens);
    emit q->componentThemeChanged(name);
}

void ThemeEngine::setAnimationEnabled(bool enabled)
{
    if (m_animationEnabled == enabled)
        return;
    m_animationEnabled = enabled;
    emit animationEnabledChanged();
}

QVariantMap ThemeEngine::Primary() const
{
    Q_D(const ThemeEngine);
    return d->m_indexTokenTable;
}

QVariantMap ThemeEngine::componentTheme(const QString &component) const
{
    Q_D(const ThemeEngine);
    return d->m_components.value(component);
}

bool ThemeEngine::isDark() const
{
    Q_D(const ThemeEngine);

    if (d->m_darkMode == DarkMode::System) {
        return d->m_helper->getColorScheme() == SystemThemeHelper::ColorScheme::Dark;
    } else {
        return d->m_darkMode == DarkMode::Dark;
    }
}

ThemeEngine::DarkMode ThemeEngine::darkMode() const
{
    Q_D(const ThemeEngine);

    return d->m_darkMode;
}

void ThemeEngine::setDarkMode(DarkMode mode)
{
    Q_D(ThemeEngine);

    if (d->m_darkMode != mode) {
        auto oldIsDark = isDark();
        d->m_darkMode = mode;
        if (oldIsDark != isDark()) {
            d->reloadIndexTheme();
            emit isDarkChanged();
        }
        emit darkModeChanged();
    }
}

ThemeEngine::TextRenderType ThemeEngine::textRenderType() const
{
    Q_D(const ThemeEngine);

    return d->m_textRenderType;
}

void ThemeEngine::setTextRenderType(TextRenderType renderType)
{
    Q_D(ThemeEngine);

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (renderType == TextRenderType::CurveRendering) {
        renderType = TextRenderType::QtRendering;
        qCWarning(lcQThemeKit) << "Qt5 is not supported TextRenderType::CurveRendering!";
    }
#endif
    if (d->m_textRenderType != renderType) {
        d->m_textRenderType = renderType;
        emit textRenderTypeChanged();
    }
}

QVariantMap ThemeEngine::sizeHint() const
{
    Q_D(const ThemeEngine);

    return d->m_sizeHintMap;
}

void ThemeEngine::registerCustomComponentTheme(QObject *themeObject, const QString &component, QVariantMap *themeMap, const QString &themePath)
{
    Q_D(ThemeEngine);

    if (!themeObject || !themeMap)
        return;

    d->m_customPaths.insert(component, themePath);
    connect(this, &ThemeEngine::componentThemeChanged, themeObject,
            [this, themeObject, component, themeMap](const QString &name) {
        if (name == component) {
            *themeMap = componentTheme(name);
            QMetaObject::invokeMethod(themeObject, (name + "Changed").toUtf8().constData());
        }
    });
}

void ThemeEngine::reloadTheme()
{
    Q_D(ThemeEngine);

    d->loadIndex(d->m_themeIndexPath);
}

void ThemeEnginePrivate::loadIndex(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qCWarning(lcQThemeKit) << "Cannot open theme index:" << path << file.errorString();
        return;
    }
    QJsonParseError error;
    const auto document = QJsonDocument::fromJson(file.readAll(), &error);
    if (!document.isObject()) {
        qCWarning(lcQThemeKit) << "Invalid theme index:" << path << error.errorString();
        return;
    }

    m_themeIndexPath = path;
    m_indexObject = document.object();
    const QDir directory = QFileInfo(file).dir();
    auto components = m_indexObject["__component__"].toObject();
    for (auto it = components.begin(); it != components.end(); ++it) {
        const QString componentPath = it.value().toString();
        if (QDir::isRelativePath(componentPath))
            it.value() = directory.filePath(componentPath);
    }
    m_indexObject["__component__"] = components;
    reloadIndexTheme();
}

void ThemeEngine::installThemeColorTextBase(const QString &lightAndDark)
{
    Q_D(ThemeEngine);

    auto __init__ = d->m_indexObject["__init__"].toObject();
    auto __base__ = __init__["__base__"].toObject();
    __base__["colorTextBase"] = lightAndDark.simplified();
    __init__["__base__"] = __base__;
    d->m_indexObject["__init__"] = __init__;

    d->reloadIndexTheme();
}

void ThemeEngine::installThemeColorBgBase(const QString &lightAndDark)
{
    Q_D(ThemeEngine);

    auto __init__ = d->m_indexObject["__init__"].toObject();
    auto __base__ = __init__["__base__"].toObject();
    __base__["colorBgBase"] = lightAndDark.simplified();
    __init__["__base__"] = __base__;
    d->m_indexObject["__init__"] = __init__;

    d->reloadIndexTheme();
}

void ThemeEngine::installThemePrimaryColorBase(const QColor &colorBase)
{
    installIndexToken("colorPrimaryBase", QString("$genColor(%1)").arg(colorBase.name()));
}

void ThemeEngine::installThemePrimaryFontSizeBase(int fontSizeBase)
{
    installIndexToken("fontSizeBase", QString("$genFontSize(%1)").arg(fontSizeBase));
}

void ThemeEngine::installThemePrimaryFontFamiliesBase(const QString &familiesBase)
{
    installIndexToken("fontFamilyBase", QString("$genFontFamily(%1)").arg(familiesBase));
}

void ThemeEngine::installThemePrimaryRadiusBase(int radiusBase)
{
    installIndexToken("radiusBase", QString("$genRadius(%1)").arg(radiusBase));
}

void ThemeEngine::installThemePrimaryAnimationBase(int durationFast, int durationMid, int durationSlow)
{
    Q_D(ThemeEngine);

    auto __style__ = d->m_indexObject["__style__"].toObject();
    __style__["durationFast"] = QString::number(durationFast);
    __style__["durationMid"] = QString::number(durationMid);
    __style__["durationSlow"] = QString::number(durationSlow);
    d->m_indexObject["__style__"] = __style__;

    d->reloadIndexTheme();
}

void ThemeEngine::installSizeHintRatio(const QString &size, qreal ratio)
{
    Q_D(ThemeEngine);

    bool change = false;
    if (d->m_sizeHintMap.contains(size)) {
        auto value = d->m_sizeHintMap.value(size).toDouble();
        if (!qFuzzyCompare(value, ratio)) {
            change = true;
        }
    } else {
        change = true;
    }

    if (change) {
        d->m_sizeHintMap[size] = ratio;
        emit sizeHintChanged();
    }
}

void ThemeEngine::installIndexTheme(const QString &themePath)
{
    Q_D(ThemeEngine);

    const QString path = themePath.isEmpty() ? d->m_defaultIndex : themePath;
    if (path != d->m_themeIndexPath || themePath.isEmpty())
        d->loadIndex(path);
}

void ThemeEngine::installIndexToken(const QString &token, const QString &value)
{
    Q_D(ThemeEngine);

    auto __init__ = d->m_indexObject["__init__"].toObject();
    auto __vars__ = __init__["__vars__"].toObject();
    __vars__[token] = value.simplified();
    __init__["__vars__"] = __vars__;
    d->m_indexObject["__init__"] = __init__;

    d->reloadIndexTheme();
}

void ThemeEngine::installComponentTheme(const QString &component, const QString &themePath)
{
    Q_D(ThemeEngine);

    auto paths = d->m_indexObject["__component__"].toObject();
    if (d->m_customPaths.contains(component)) {
        d->m_customPaths[component] = themePath;
    } else if (paths.contains(component)) {
        paths[component] = themePath;
        d->m_indexObject["__component__"] = paths;
    } else {
        qCWarning(lcQThemeKit) << "Unknown component:" << component;
        return;
    }
    d->reloadComponents();
}

void ThemeEngine::installComponentToken(const QString &component, const QString &token, const QString &value)
{
    Q_D(ThemeEngine);

    const auto paths = d->m_indexObject["__component__"].toObject();
    const QString path = d->m_customPaths.value(component, paths[component].toString());
    if (path.isEmpty()) {
        qCWarning(lcQThemeKit) << "Unknown component:" << component;
        return;
    }
    d->m_overrides[component].insert(token, value);
    d->reloadComponent(component, path);
}

ThemeEngine::ThemeEngine(const QString &defaultIndex, QObject *parent)
    : QObject{parent}
    , d_ptr(new ThemeEnginePrivate(this))
{
    Q_D(ThemeEngine);

    d->m_defaultIndex = defaultIndex;

    d->m_helper = new SystemThemeHelper(this);
    connect(d->m_helper, &SystemThemeHelper::colorSchemeChanged, this, [this]{
        Q_D(ThemeEngine);
        if (d->m_darkMode == DarkMode::System) {
            d->reloadIndexTheme();
            emit isDarkChanged();
        }
    });

    d->m_sizeHintMap["small"] = 0.8;
    d->m_sizeHintMap["normal"] = 1.0;
    d->m_sizeHintMap["large"] = 1.25;

    d->loadIndex(defaultIndex);
}

ThemeEngine::~ThemeEngine() = default;

} // namespace qthemekit
