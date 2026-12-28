//To run enter these commands into terminal:
// cd audio-prototype
// gcc main.c libs/libportaudio.so.2.0.0 -lm -o build/quiz_test
// ./build/pitch_test

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <ctype.h>

#include <portaudio.h>
#include "dywapitchtrack.c"
#include "notes.h"
#include "scales.h"

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 2048 //1024, minFreq = 130 or 2048, minFreq = 65 or 4096, minFreq = 33 or 8192, minFreq = 17
#define TWELFTH_ROOT_OF_2 1.059463094
#define MAX_QUEUE_SIZE 8
#define NOTE_TOLERANCE 25
#define A4_FREQUENCY 440
#define QUIZ_TIME 2
#define NOTES_IN_SCALE 8

const int MAJOR_SCALE_STEPS[] = {2,2,1,2,2,2,1};
const int MINOR_SCALE_STEPS[] = {2,1,2,2,1,2,2};

typedef struct{
    float minFreq; //= ceil((3*44100)/FRAMES_PER_BUFFER);
    dywapitchtracker pitchTracker;
    float queue[MAX_QUEUE_SIZE];
    float calibratedNote; //= A4_FREQUENCY;
    note_t quiz_note;
    note_t played_note;
} someData;

typedef struct{
    int index;
    int alt;
} index_t;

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
    someData* globalData = (someData*) userData;

    memset(&globalData->pitchTracker, 0, sizeof(globalData->pitchTracker));

    int requiredSamples = dywapitch_neededsamplecount(globalData->minFreq);
    double detectedPitch = 2*dywapitch_computepitch(&globalData->pitchTracker, in, 0, requiredSamples);

    queue_add(globalData->queue, detectedPitch);
    float avgPitch = 0.00;
    for(int i=0; i<MAX_QUEUE_SIZE; i++){
        avgPitch += globalData->queue[i];
    }
    avgPitch /= MAX_QUEUE_SIZE;
    globalData->calibratedNote = avgPitch;

    printf("Average Detected Frequency: %.2f Hz | ", globalData->calibratedNote);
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
    someData* globalData = (someData*) userData;

    /*
    float vol_l = 0;
    float vol_r = 0;

    for (unsigned long i = 0; i < framesPerBuffer * 2; i += 2) {
        vol_l = fmax(vol_l, std::abs(in[i]));
        vol_r = fmax(vol_r, std::abs(in[i+1]));
        //printf("%f %f \n", vol_l, vol_r);
    }
    */

    memset(&globalData->pitchTracker, 0, sizeof(globalData->pitchTracker));

    int requiredSamples = dywapitch_neededsamplecount(globalData->minFreq);
    double detectedPitch = 2*dywapitch_computepitch(&globalData->pitchTracker, in, 0, requiredSamples);

    queue_add(globalData->queue, detectedPitch);
    float avgPitch = 0.00;
    for(int i=0; i<MAX_QUEUE_SIZE; i++){
        avgPitch += globalData->queue[i];
    }
    avgPitch /= MAX_QUEUE_SIZE;

    float calibrationRatio = globalData->calibratedNote/A4_FREQUENCY;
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

    globalData->played_note = closest_pitch;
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

void askQuizRange(index_t lowerNoteBound, index_t upperNoteBound, note_t* quiz_note){ //Asks player to play a certain note in a specified range.
    if(lowerNoteBound.index == -1 || upperNoteBound.index == -1){
        printf("Invalid bound(s). Exiting\n");
        exit(EXIT_FAILURE);
    }
    *quiz_note = pitches[rand_int(lowerNoteBound.index, upperNoteBound.index)];
    printf("Okay, please play me a %s!\n", quiz_note->note_name);
    Pa_Sleep(2*1000);
}

