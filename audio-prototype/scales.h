#ifndef SCALES_H
#define SCALES_H

typedef struct{
    char name[6];
    int alts[8];
} scale_t;

//C G D A E B F# C#  Scales in increasing number of sharps 0->7
//C F Bb Eb Ab Db Gb Cb   Scales in increasing number of flats 0->7 

//A 1 in any slot means that note uses the alternate name of the note

scale_t scales_maj[] = {
{"C", {0, 0, 0, 0, 0, 0, 0, 0}},
{"G", {0, 0, 0, 0, 0, 0, 0, 0}},
{"D", {0, 0, 0, 0, 0, 0, 0, 0}},
{"A", {0, 0, 0, 0, 0, 0, 0, 0}},
{"E", {0, 0, 0, 0, 0, 0, 0, 0}},
{"B", {0, 0, 0, 0, 0, 0, 0, 0}},
{"F♯", {0, 0, 0, 0, 0, 0, 1, 0}},
{"C♯", {0, 0, 1, 0, 0, 0, 1, 0}},
{"F", {0, 0, 0, 1, 0, 0, 0, 0}},
{"B♭", {1, 0, 0, 1, 0, 0, 0, 1}},
{"E♭", {1, 0, 0, 1, 1, 0, 0, 1}},
{"A♭", {1, 1, 0, 1, 1, 0, 0, 1}},
{"D♭", {1, 1, 0, 1, 1, 1, 0, 1}},
{"G♭", {1, 1, 1, 1, 1, 1, 0, 1}},
{"C♭", {1, 1, 1, 1, 1, 1, 1, 1}}
};

//A E B F# C# G# D# A#   Scales in increasing number of sharps 0->7
//A D G C F Bb Eb Ab   Scales in increasing number of flats 0->7

scale_t scales_min[] = {
{"A", {0, 0, 0, 0, 0, 0, 0, 0}},
{"E", {0, 0, 0, 0, 0, 0, 0, 0}},
{"B", {0, 0, 0, 0, 0, 0, 0, 0}},
{"F♯", {0, 0, 0, 0, 0, 0, 0, 0}},
{"C♯", {0, 0, 0, 0, 0, 0, 0, 0}},
{"G♯", {0, 0, 0, 0, 0, 0, 0, 0}},
{"D♯", {0, 1, 0, 0, 0, 0, 0, 0}},
{"A♯", {0, 1, 0, 0, 1, 0, 0, 0}},
{"D", {0, 0, 0, 0, 0, 1, 0, 0}},
{"G", {0, 0, 1, 0, 0, 1, 0, 0}},
{"C", {0, 0, 1, 0, 0, 1, 1, 0}},
{"F", {0, 0, 1, 1, 0, 1, 1, 0}},
{"B♭", {1, 0, 1, 1, 0, 1, 1, 1}},
{"E♭", {1, 0, 1, 1, 1, 1, 1, 1}},
{"A♭", {1, 1, 1, 1, 1, 1, 1, 1}}
};

#endif