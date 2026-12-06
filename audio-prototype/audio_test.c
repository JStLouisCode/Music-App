/*
Author: Nam Duong
Date: October 11, 2026

This is for testing if I can get a microphone input.

To run, copy this command into the terminal
cd audio-prototype
cmake --build build
./build/audio_test

To run audio output test,
cd audio-prototype
gcc patest_sine8.c libs/libportaudio.so.2.0.0 -lrt -lm -lasound -ljack -pthread -o build/sound_test
./build/sound_test
It should play a single frequency sine wave for a few seconds, then does it again

To run recording test, 
cd audio-prototype
gcc patest_read_record.c libs/libportaudio.so.2.0.0 -lrt -lm -lasound -ljack -pthread -o build/mic_test
./build/mic_test
It should record for 5 seconds, then playback the recording
If error, please inform Nam about it 
*/

#include <stdio.h>
#include "portaudio.h"

int main() {
    printf("Hello World\n");
    printf("Relearning how to do shit in C gimme a sec\n");

    int x = 5;
    int y = 3;

    int z = x*y;
    printf("z = %d if this equals 15 then hallelujah\n", z);
}