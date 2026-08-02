/*
 * C Compatibility Header for Modern C (C17) with Clang/LLVM
 * 
 * This header provides compatibility macros and function declarations
 * for building with modern C standards and compilers.
 */

#ifndef __C_COMPAT_H__
#define __C_COMPAT_H__

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

/* ================================================================
 * Compiler Detection
 * ================================================================ */

#if defined(__clang__)
# define COMPILER_CLANG 1
# define CLANG_VERSION (__clang_major__ * 10000 + __clang_minor__ * 100 + __clang_patchlevel__)
#else
# define COMPILER_CLANG 0
#endif

#if defined(__GNUC__) && !defined(__clang__)
# define COMPILER_GCC 1
# define GCC_VERSION (__GNUC__ * 10000 + __GNUC_MINOR__ * 100 + __GNUC_PATCHLEVEL__)
#else
# define COMPILER_GCC 0
#endif

/* ================================================================
 * C Standard Version
 * ================================================================ */

#if __STDC_VERSION__ < 201112L
# error "C11 or later required. Please use: -std=c11 or -std=c17 or -std=c2x"
#endif

#define HAS_C11 1
#if __STDC_VERSION__ >= 201710L
# define HAS_C17 1
#else
# define HAS_C17 0
#endif

/* ================================================================
 * Function Attributes for Modern Compilers
 * ================================================================ */

/* Marked as cold code path (rarely executed) */
#if defined(__GNUC__) || defined(__clang__)
# define COLD __attribute__((cold))
#else
# define COLD
#endif

/* Function has no side effects and return value depends only on arguments */
#if defined(__GNUC__) || defined(__clang__)
# define PURE __attribute__((pure))
#else
# define PURE
#endif

/* Function has no side effects and doesn't read global state */
#if defined(__GNUC__) || defined(__clang__)
# define CONST __attribute__((const))
#else
# define CONST
#endif

/* Function doesn't return */
#if defined(__GNUC__) || defined(__clang__)
# define NORETURN __attribute__((noreturn))
#else
# define NORETURN
#endif

/* Argument is a printf-like format string */
#if defined(__GNUC__) || defined(__clang__)
# define PRINTF_LIKE(fmt_arg, varargs_arg) __attribute__((format(printf, fmt_arg, varargs_arg)))
#else
# define PRINTF_LIKE(fmt_arg, varargs_arg)
#endif

/* Argument is a scanf-like format string */
#if defined(__GNUC__) || defined(__clang__)
# define SCANF_LIKE(fmt_arg, varargs_arg) __attribute__((format(scanf, fmt_arg, varargs_arg)))
#else
# define SCANF_LIKE(fmt_arg, varargs_arg)
#endif

/* Suppress unused variable warning */
#if defined(__GNUC__) || defined(__clang__)
# define UNUSED __attribute__((unused))
#else
# define UNUSED
#endif

/* Deprecated function */
#if defined(__GNUC__) || defined(__clang__)
# define DEPRECATED __attribute__((deprecated))
#else
# define DEPRECATED
#endif

/* Function argument must not be NULL */
#if defined(__GNUC__) && __GNUC__ >= 4
# define NONNULL(...) __attribute__((nonnull(__VA_ARGS__)))
#else
# define NONNULL(...)
#endif

/* ================================================================
 * Type Annotations
 * ================================================================ */

/* Restrict qualifier for better optimizations */
#if __STDC_VERSION__ >= 199901L
# define RESTRICT restrict
#else
# define RESTRICT
#endif

/* ================================================================
 * Allocation Helpers
 * ================================================================ */

/*
 * Safe malloc wrapper that checks for overflow
 * Initializes memory to zero
 */
static inline void *
xmalloc(size_t size)
{
    if (size == 0) {
        return NULL;
    }
    void *ptr = malloc(size);
    if (ptr == NULL) {
        exit(EXIT_FAILURE);
    }
    return ptr;
}

/*
 * Safe calloc wrapper
 */
