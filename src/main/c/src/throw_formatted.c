#include "xcoder-opus.h"

#define TRANSCODING_FAILED_EXCEPTION "io/github/georgemarkas/xcoder/TranscodingFailedException"

static void throw_transcoding_failed(JNIEnv *env, const char *message) {
    (*env)->ExceptionClear(env);
    jclass exception_class = (*env)->FindClass(env,
                                               TRANSCODING_FAILED_EXCEPTION);
    if (exception_class == NULL) {
        (*env)->ExceptionDescribe(env); // Print error stack trace
        (*env)->ExceptionClear(env);

        // Fall back to RuntimeException
        exception_class = (*env)->FindClass(env, "java/lang/RuntimeException");
        // At this point, just give up
        if (exception_class == NULL) return;
    }

    if ((*env)->ThrowNew(env, exception_class, message) != 0)
        fprintf(stderr, "ThrowNew failed; original error: %s\n", message);
}

void throw_formatted(JNIEnv *env, const char *format, ...) {
    va_list args;

    va_start(args, format);
    const int length = vsnprintf(NULL, 0, format, args);
    va_end(args);

    if (length < 0) {
        throw_transcoding_failed(env, "Failed to format message\n");
        return;
    }

    char *message = malloc(length + 1);
    if (message == NULL) {
        throw_transcoding_failed(env, "Failed to allocate message buffer\n");
        return;
    }

    va_start(args, format);
    vsnprintf(message, length + 1, format, args);
    va_end(args);

    throw_transcoding_failed(env, message);
    free(message);
}
