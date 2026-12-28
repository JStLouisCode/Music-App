# audio-prototype/

Pitch-detection experiments (in C) before the chosen method is ported into
`mobile/lib/infrastructure/` as a `PitchDetector` implementation.

```bash
cd audio-prototype
gcc main.c libs/libportaudio.so.2.0.0 -lm -o build/quiz_test
./build/pitch_test
```
