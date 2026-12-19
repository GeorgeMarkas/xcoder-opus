package io.github.georgemarkas.xcoder;

import java.io.IOException;

@SuppressWarnings("unused")
public class XcoderOpus {

    private static final String LIB_NAME = "xcoder-opus";

    static {
        try {
            NativeLoader.loadLibrary(LIB_NAME);
        } catch (IOException e) {
            throw new ExceptionInInitializerError(e);
        }
    }

    /**
     * Transcode an audio file to Opus.
     *
     * @param inputFile     Input file path
     * @param outputFile    Output file path. The file extension must be that of a compatible container e.g. '.ogg'
     * @param outputBitRate The output bit rate in Hz e.g. 128000
     */
    public static native void transcode(String inputFile, String outputFile, int outputBitRate) throws TranscodingFailedException;

    // Keep Javadoc happy
    private XcoderOpus() {
    }
}
