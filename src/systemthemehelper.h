#ifndef QTHEMEKIT_SYSTEMTHEMEHELPER_H
#define QTHEMEKIT_SYSTEMTHEMEHELPER_H

#include "qthemekitglobal.h"

#include <QtCore/QObject>
#include <QtGui/QColor>
#include <QtGui/QWindow>

#ifdef QT_WIDGETS_LIB
#include <QtWidgets/QWidget>
#endif

namespace qthemekit {

class SystemThemeHelperPrivate;

class QTHEMEKIT_EXPORT SystemThemeHelper : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QColor accentColor READ accentColor NOTIFY accentColorChanged)
    Q_PROPERTY(SystemThemeHelper::ColorScheme colorScheme READ colorScheme NOTIFY colorSchemeChanged)


public:
    enum class ColorScheme {
        None = 0,
        Light = 1,
        Dark = 2,
    };
    Q_ENUM(ColorScheme);

    SystemThemeHelper(QObject *parent = nullptr);
    ~SystemThemeHelper();

    /**
     * @brief accentColor 获取当前主题强调色{可用于绑定}
     * @return QColor
     */
    QColor accentColor();
    /**
     * @brief colorScheme 获取当前颜色方案{可用于绑定}
     * @return {@link SystemThemeHelper::ColorScheme}
     */
    SystemThemeHelper::ColorScheme colorScheme();

    /**
     * @brief getAccentColor 立即获取当前主题强调色{不可用于绑定}
     * @warning 此接口更快，但不会自动更新
     * @return QColor
     */
    Q_INVOKABLE QColor getAccentColor() const;
    /**
     * @brief getColorScheme 立即获取当前颜色方案{不可用于绑定}
     * @warning 此接口更快，但不会自动更新
     * @return {@link SystemThemeHelper::ColorScheme}
     */
    Q_INVOKABLE SystemThemeHelper::ColorScheme getColorScheme() const;

    Q_INVOKABLE static bool setWindowTitleBarMode(QWindow *window, bool isDark);

#ifdef QT_WIDGETS_LIB
    Q_INVOKABLE static bool setWindowTitleBarMode(QWidget *window, bool isDark);
#endif

signals:
    void accentColorChanged(const QColor &color);
    void colorSchemeChanged(SystemThemeHelper::ColorScheme scheme);

protected:
    virtual void timerEvent(QTimerEvent *);

private:
    Q_DECLARE_PRIVATE(SystemThemeHelper);
    QScopedPointer<SystemThemeHelperPrivate> d_ptr;
};

} // namespace qthemekit

#endif // QTHEMEKIT_SYSTEMTHEMEHELPER_H
