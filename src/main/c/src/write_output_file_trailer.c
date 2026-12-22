#include "xcoder-opus.h"

int write_output_file_trailer(AVFormatContext *output_format_ctx, JNIEnv *env) {
    const int ret = av_write_trailer(output_format_ctx);
    if (ret < 0) {
        throw_formatted(env, "Could not write output file trailer (error '%s')\n",
                      av_err2str(ret));
        return ret;
    }

    return 0;
}