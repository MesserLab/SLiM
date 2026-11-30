#-------------------------------------------------
#
# Project created by QtCreator 2019-07-10T21:52:05
#
#-------------------------------------------------

QT       -= core gui

TEMPLATE = lib
CONFIG += staticlib


# Uncomment this line for a production build, to build for both Intel and Apple Silicon.  This only works with Qt6;
# Qt5 for macOS is built for Intel only.  Uncomment this for all components or you will get link errors.
#QMAKE_APPLE_DEVICE_ARCHS = x86_64 arm64


# Uncomment the lines below to enable ASAN (Address Sanitizer), for debugging of memory issues, in every
# .pro file project-wide.  See https://clang.llvm.org/docs/AddressSanitizer.html for discussion of ASAN
# Also set the ASAN_OPTIONS env. variable, in the Run Settings section of the Project tab in Qt Creator, to
# strict_string_checks=1:detect_stack_use_after_return=1:check_initialization_order=1:strict_init_order=1
# This also enables undefined behavior sanitizing, in conjunction with ASAN, because why not.
#CONFIG += sanitizer sanitize_address sanitize_undefined


# BCH 4/8/2026: I force AVX2 and FMA on for x86_64 builds (true since 2013), and NEON on for ARM64 builds
# (true since forever), without the compiler capability testing done in CMakeFlags.txt.  This is a hack;
# if it breaks things for an end user they can build with CMake instead or disable these defines.  Note
# that building in Qt Creator is not the primary supported build method for SLiM, and is probably mostly
# used only by me; I just want this on for development.  See https://github.com/MesserLab/SLiM/issues/598.
# Note that these settings are set in eidos.pro, core.pro, and QtSLiM.pro.
message("Target architecture is: $${QMAKE_TARGET.arch}")

@contains(QMAKE_TARGET.arch, x86_64) {
QMAKE_CFLAGS += -Xarch_x86_64 -mavx2 -Xarch_x86_64 -mfma
QMAKE_CXXFLAGS += -Xarch_x86_64 -mavx2 -Xarch_x86_64 -mfma

QMAKE_CFLAGS += -Xarch_x86_64 -DEIDOS_HAS_AVX2=1 -Xarch_x86_64 -DEIDOS_HAS_FMA=1
QMAKE_CXXFLAGS += -Xarch_x86_64 -DEIDOS_HAS_AVX2=1 -Xarch_x86_64 -DEIDOS_HAS_FMA=1
}@

@contains(QMAKE_TARGET.arch, arm64) {
QMAKE_CFLAGS += -Xarch_arm64 -DEIDOS_HAS_NEON=1
QMAKE_CXXFLAGS += -Xarch_arm64 -DEIDOS_HAS_NEON=1
}


# Set up to build QtSLiM; note that these settings are set in eidos.pro, core.pro, and QtSLiM.pro
DEFINES += EIDOS_GUI
DEFINES += SLIMGUI=1

# The Qt Creator (qmake) build does not apply per-file SIMD compiler flags, so
# it builds the scalar SIMD kernels only.  The CMake build provides the full
# runtime SIMD dispatch (scalar / SSE4.2 / AVX2+FMA / NEON).  See eidos_simd.h.
DEFINES += EIDOS_SUPPRESS_SIMD_DISPATCH

CONFIG -= qt
CONFIG += c++11
CONFIG += c11
QMAKE_CFLAGS += -std=c11
QMAKE_CFLAGS_DEBUG += -g -Og -DDEBUG=1 -DSLIMPROFILING=0
QMAKE_CFLAGS_RELEASE += -O3 -DSLIMPROFILING=1
QMAKE_CXXFLAGS_DEBUG += -g -Og -DDEBUG=1 -DSLIMPROFILING=0
QMAKE_CXXFLAGS_RELEASE += -O3 -DSLIMPROFILING=1

# get rid of spurious errors on Ubuntu, for now
linux-*: {
    QMAKE_CXXFLAGS += -Wno-unknown-pragmas -Wno-attributes -Wno-unused-parameter
}


# prevent link dependency cycles
QMAKE_LFLAGS += $$QMAKE_LFLAGS_NOUNDEF