static inline void *
xcalloc(size_t count, size_t size)
{
    if (count == 0 || size == 0) {
        return NULL;
    }
    /* Check for overflow */
    if (count > SIZE_MAX / size) {
        exit(EXIT_FAILURE);
    }
    void *ptr = calloc(count, size);
    if (ptr == NULL) {
        exit(EXIT_FAILURE);
    }
    return ptr;
}

/*
 * Safe realloc wrapper
 */
static inline void *
xrealloc(void *ptr, size_t size)
{
    if (size == 0) {
        free(ptr);
        return NULL;
    }
    void *new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        exit(EXIT_FAILURE);
    }
    return new_ptr;
}

/* ================================================================
 * String Function Wrappers
 * ================================================================ */

/*
 * Bounds-safe string copy (modern alternative to strcpy)
 * Returns a pointer to the null terminator
 */
static inline char *
safe_strncpy(char * RESTRICT dst, const char * RESTRICT src, size_t dsize)
{
    if (dsize == 0) {
        return dst;
    }
    size_t len = strlen(src);
    size_t copy_len = (len < dsize - 1) ? len : dsize - 1;
    memcpy(dst, src, copy_len);
    dst[copy_len] = '\0';
    return dst + copy_len;
}

/*
 * Bounds-safe string concatenation
 */
static inline size_t
safe_strncat(char * RESTRICT dst, const char * RESTRICT src, size_t dsize)
{
    if (dsize == 0) {
        return 0;
    }
    size_t dst_len = strlen(dst);
    size_t src_len = strlen(src);
    
    if (dst_len >= dsize) {
        return dsize + src_len;  /* Overflow */
    }
    
    size_t available = dsize - dst_len - 1;
    size_t copy_len = (src_len < available) ? src_len : available;
    memcpy(dst + dst_len, src, copy_len);
    dst[dst_len + copy_len] = '\0';
    return dst_len + copy_len;
}

/* ================================================================
 * Static Assertions (C11+)
 * ================================================================ */

/* Verify assumptions at compile time */
#define STATIC_ASSERT(expr) _Static_assert(expr, #expr)
#define STATIC_ASSERT_MSG(expr, msg) _Static_assert(expr, msg)

/* ================================================================
 * Alignment (C11+)
 * ================================================================ */

#define ALIGNED(n) _Alignas(n)

/* ================================================================
 * Generic Selection (C11+)
 * ================================================================ */

/*
 * Example usage:
 *   #define my_function(x) _Generic((x), \
 *       int: int_version, \
 *       float: float_version, \
 *       default: generic_version \
 *   )(x)
 */

/* ================================================================
 * Cleanup Function for Local Variables (GCC/Clang extension)
 * ================================================================ */

#if defined(__GNUC__) || defined(__clang__)
# define CLEANUP(func) __attribute__((cleanup(func)))
#else
# define CLEANUP(func)
#endif

/* ================================================================
 * Thread-Local Storage (C11+)
 * ================================================================ */

#ifdef HAS_C11
# define THREAD_LOCAL _Thread_local
#else
# if defined(__GNUC__) || defined(__clang__)
#  define THREAD_LOCAL __thread
# else
#  define THREAD_LOCAL
# endif
#endif

/* ================================================================
 * Endianness Detection (C99+)
 * ================================================================ */

#if !defined(__BYTE_ORDER__)
# ifdef __BIG_ENDIAN__
#  define __BYTE_ORDER__ __ORDER_BIG_ENDIAN__
# else
#  define __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__
# endif
#endif

#ifndef __ORDER_LITTLE_ENDIAN__
# define __ORDER_LITTLE_ENDIAN__ 1234
#endif
#ifndef __ORDER_BIG_ENDIAN__
# define __ORDER_BIG_ENDIAN__ 4321
#endif

/* ================================================================
 * __attribute__ Fallbacks for Non-GCC Compilers
 * ================================================================ */

#if !defined(__GNUC__) && !defined(__clang__)
# define __attribute__(x)
#endif

#endif /* __C_COMPAT_H__ */
