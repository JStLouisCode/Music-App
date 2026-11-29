#ifndef AUBIO_CONFIG_H
#define AUBIO_CONFIG_H

/* Standard C headers */
#define HAVE_STDLIB_H 1
#define HAVE_STDIO_H 1
#define HAVE_MATH_H 1
#define HAVE_STRING_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STDARG_H 1

/* Built-in WAV support (no external dependencies required) */
#define HAVE_WAVREAD 1
#define HAVE_WAVWRITE 1

/* Optional: Enable C99 complex numbers if not using MSVC */
#define HAVE_C99_VARARGS_MACROS 1
#define HAVE_COMPLEX_H 1

/* Optional external libraries (uncomment only if installed & linked) */
// #define HAVE_FFTW3 1
// #define HAVE_FFTW3F 1
// #define HAVE_ACCELERATE 1   /* macOS / iOS vDSP */
// #define HAVE_SNDFILE 1
// #define HAVE_LIBAV 1
// #define HAVE_SAMPLERATE 1

#endif /* AUBIO_CONFIG_H */