# gsl library dependency
win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../gsl/release/ -lgsl
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../gsl/debug/ -lgsl
else:unix: LIBS += -L$$OUT_PWD/../gsl/ -lgsl
INCLUDEPATH += $$PWD/../gsl $$PWD/../gsl/blas $$PWD/../gsl/block $$PWD/../gsl/cblas $$PWD/../gsl/cdf
INCLUDEPATH += $$PWD/../gsl/complex $$PWD/../gsl/err $$PWD/../gsl/interpolation $$PWD/../gsl/linalg $$PWD/../gsl/matrix
INCLUDEPATH += $$PWD/../gsl/permutation $$PWD/../gsl/randist $$PWD/../gsl/rng $$PWD/../gsl/specfunc $$PWD/../gsl/sys
INCLUDEPATH += $$PWD/../gsl/vector
DEPENDPATH += $$PWD/../gsl
win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../gsl/release/libgsl.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../gsl/debug/libgsl.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../gsl/release/gsl.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../gsl/debug/gsl.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../gsl/libgsl.a

# eidos_zlib dependency
win32:CONFIG(release, debug|release): LIBS += -L$$OUT_PWD/../eidos_zlib/release/ -leidos_zlib
else:win32:CONFIG(debug, debug|release): LIBS += -L$$OUT_PWD/../eidos_zlib/debug/ -leidos_zlib
else:unix: LIBS += -L$$OUT_PWD/../eidos_zlib/ -leidos_zlib
INCLUDEPATH += $$PWD/../eidos_zlib
DEPENDPATH += $$PWD/../eidos_zlib
win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../eidos_zlib/release/libeidos_zlib.a
else:win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../eidos_zlib/debug/libeidos_zlib.a
else:win32:!win32-g++:CONFIG(release, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../eidos_zlib/release/eidos_zlib.lib
else:win32:!win32-g++:CONFIG(debug, debug|release): PRE_TARGETDEPS += $$OUT_PWD/../eidos_zlib/debug/eidos_zlib.lib
else:unix: PRE_TARGETDEPS += $$OUT_PWD/../eidos_zlib/libeidos_zlib.a


SOURCES += \
    eidos_ast_node.cpp \
    eidos_beep.cpp \
    eidos_call_signature.cpp \
    eidos_class_DataFrame.cpp \
    eidos_class_Dictionary.cpp \
    eidos_class_Image.cpp \
    eidos_class_Object.cpp \
    eidos_class_Palette.cpp \
    eidos_class_TestElement.cpp \
    eidos_functions.cpp \
    eidos_functions_colors.cpp \
    eidos_functions_distributions.cpp \
    eidos_functions_files.cpp \
    eidos_functions_math.cpp \
    eidos_functions_matrices.cpp \
    eidos_functions_other.cpp \
    eidos_functions_stats.cpp \
    eidos_functions_strings.cpp \
    eidos_functions_values.cpp \
    eidos_globals.cpp \
    eidos_interpreter.cpp \
    eidos_property_signature.cpp \
    eidos_rng.cpp \
    eidos_script.cpp \
    eidos_simd.cpp \
    eidos_simd_avx2.cpp \
    eidos_simd_neon.cpp \
    eidos_simd_scalar.cpp \
    eidos_simd_sse42.cpp \
    eidos_sorting.cpp \
    eidos_symbol_table.cpp \
    eidos_test.cpp \
    eidos_test_functions_math.cpp \
    eidos_test_functions_other.cpp \
    eidos_test_functions_statistics.cpp \
    eidos_test_functions_vector.cpp \
    eidos_test_operators_arithmetic.cpp \
    eidos_test_operators_comparison.cpp \
    eidos_test_operators_other.cpp \
    eidos_token.cpp \
    eidos_type_interpreter.cpp \
    eidos_type_table.cpp \
    eidos_value.cpp \
    lodepng.cpp

HEADERS += \
    eidos_ast_node.h \
    eidos_beep.h \
    eidos_call_signature.h \
	eidos_class_DataFrame.h \
    eidos_class_Dictionary.h \
    eidos_class_Object.h \
	eidos_class_Palette.h \
    eidos_class_TestElement.h \
    eidos_class_Image.h \
    eidos_functions.h \
    eidos_globals.h \
    eidos_interpreter.h \
    eidos_intrusive_ptr.h \
    eidos_object_pool.h \
    eidos_property_signature.h \
    eidos_rng.h \
    eidos_script.h \
	eidos_simd.h \
	eidos_simd_impl.h \
	eidos_sorting.h \
    eidos_symbol_table.h \
    eidos_test_builtins.h \
    eidos_test.h \
    eidos_tinycolormap.h \
    eidos_token.h \
    eidos_type_interpreter.h \
    eidos_type_table.h \
    eidos_value.h \
	json.hpp \
	json_fwd.hpp \
    lodepng.h \
    robin_hood.h


