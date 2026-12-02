#include <stdlib.h>
#include <stdio.h>
#include <cstring>
#include <math.h>

#include <portaudio.h>
#include "libs/dywapitchtrack.h"

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 1024 //1024, minFreq = 130 or 2048, minFreq = 65

//YES GLOBAL VARIABLES, FUCK YOU I DO WHATEVER I WANT
float minFreq = 130;
float targetFreq = 261.5; //261.5 for C4, 440 for A4, 523.3 for C5
static dywapitchtracker pitchTracker;

static void checkErr(PaError err) {
    if (err != paNoError) {
        printf("PortAudio error: %s\n", Pa_GetErrorText(err));
        exit(EXIT_FAILURE);
    }
}

static int patestCallback(
    const void* inputBuffer, void* outputBuffer, unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags,
    void* userData
) {
    float* in = (float*)inputBuffer;
    (void)outputBuffer;

    float vol_l = 0;
    float vol_r = 0;

    for (unsigned long i = 0; i < framesPerBuffer * 2; i += 2) {
        vol_l = fmax(vol_l, std::abs(in[i]));
        vol_r = fmax(vol_r, std::abs(in[i+1]));
        //printf("%f %f \n", vol_l, vol_r);
    }
    fflush(stdout);

    memset(&pitchTracker, 0, sizeof(pitchTracker));

    int requiredSamples = dywapitch_neededsamplecount(minFreq);
    double detectedPitch = 2*dywapitch_computepitch(&pitchTracker, in, 0, requiredSamples);
    
    printf("Target Frequency: %f Hz\n", targetFreq);
    printf("Detected Frequency: %f Hz\n", detectedPitch);

    return 0;
}

int main() {
    PaError err;
    err = Pa_Initialize();
    checkErr(err);

    int numDevices = Pa_GetDeviceCount();
    printf("Number of devices: %d\n", numDevices);
    
    if (numDevices < 0) {
        printf("Error getting device count.\n");
        exit(EXIT_FAILURE);
    } else if (numDevices == 0) {
        printf("There are no available audio devices on this machine.\n");
        exit(EXIT_SUCCESS);
    }

    const PaDeviceInfo* deviceInfo;
    for (int i = 0; i < numDevices; i++) {
        deviceInfo = Pa_GetDeviceInfo(i);
        printf("Device %d:\n", i);
        printf("  name: %s\n", deviceInfo->name);
        printf("  maxInputChannels: %d\n", deviceInfo->maxInputChannels);
        printf("  maxOutputChannels: %d\n", deviceInfo->maxOutputChannels);
        printf("  defaultSampleRate: %f\n", deviceInfo->defaultSampleRate);
    }

    int device = 4;

    PaStreamParameters inputParameters;
    PaStreamParameters outputParameters;

    memset(&inputParameters, 0, sizeof(inputParameters));
    inputParameters.channelCount = 2;
    inputParameters.device = device;
    inputParameters.hostApiSpecificStreamInfo = NULL;
    inputParameters.sampleFormat = paFloat32;
    inputParameters.suggestedLatency = Pa_GetDeviceInfo(device)->defaultLowInputLatency;

    memset(&outputParameters, 0, sizeof(outputParameters));
    outputParameters.channelCount = 0;
    outputParameters.device = device;
    outputParameters.hostApiSpecificStreamInfo = NULL;
    outputParameters.sampleFormat = paFloat32;
    outputParameters.suggestedLatency = Pa_GetDeviceInfo(device)->defaultLowInputLatency;

    dywapitch_inittracking(&pitchTracker);

    memset(&pitchTracker, 0, sizeof(pitchTracker));

    PaStream* stream;
    err = Pa_OpenStream(
        &stream,
        &inputParameters,
        NULL, //&outputParameters,
        SAMPLE_RATE,
        FRAMES_PER_BUFFER,
        paNoFlag,
        patestCallback,
        NULL
    );
    checkErr(err);

    err = Pa_StartStream(stream);
    checkErr(err);

    Pa_Sleep(30 * 1000);

    err = Pa_StopStream(stream);
    checkErr(err);

    err = Pa_CloseStream(stream);
    checkErr(err);

    err = Pa_Terminate();
    checkErr(err);

    return EXIT_SUCCESS;
}
