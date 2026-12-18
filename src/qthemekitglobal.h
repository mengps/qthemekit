#ifndef QTHEMEKIT_GLOBAL_H
#define QTHEMEKIT_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(QTHEMEKIT_STATIC)
#  define QTHEMEKIT_EXPORT
#elif defined(QTHEMEKIT_LIBRARY)
#  define QTHEMEKIT_EXPORT Q_DECL_EXPORT
#else
#  define QTHEMEKIT_EXPORT Q_DECL_IMPORT
#endif

#endif // QTHEMEKIT_GLOBAL_H
