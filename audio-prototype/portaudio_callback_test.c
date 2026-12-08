//To run enter these commands into terminal:
//gcc portaudio_callback_test.c libs/libportaudio.so.2.0.0 -o build/pitch_test
//./build/pitch_test

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <portaudio.h>
#include "dywapitchtrack.c"
#include "notes.h"

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 2048 //1024, minFreq = 130 or 2048, minFreq = 65
#define TWELFTH_ROOT_OF_2 1.059463094
#define MAX_QUEUE_SIZE 8
#define NOTE_TOLERANCE 25
#define A4_FREQUENCY 440

//YES GLOBAL VARIABLES, FUCK YOU I DO WHATEVER I WANT
float minFreq = 65;
static dywapitchtracker pitchTracker;
float queue[MAX_QUEUE_SIZE];
float calibratedNote = A4_FREQUENCY;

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

static int paCallbackCalibrate(
    const void* inputBuffer, void* outputBuffer, unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo* timeInfo, PaStreamCallbackFlags statusFlags,
    void* userData
) {
    float* in = (float*)inputBuffer;
    (void)outputBuffer;

    memset(&pitchTracker, 0, sizeof(pitchTracker));

    int requiredSamples = dywapitch_neededsamplecount(minFreq);
    double detectedPitch = 2*dywapitch_computepitch(&pitchTracker, in, 0, requiredSamples);

    queue_add(queue, detectedPitch);
    float avgPitch = 0.00;
    for(int i=0; i<MAX_QUEUE_SIZE; i++){
        avgPitch += queue[i];
    }
    avgPitch /= MAX_QUEUE_SIZE;
    calibratedNote = avgPitch;

    printf("Average Detected Frequency: %.2f Hz | ", calibratedNote);
    printf("Current Detected Frequency: %.2f Hz \n", detectedPitch);

    fflush(stdout);
    return 0;
}

static int paCallbackMain(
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

    float calibrationRatio = calibratedNote/A4_FREQUENCY;
    note_t closestPitch;
    int num_pitches = sizeof(pitches) / sizeof(pitches[0]);
    int i=0;
    for (i=0; i<num_pitches; i++){
        if (pitches[i].frequency*calibrationRatio >= avgPitch){
            break;
        }
    }
    if (i == num_pitches) {
        closestPitch = pitches[i];
    }
    else{
        if((pitches[i].frequency*calibrationRatio-avgPitch) <= (avgPitch-pitches[i-1].frequency*calibrationRatio)){
            closestPitch = pitches[i];
        }
        else{
            closestPitch = pitches[i-1];
        }
    }
    closestPitch.frequency = closestPitch.frequency*calibrationRatio;

    float centDifference;
    if(closestPitch.frequency == 0){
        centDifference = 0.00;
    }
    else{
        centDifference = 100*(avgPitch-closestPitch.frequency)/((closestPitch.frequency*TWELFTH_ROOT_OF_2)-closestPitch.frequency);
    }

    printf("Closest Note: %s Cents off: %.2f | ", closestPitch.note_name, centDifference);
    printf("Average Detected Frequency: %.2f Hz | ", avgPitch);
    printf("Current Detected Frequency: %.2f Hz | ", detectedPitch);
    if(abs(centDifference) <= NOTE_TOLERANCE){
        printf("Wow! That's a %s!\n", closestPitch.note_name);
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

    char playerTuned;
    printf("Do you want me to tune myself to your instrument? (Y/N): ");
    scanf(" %c", &playerTuned);

    if(playerTuned == 'Y' || playerTuned == 'y'){
        printf("Please play an A4 for me, and I will tune myself according to your tone!\n");
        printf("Recording in 3...\n");
        sleep(1);
        printf("2...\n");
        sleep(1);
        printf("1...\n");
        sleep(1);

        PaStream* stream;
        err = Pa_OpenStream(
            &stream,
            &inputParameters,
            NULL, //&outputParameters,
            SAMPLE_RATE,
            FRAMES_PER_BUFFER,
            paNoFlag,
            paCallbackCalibrate,
            NULL
        );
        checkErr(err);

        err = Pa_StartStream(stream);
        checkErr(err);

        Pa_Sleep(2 * 1000);

        err = Pa_StopStream(stream);
        checkErr(err);

        err = Pa_CloseStream(stream);
        checkErr(err);

        printf("Okay! That note is about %f Hz, so I will calibrate according to that!\n", calibratedNote);
        queue_init(queue);
        Pa_Sleep(1.5 * 1000);
    }
    else if(playerTuned == 'N' || playerTuned == 'n'){
        printf("That's okay! Tuning to A4 = 440Hz instead!\n");
        sleep(2);
    }
    else{
        printf("Invalid answer, so I'm going to assume the answer is no and tune to A4 = 440Hz.\n");
        sleep(2);
    }

    PaStream* stream;
    err = Pa_OpenStream(
        &stream,
        &inputParameters,
        NULL, //&outputParameters,
        SAMPLE_RATE,
        FRAMES_PER_BUFFER,
        paNoFlag,
        paCallbackMain,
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
