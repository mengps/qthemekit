#ifndef QTHEMEKIT_THEMEENGINE_H
#define QTHEMEKIT_THEMEENGINE_H

#include "qthemekitglobal.h"

#include <QtCore/QObject>
#include <QtCore/QVariantMap>
#include <QtGui/QColor>

namespace qthemekit {

class ThemeEnginePrivate;

class QTHEMEKIT_EXPORT ThemeEngine : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool isDark READ isDark NOTIFY isDarkChanged)
    Q_PROPERTY(DarkMode darkMode READ darkMode WRITE setDarkMode NOTIFY darkModeChanged FINAL)
    Q_PROPERTY(TextRenderType textRenderType READ textRenderType WRITE setTextRenderType NOTIFY textRenderTypeChanged FINAL)
    Q_PROPERTY(QVariantMap sizeHint READ sizeHint NOTIFY sizeHintChanged FINAL)

    Q_PROPERTY(bool animationEnabled READ animationEnabled WRITE setAnimationEnabled NOTIFY animationEnabledChanged FINAL)
    Q_PROPERTY(QVariantMap Primary READ Primary NOTIFY PrimaryChanged FINAL)

public:
    enum class DarkMode {
        Light = 0,
        Dark,
        System
    };
    Q_ENUM(DarkMode);

    enum class TextRenderType {
        QtRendering = 0,
        NativeRendering = 1,
        CurveRendering = 2
    };
    Q_ENUM(TextRenderType);

    explicit ThemeEngine(const QString &defaultIndex, QObject *parent = nullptr);
    ~ThemeEngine() override;

    bool animationEnabled() const { return m_animationEnabled; }
    void setAnimationEnabled(bool enabled);
    QVariantMap Primary() const;
    Q_INVOKABLE QVariantMap componentTheme(const QString &component) const;

    bool isDark() const;

    DarkMode darkMode() const;
    void setDarkMode(DarkMode mode);

    TextRenderType textRenderType() const;
    void setTextRenderType(TextRenderType renderType);

    QVariantMap sizeHint() const;

    /**
     * @brief 注册自定义组件主题
     * @param themeObject 主题对象指针
     * @param component 组件名
     * @param themeMap 主题属性映射
     * @param themePath 主题路径
     */
    void registerCustomComponentTheme(QObject *themeObject, const QString &component, QVariantMap *themeMap, const QString &themePath);

    /**
     * @brief 重新载入(重新计算)主题
     */
    Q_INVOKABLE void reloadTheme();

    /**
     * @brief 设置文本基础色{Primary.colorTextBase}
     * @param lightAndDark 明亮和暗黑模式颜色字符串,类似于{#000|#fff}
     */
    Q_INVOKABLE void installThemeColorTextBase(const QString &lightAndDark);
    /**
     * @brief 设置背景基础色{Primary.colorBgBase}
     * @param lightAndDark 明亮和暗黑模式颜色字符串,类似于{#fff|#000}
     */
    Q_INVOKABLE void installThemeColorBgBase(const QString &lightAndDark);
    /**
     * @brief 设置主基础色{Primary.colorPrimaryBase}
     * @param color 主基础颜色
     */
    Q_INVOKABLE void installThemePrimaryColorBase(const QColor &colorBase);
    /**
     * @brief 设置字体基础大小{Primary.fontSizeBase}
     * @param fontSizeBase 基础字体像素大小
     */
    Q_INVOKABLE void installThemePrimaryFontSizeBase(int fontSizeBase);
    /**
     * @brief 设置基础字体族{Primary.fontFamilyBase}
     * @param familiesBase 基础字体族
     */
    Q_INVOKABLE void installThemePrimaryFontFamiliesBase(const QString &familiesBase);
    /**
     * @brief 设置圆角半径基础大小{Primary.radiusBase}
     * @param radiusBase 基础圆角半径大小
     */
    Q_INVOKABLE void installThemePrimaryRadiusBase(int radiusBase);
    /**
     * @brief 设置动画基础速度
     * @param durationFast [Fast 动画持续时间(ms)]
     * @param durationMid  [Mid  动画持续时间(ms)]
     * @param duratoinSlow [Slow 动画持续时间(ms)]
     */
    Q_INVOKABLE void installThemePrimaryAnimationBase(int durationFast, int durationMid, int durationSlow);
    /**
     * @brief 设置尺寸提示比率
     * @param size  尺寸名
     * @param ratio 比率
     */
    Q_INVOKABLE void installSizeHintRatio(const QString &size, qreal ratio);


    /**
     * @brief 设置Index主题
     * @param themePath 主题路径(为空时重置为默认)
     */
    Q_INVOKABLE void installIndexTheme(const QString &themePath);
    /**
     * @brief 设置Index主题令牌
     * @param token 令牌名
     * @param value 令牌值
     * @warning 支持Token生成函数(genColor/genFont/genFontSize/genRadius)
     */
    Q_INVOKABLE void installIndexToken(const QString &token, const QString &value);

    /**
     * @brief 设置组件主题
     * @param component 组件名称
     * @param themePath 主题路径
     */
    Q_INVOKABLE void installComponentTheme(const QString &component, const QString &themePath);
    /**
     * @brief 设置组件主题令牌
     * @param component 组件名称
     * @param token 令牌名
     * @param value 令牌值
     */
    Q_INVOKABLE void installComponentToken(const QString &component, const QString &token, const QString &value);

signals:
    void animationEnabledChanged();
    void PrimaryChanged();
    void componentThemeChanged(const QString &component);
    void isDarkChanged();
    void darkModeChanged();
    void textRenderTypeChanged();
    void sizeHintChanged();

private:
    bool m_animationEnabled = true;

    Q_DECLARE_PRIVATE(ThemeEngine);
    QScopedPointer<ThemeEnginePrivate> d_ptr;
};

} // namespace qthemekit

#endif // QTHEMEKIT_THEMEENGINE_H