void askQuizScale(index_t rootNote, int mode, note_t *quiz_note){ //Asks player to play a certain note in a specified scale.
    if(rootNote.index + 12 > 88){
        printf("Scale goes out of range, exiting program\n");
        exit(EXIT_FAILURE);
    }
    if(rootNote.index == -1){
        printf("Invalid root note. Exiting\n");
        exit(EXIT_FAILURE);
    }

    note_t scale[NOTES_IN_SCALE];
    int semitones = 0;
    for(int i=0; i<NOTES_IN_SCALE; i++){
        scale[i] = pitches[rootNote.index + semitones];
        switch(mode){
            case 0: //Major scale
                {semitones += MAJOR_SCALE_STEPS[i];}
                break;
            case 1: //Minor scale
                {semitones += MINOR_SCALE_STEPS[i];}
                break;
            default:
                printf("Invalid mode. Exiting.\n");
                exit(EXIT_FAILURE);
        }
    }
    
    int rand_note = rand_int(0, NOTES_IN_SCALE-1);
    *quiz_note = scale[rand_note];

    scale_t alt_scale;

    switch(mode){
        case 0:{
        int num_scales = sizeof(scales_maj) / sizeof(scales_maj[0]);
        for(int i=0; i<num_scales; i++){
            if(strcmp(scale[0].scale, scales_maj[i].name) == 0 && rootNote.alt == 0){
                alt_scale = scales_maj[i];
                break;
            }
            else if(strcmp(scale[0].scale_alt, scales_maj[i].name) == 0 && rootNote.alt == 1){
                alt_scale = scales_maj[i];
                break;
            }
        }
        break;
        }

        case 1:{
        int num_scales = sizeof(scales_min) / sizeof(scales_min[0]);
        for(int i=0; i<num_scales; i++){
            printf("%s %s %s\n", scale[0].scale, scale[0].scale_alt, scales_min[i].name);
            if(strcmp(scale[0].scale, scales_min[i].name) == 0 && rootNote.alt == 0){
                alt_scale = scales_min[i];
                break;
            }
            else if(strcmp(scale[0].scale_alt, scales_min[i].name) == 0 & rootNote.alt == 1){
                alt_scale = scales_min[i];
                break;
            }
        }
        break;
        }

        default:
        printf("Invalid mode. Exiting.\n");
        exit(EXIT_FAILURE);
    }

    if(alt_scale.alts[rand_note]){
        printf("\nOkay, please play me a %s!\n", quiz_note->note_name_alt);
    }
    else{
        printf("\nOkay, please play me a %s!\n", quiz_note->note_name);
    }
    Pa_Sleep(2*1000);
}

int isNoteCorrect(note_t quiz_note, note_t played_note){ //Checks if note played is correct, returns 1 if correct, 0 if not.
    if(strcmp(quiz_note.note_name, played_note.note_name) == 0){
        return 1;
    }
    return 0;
}

int quiz(PaError err, PaStream* stream, note_t *quiz_note, note_t *played_note){
    err = Pa_StartStream(stream);
    checkErr(err);

    Pa_Sleep(QUIZ_TIME * 1000);

    err = Pa_StopStream(stream);
    checkErr(err);

    int correct = 0;

    if(isNoteCorrect(*quiz_note, *played_note)){
        printf("Yes! That's correct!\n");
        correct = 1;
    }
    else{
        printf("Unfortunately, that is wrong. You played a %s.\n", played_note->note_name);
    }

    return correct;
}

