"""Generate QML token objects from component theme JSON files."""

import json
import re
import sys
from pathlib import Path


def token_type(name, value):
    if name.startswith("color") or str(value).startswith("#"):
        return "QColor"
    if name.startswith("fontFamily"):
        return "QString"
    if name.startswith("fontSize"):
        return "int"
    if "radius" in name.lower() or name.startswith(("fontHeight", "fontLineHeight")):
        return "qreal"
    return "QVariant"


def component_styles(files):
    components = {}
    for path in files:
        data = json.loads(path.read_text(encoding="utf-8"))
        if "__component__" not in data:
            components[path.stem] = data

    def resolve(name, parents=()):
        if name in parents:
            raise ValueError("Circular theme import: " + " -> ".join((*parents, name)))
        if name not in components:
            raise ValueError(f"Unknown theme import {name} in {parents[-1]}")
        component = components[name]
        style = {}
        for dependency in component.get("__init__", {}).get("__import__", []):
            style.update(resolve(dependency, (*parents, name)))
        style.update(component.get("__style__", {}))
        return style

    for name in sorted(components):
        yield name, resolve(name)


def generate_type(name, style):
    if not re.fullmatch(r"[A-Z][a-zA-Z0-9_]*", name):
        raise ValueError(f"Invalid component name: {name}")
    fields = []
    defaults = []
    values = []
    default_updates = []
    default_notifications = []
    default_members = []
    override_members = []
    override_flags = []
    signals = []
    for key, value in style.items():
        if not re.fullmatch(r"[a-z_][a-zA-Z0-9_]*", key):
            continue
        kind = token_type(key, value)
        signals.append(f"    void {key}Changed();")
        defaults.append(f'        result.insert(QStringLiteral("{key}"), m_default_{key});')
        values.append(f'        result.insert(QStringLiteral("{key}"), QVariant::fromValue({key}()));')
        default_updates.append(f"""        const {kind} next_{key} = value.value(QStringLiteral("{key}")).value<{kind}>();
        const bool changed_{key} = m_default_{key} != next_{key};
        if (changed_{key}) {{
            m_default_{key} = next_{key};
            defaultsUpdated = true;
        }}""")
        default_notifications.append(f"""        if (changed_{key} && !m_has_{key}) {{
            effectiveValuesChanged = true;
            emit {key}Changed();
        }}""")
        default_members.append(f"    {kind} m_default_{key}{{}};")
        override_members.append(f"    {kind} m_{key}{{}};")
        override_flags.append(f"    bool m_has_{key} = false;")
        fields.append(f"""    Q_PROPERTY({kind} {key} READ {key} WRITE set_{key} RESET reset_{key} NOTIFY {key}Changed FINAL)
    {kind} {key}() const
    {{
        return m_has_{key} ? m_{key} : m_default_{key};
    }}
    void set_{key}(const {kind} &value)
    {{
        if (m_has_{key} && m_{key} == value)
            return;

        const {kind} oldValue = {key}();
        const bool wasEmpty = !hasOverrides();
        m_{key} = value;
        m_has_{key} = true;
        if (oldValue != {key}())
        {{
            emit {key}Changed();
            emit valuesChanged();
        }}
        if (wasEmpty)
            emit hasOverridesChanged();
    }}
    void reset_{key}()
    {{
        if (!m_has_{key})
            return;

        const {kind} oldValue = {key}();
        m_has_{key} = false;
        if (oldValue != {key}())
        {{
            emit {key}Changed();
            emit valuesChanged();
        }}
        if (!hasOverrides())
            emit hasOverridesChanged();
    }}
""")
    return f"""
class {name}Tokens : public QObject
{{
    Q_OBJECT
    QML_NAMED_ELEMENT({name}Tokens)
    Q_PROPERTY(QVariantMap defaults READ defaults WRITE setDefaults NOTIFY defaultsChanged FINAL)
    Q_PROPERTY(QVariantMap values READ values NOTIFY valuesChanged FINAL)
    Q_PROPERTY(bool hasOverrides READ hasOverrides NOTIFY hasOverridesChanged FINAL)

public:
    explicit {name}Tokens(QObject *parent = nullptr)
        : QObject(parent)
    {{
    }}

    Q_DISABLE_COPY({name}Tokens)

    QVariantMap defaults() const
    {{
        QVariantMap result;
{chr(10).join(defaults)}
        return result;
    }}

    QVariantMap values() const
    {{
        QVariantMap result;
{chr(10).join(values)}
        return result;
    }}

    void setDefaults(const QVariantMap &value)
    {{
        // QML bindings can read other tokens as soon as the first signal is emitted.
        bool defaultsUpdated = false;
{chr(10).join(default_updates)}
        if (!defaultsUpdated)
            return;

        bool effectiveValuesChanged = false;
{chr(10).join(default_notifications)}
        emit defaultsChanged();
        if (effectiveValuesChanged)
            emit valuesChanged();
    }}

{''.join(fields)}

signals:
    void defaultsChanged();
    void valuesChanged();
    void hasOverridesChanged();
{chr(10).join(signals)}

private:
{chr(10).join(default_members)}
{chr(10).join(override_members)}
{chr(10).join(override_flags)}

    bool hasOverrides() const
    {{
{chr(10).join(f"        if (m_has_{key}) return true;" for key, value in style.items() if re.fullmatch(r"[a-z_][a-zA-Z0-9_]*", key))}
        return false;
    }}
}};
"""


def main(output, files):
    guard = "QTHEMEKIT_" + re.sub(r"[^a-zA-Z0-9]", "_", output.name).upper()
    header = f"""// Generated by qthemekit. Do not edit.
#ifndef {guard}
#define {guard}

#include <QtCore/QObject>
#include <QtCore/QVariant>
#include <QtCore/QVariantMap>
#include <QtGui/QColor>
#include <QtQml/qqml.h>
"""
    header += "".join(generate_type(name, style) for name, style in component_styles(files))
    header += f"\n#endif // {guard}\n"
    if not output.exists() or output.read_text(encoding="utf-8") != header:
        output.write_text(header, encoding="utf-8")


if __name__ == "__main__":
    main(Path(sys.argv[1]), [Path(arg) for arg in sys.argv[2:]])
