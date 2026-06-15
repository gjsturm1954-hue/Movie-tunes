/*
 * startrek.h - Star Trek Theme Song
 * Opening motif of the classic Star Trek series
 */

#ifndef STARTREK_H
#define STARTREK_H

#include "pitches.h"

// Star Trek Theme - Opening Motif
// Classic opening phrase: dun dun dun... dun dun
int startrek_melody[] = {
  NOTE_G4, NOTE_G4, NOTE_G4,    // G G G (three quick notes)
  NOTE_G4, NOTE_G4, NOTE_G4,    // G G G
  NOTE_G4,                       // G
  NOTE_C5,                       // C (higher note)
  NOTE_G4,                       // G
  NOTE_E4,                       // E (lower note)
  NOTE_G4,                       // G
  NOTE_C5,                       // C
  NOTE_G4, NOTE_G4,             // G G
  NOTE_G4, NOTE_G4              // G G (ending)
};

// Duration of each note (in beats)
// 4 = quarter note, 8 = eighth note, 2 = half note, 1 = whole note
int startrek_durations[] = {
  8, 8, 8,          // Quick notes
  8, 8, 8,
  4,                // Hold
  4,                // Hold
  4,                // Hold
  4,                // Hold
  4,                // Hold
  4, 4,             // Hold
  8, 8, 8, 8        // Ending (can adjust)
};

// Number of notes in the melody
int startrek_note_count = sizeof(startrek_melody) / sizeof(startrek_melody[0]);

#endif
