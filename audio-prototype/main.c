//To run enter these commands into terminal:
// cd audio-prototype
// gcc main.c libs/libportaudio.so.2.0.0 -lm -o build/quiz_test
// ./build/pitch_test

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#include <portaudio.h>
#include "dywapitchtrack.c"
#include "notes.h"

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 2048 //1024, minFreq = 130 or 2048, minFreq = 65 or 4096, minFreq = 33 or 8192, minFreq = 17
#define TWELFTH_ROOT_OF_2 1.059463094
#define MAX_QUEUE_SIZE 8
#define NOTE_TOLERANCE 25
#define A4_FREQUENCY 440
#define QUIZ_TIME 2

//YES GLOBAL VARIABLES, FUCK YOU I DO WHATEVER I WANT
float minFreq = 65;
static dywapitchtracker pitchTracker;
float queue[MAX_QUEUE_SIZE];
float calibratedNote = A4_FREQUENCY;
note_t quiz_note;
note_t played_note;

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

static int paCallbackCalibrate( //Callback function for the calibration procedure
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

static int paCallbackMain( //Callback function for main audio pitch detection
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
    note_t closest_pitch;
    int num_pitches = sizeof(pitches) / sizeof(pitches[0]);
    int i=0;
    for (i=0; i<num_pitches; i++){
        if (pitches[i].frequency*calibrationRatio >= avgPitch){
            break;
        }
    }
    if (i == num_pitches) {
        closest_pitch = pitches[i];
    }
    else{
        if((pitches[i].frequency*calibrationRatio-avgPitch) <= (avgPitch-pitches[i-1].frequency*calibrationRatio)){
            closest_pitch = pitches[i];
        }
        else{
            closest_pitch = pitches[i-1];
        }
    }
    closest_pitch.frequency = closest_pitch.frequency*calibrationRatio;

    float centDifference;
    if(closest_pitch.frequency == 0){
        centDifference = 0.00;
    }
    else{
        centDifference = 100*(avgPitch-closest_pitch.frequency)/((closest_pitch.frequency*TWELFTH_ROOT_OF_2)-closest_pitch.frequency);
    }

    printf("Closest Note: %s Cents off: %.2f | ", closest_pitch.note_name, centDifference);
    printf("Average Detected Frequency: %.2f Hz | ", avgPitch);
    printf("Current Detected Frequency: %.2f Hz | ", detectedPitch);
    if(abs(centDifference) <= NOTE_TOLERANCE){
        printf("Wow! That's a %s!\n", closest_pitch.note_name);
    }
    else{
        printf("\n");
    }

    played_note = closest_pitch;
    fflush(stdout);
    return 0;
}

int rand_int(int lowerBound, int upperBound){ //Returns random integer between the bounds, both inclusive.
    int divisor = RAND_MAX/(upperBound-lowerBound+1);
    int retval;

    do {
        srand(time(NULL));
        retval = rand() / divisor;
    } while (retval > upperBound-lowerBound);

    return retval + lowerBound;
}

void askQuizQuestion(int lowerNoteBound, int upperNoteBound){ //Asks player to play a certain note
    quiz_note = pitches[rand_int(lowerNoteBound, upperNoteBound)];
    printf("Okay, please play me a %s!\n", quiz_note.note_name);
    Pa_Sleep(2*1000);
}

int isNoteCorrect(){ //Checks if note played is correct, returns 1 if correct, 0 if not.
    if(strcmp(quiz_note.note_name, played_note.note_name) == 0){
        return 1;
    }
    return 0;
}

int noteToIndex(char* note){ //Converts note name to index in pitches[].
    int index;
    int numNotes = sizeof(pitches) / sizeof(pitches[0]);

    for (index = 0; index < numNotes; index++){
        if(strcmp(pitches[index].note_name, note) == 0){
            return index;
        }
    }
    return -1;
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
    }
    else if(playerTuned == 'N' || playerTuned == 'n'){
        printf("That's okay! Tuning to A4 = 440Hz instead!\n");
    }
    else{
        printf("Invalid answer, so I'm going to assume the answer is no and tune to A4 = 440Hz.\n");
    }
    Pa_Sleep(1.5 * 1000);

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
    
    char quizMode;
    printf("Do you want to activate quiz mode? (Y/N): ");
    scanf(" %c", &quizMode);

    if(quizMode == 'Y' || quizMode == 'y'){
        int score = 0;
        int numQuestions = 10;
        printf("Okay, entering quiz mode! There will be %d questions, all you have to do is play the requested note!\n", numQuestions);
        Pa_Sleep(1*1000);

        for(int i=0; i < numQuestions; i++){
            char lowerNoteBound[] = "F3";
            char upperNoteBound[] = "C6";

            askQuizQuestion(noteToIndex(lowerNoteBound),noteToIndex(upperNoteBound));
            
            err = Pa_StartStream(stream);
            checkErr(err);

            Pa_Sleep(QUIZ_TIME * 1000);

            err = Pa_StopStream(stream);
            checkErr(err);

            if(isNoteCorrect()){
                printf("Yes! That's correct!\n");
                score += 1;
            }
            else{
                printf("Unfortunately, that is wrong. You played a %s.\n", played_note.note_name);
            }

            Pa_Sleep(2*1000);
        }

        printf("You got %d out of %d questions correct.\n", score, numQuestions);
    }
    else if(quizMode == 'N' || quizMode == 'n'){
        printf("Entering pitch detection testing mode.\n");
        Pa_Sleep(1*1000);
        err = Pa_StartStream(stream);
        checkErr(err);

        Pa_Sleep(60 * 1000);

        err = Pa_StopStream(stream);
        checkErr(err);
    }
    else{
        printf("Invalid answer, exiting program.\n");
    }

    err = Pa_CloseStream(stream);
    checkErr(err);

    err = Pa_Terminate();
    checkErr(err);

    return EXIT_SUCCESS;
}