index_t noteToIndex(char* note){ //Converts note name to index in pitches[].
    index_t index;

    int numNotes = sizeof(pitches) / sizeof(pitches[0]);
    for (index.index = 0; index.index < numNotes; index.index++){
        if(strcmp(pitches[index.index].note_name, note) == 0){
            index.alt = 0;
            return index;
        }
        else if(strcmp(pitches[index.index].note_name_alt, note) == 0){
            index.alt = 1;
            return index;
        }
    }
    index.index = -1;
    return index;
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
    inputParameters.channelCount = min(Pa_GetDeviceInfo(device)->maxInputChannels, 2);
    inputParameters.device = device;
    inputParameters.hostApiSpecificStreamInfo = NULL;
    inputParameters.sampleFormat = paFloat32;
    inputParameters.suggestedLatency = Pa_GetDeviceInfo(device)->defaultLowInputLatency;

    someData mydata;
    mydata.minFreq = ceil((3*44100)/FRAMES_PER_BUFFER);
    mydata.calibratedNote = A4_FREQUENCY;

    dywapitch_inittracking(&mydata.pitchTracker);
    memset(&mydata.pitchTracker, 0, sizeof(&mydata.pitchTracker));

    queue_init(mydata.queue);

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
            &mydata
        );
        checkErr(err);

        err = Pa_StartStream(stream);
        checkErr(err);

        Pa_Sleep(2 * 1000);

        err = Pa_StopStream(stream);
        checkErr(err);

        err = Pa_CloseStream(stream);
        checkErr(err);

        printf("Okay! That note is about %f Hz, so I will calibrate according to that!\n", mydata.calibratedNote);
        queue_init(mydata.queue);
    }
    else if(playerTuned == 'N' || playerTuned == 'n'){
        printf("That's okay! Tuning to A4 = 440Hz instead!\n");
    }
    else{
        printf("Invalid answer. Exiting.\n");
        exit(EXIT_FAILURE);
    }
    //Pa_Sleep(1.5 * 1000);

    PaStream* stream;
    err = Pa_OpenStream(
        &stream,
        &inputParameters,
        NULL, //&outputParameters,
        SAMPLE_RATE,
        FRAMES_PER_BUFFER,
        paNoFlag,
        paCallbackMain,
        &mydata
    );
    checkErr(err);
    
    char quizMode;
    printf("\nDo you want to activate quiz mode? (Y/N): ");
    scanf(" %c", &quizMode);

    if(quizMode == 'Y' || quizMode == 'y'){

        int scalesMode;
        printf("\nEntering quiz mode. Do you want a range of notes, or a scale?\n");
        printf("(1) Range of notes | (2) Major scale | (3) Minor scale\n");
        scanf(" %d", &scalesMode);

        int score = 0;
        int numQuestions = 10;

        switch(scalesMode){
            case 1: {
                printf("\nOkay, entering range mode! There will be %d questions, all you have to do is play the requested note!\n", numQuestions);
                Pa_Sleep(1*1000);

                char lowerNoteBound[] = "F3";
                char upperNoteBound[] = "C6";

                for(int i=0; i < numQuestions; i++){
                    askQuizRange(noteToIndex(lowerNoteBound),noteToIndex(upperNoteBound), &mydata.quiz_note);
                    
                    score += quiz(err, stream, &mydata.quiz_note, &mydata.played_note);
                    Pa_Sleep(2*1000);
                }

                printf("You got %d out of %d questions correct.\n", score, numQuestions);
            }
                break;

            case 2: {
                char rootNote[] = "B6";

                for(int i=0; i<numQuestions; i++){
                    askQuizScale(noteToIndex(rootNote), 0, &mydata.quiz_note);
                    
                    score += quiz(err, stream, &mydata.quiz_note, &mydata.played_note);
                    Pa_Sleep(2*1000);
                }
                printf("You got %d out of %d questions correct.\n", score, numQuestions);
            }
                break;

            case 3: {
                char rootNote[] = "E♭6";

                for(int i=0; i<numQuestions; i++){
                    askQuizScale(noteToIndex(rootNote), 1, &mydata.quiz_note);
                    
                    score += quiz(err, stream, &mydata.quiz_note, &mydata.played_note);
                    Pa_Sleep(2*1000);
                }
                printf("You got %d out of %d questions correct.\n", score, numQuestions);
            }
                break;

            default: {
                printf("Invalid option. Exiting.\n");
                exit(EXIT_FAILURE);
            }
        }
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
        exit(EXIT_FAILURE);
    }

    err = Pa_CloseStream(stream);
    checkErr(err);

    err = Pa_Terminate();
    checkErr(err);

    return EXIT_SUCCESS;
}
