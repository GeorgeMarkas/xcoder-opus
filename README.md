![Maven Central Version](https://img.shields.io/maven-central/v/io.github.georgemarkas/xcoder-opus?style=flat-square&color=orange)
![GitHub License](https://img.shields.io/github/license/GeorgeMarkas/xcoder-opus?style=flat-square)

# xcoder-opus
Single purpose transcoder outputting Opus encapsulated in compatible container formats.
It uses [Libav](https://github.com/libav/libav) and it has been adapted from [this example](https://github.com/FFmpeg/FFmpeg/blob/master/doc/examples/transcode_aac.c).

## Compatability
- **Java**: 8 and above (tested on JDK 21 and 25) 
- **OS**: Linux x86-64
- **Libav**: version 6.1.1 of `libavcodec`, `libavformat`, `libavutil` and `libswresample`. To use a different Libav version, you can build the native shared library linking against said version; check [BUILD.md](builder/BUILD.md).

## Install
With Maven, add the dependency to your `pom.xml`:
```xml
<dependency>
    <groupId>io.github.georgemarkas</groupId>
    <artifactId>xcoder-opus</artifactId>
    <version>2.0.0</version>
</dependency>
```

## Usage
```java
import io.github.georgemarkas.xcoder.XcoderOpus;

public class Main {
    private static final String inputFile = "/path/to/input/file.wav";
    private static final String outputFile = "/path/to/output/file.ogg";
    private static final int outputBitRate = 128000;
    
    public static void main(String[] args) {
        XcoderOpus.transcode(inputFile, outputFile, outputBitRate);
    }
}
```

### NOTICE
This project uses libav (libavformat, libavcodec, libavutil, libswresample),
which are licensed under the GNU Lesser General Public License v2.1 or later.
See https://ffmpeg.org/legal.html for more information.