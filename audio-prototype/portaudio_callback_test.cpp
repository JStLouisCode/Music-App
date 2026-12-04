#include <stdlib.h>
#include <stdio.h>
#include <cstring>
#include <math.h>

#include <portaudio.h>
#include "libs/dywapitchtrack.h"
#include "notes.h"

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 2048 //1024, minFreq = 130 or 2048, minFreq = 65
#define TWELFTH_ROOT_OF_2 1.059463094
#define MAX_QUEUE_SIZE 8
#define NOTE_TOLERANCE 25

//YES GLOBAL VARIABLES, FUCK YOU I DO WHATEVER I WANT
float minFreq = 65;
float targetFreq = 261.5; //261.5 for C4, 440 for A4, 523.3 for C5
static dywapitchtracker pitchTracker;
float queue[MAX_QUEUE_SIZE];

static void checkErr(PaError err) {
    if (err != paNoError) {
        printf("PortAudio error: %s\n", Pa_GetErrorText(err));
        exit(EXIT_FAILURE);
    }
}

void queue_init(float* q){
    for(int i=0; i<MAX_QUEUE_SIZE; i++){
        *(q+i) = 0.00;
    }
}

void queue_add(float* q, float value){
    for(int i=0; i<MAX_QUEUE_SIZE-1; i++){
        *(q+MAX_QUEUE_SIZE-i-1) = *(q+MAX_QUEUE_SIZE-i-2);
    }
    *q = value;
}

static int patestCallback(
    const void* inputBuffer, void* outputBuffer, unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags,
    void* userData
) {
    float* in = (float*)inputBuffer;
    (void)outputBuffer;

    /*
    float vol_l = 0;
    float vol_r = 0;

    for (unsigned long i = 0; i < framesPerBuffer * 2; i += 2) {
        vol_l = fmax(vol_l, std::abs(in[i]));
        vol_r = fmax(vol_r, std::abs(in[i+1]));
        //printf("%f %f \n", vol_l, vol_r);
    }
    */

    memset(&pitchTracker, 0, sizeof(pitchTracker));

    int requiredSamples = dywapitch_neededsamplecount(minFreq);
    double detectedPitch = 2*dywapitch_computepitch(&pitchTracker, in, 0, requiredSamples);

    queue_add(queue, detectedPitch);
    float avgPitch = 0.00;
    for(int i=0; i<MAX_QUEUE_SIZE; i++){
        avgPitch += queue[i];
    }
    avgPitch /= MAX_QUEUE_SIZE;

    note_t* closestPitch;
    int num_pitches = sizeof(pitches) / sizeof(pitches[0]);
    int i=0;
    for (i=0; i<num_pitches; i++){
        if (pitches[i].frequency >= avgPitch){
            break;
        }
    }
    if (i == num_pitches) {
        closestPitch = &pitches[i];
    }
    else{
        if((pitches[i].frequency-avgPitch) <= (avgPitch-pitches[i-1].frequency)){
            closestPitch = &pitches[i];
        }
        else{
            closestPitch = &pitches[i-1];
        }
    }

    float centDifference;
    if(closestPitch->frequency == 0){
        centDifference = 0.00;
    }
    else{
        centDifference = 100*(avgPitch-closestPitch->frequency)/((closestPitch->frequency*TWELFTH_ROOT_OF_2)-closestPitch->frequency);
    }

    /*
    printf("Closest Note: %s Cents off: %.2f | ", closestPitch->note_name, centDifference);
    printf("Detected Frequency: %.2f Hz\n", detectedPitch);
    */

    printf("Closest Note: %s Cents off: %.2f | ", closestPitch->note_name, centDifference);
    printf("Average Detected Frequency: %.2f Hz | ", avgPitch);
    printf("Current Detected Frequency: %.2f Hz | ", detectedPitch);
    if(abs(centDifference) <= NOTE_TOLERANCE){
        printf("Wow! That's a %s!\n", closestPitch->note_name);
    }
    else{
        printf("\n");
    }

    fflush(stdout);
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

    memset(&inputParameters, 0, sizeof(inputParameters));
    inputParameters.channelCount = 2;
    inputParameters.device = device;
    inputParameters.hostApiSpecificStreamInfo = NULL;
    inputParameters.sampleFormat = paFloat32;
    inputParameters.suggestedLatency = Pa_GetDeviceInfo(device)->defaultLowInputLatency;

    dywapitch_inittracking(&pitchTracker);
    memset(&pitchTracker, 0, sizeof(pitchTracker));

    queue_init(queue);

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

    Pa_Sleep(60 * 1000);

    err = Pa_StopStream(stream);
    checkErr(err);

    err = Pa_CloseStream(stream);
    checkErr(err);

    err = Pa_Terminate();
    checkErr(err);

    /*
    int num_pitches = sizeof(pitches) / sizeof(pitches[0]);

    for (int i=0; i<num_pitches; i++){
        printf("%f\n", pitches[i].frequency);
    }
    */

    return EXIT_SUCCESS;
}
