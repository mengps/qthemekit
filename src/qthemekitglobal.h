#pragma once

#include <QtCore/qglobal.h>

#if defined(QTHEMEKIT_STATIC)
#  define QTHEMEKIT_EXPORT
#elif defined(QTHEMEKIT_LIBRARY)
#  define QTHEMEKIT_EXPORT Q_DECL_EXPORT
#else
#  define QTHEMEKIT_EXPORT Q_DECL_IMPORT
#endif
