#include "xcoder-opus.h"

int init_packet(AVPacket **packet, JNIEnv *env) {
    if (!((*packet = av_packet_alloc()))) {
        throw_formatted(env, "Failed to allocate packet");
        return AVERROR(ENOMEM);
    }

    return 0;
}