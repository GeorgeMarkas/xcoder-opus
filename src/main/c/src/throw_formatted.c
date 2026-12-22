#include "xcoder-opus.h"

#define TRANSCODING_FAILED_EXCEPTION "io/github/georgemarkas/xcoder/TranscodingFailedException"

static void throw_transcoding_failed(JNIEnv *env, const char *message) {
    (*env)->ExceptionClear(env);
    jclass exception_class = (*env)->FindClass(
        env, TRANSCODING_FAILED_EXCEPTION);

    if (exception_class == NULL) {
        (*env)->ExceptionDescribe(env); // Print stack trace
        (*env)->ExceptionClear(env);

        // Fall back to RuntimeException since we failed to find TranscodingFailedException
        exception_class = (*env)->FindClass(env, "java/lang/RuntimeException");

        // At this point, just give up
        if (exception_class == NULL) return;
    }

    if ((*env)->ThrowNew(env, exception_class, message) != 0) {
        fprintf(stderr, "ThrowNew failed; original error: %s\n", message);
    }
}

void throw_formatted(JNIEnv *env, const char *format, ...) {
    char message_buffer[256];
    va_list args;

    va_start(args, format);
    const int format_length = vsnprintf(NULL, 0, format, args);
    va_end(args);

    if (format_length < 0) {
        strerror_s(message_buffer, sizeof(message_buffer),errno);
        throw_transcoding_failed(env, message_buffer);
        return;
    }

    va_start(args, format);
    vsnprintf(message_buffer, sizeof(message_buffer), format, args);
    va_end(args);

    throw_transcoding_failed(env, message_buffer);
}
